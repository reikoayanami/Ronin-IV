/* RKO (15/11/26 08:22) — T8.3 (A): la salida de sonido del host (interfaz en port/include/audio/salida.h; el render en render.c; el
 * decodificador en adp.c; la ISO en iso.c). Sustituye al esqueleto de las 08:16.
 *
 * HILOS (nada del host entra en el juego):
 *   - hilo de la simulación: au_frame (gancho gos_audio_frame de os/pad.c, una vez por frame lógico) lee gos_dvd_stream(), el volumen
 *     del AI-stream, la hora virtual, el frame lógico y seis variables del DTK (src/game/dtk.c: estado, repetición, pista en curso,
 *     primera de la cola y volumen guardado; solo lectura) y copia la foto a la COLA: un anillo de un productor y un consumidor con índices atómicos C11
 *     (el productor publica con release tras escribir la foto; el consumidor la lee tras un acquire y libera el hueco con release).
 *     Si el anillo está lleno no espera ni pierde nada: la foto va a una lista privada del productor que se vuelca en los frames
 *     siguientes (y en au_cerrar). Nada de SDL ni de E/S en ese hilo;
 *   - hilo de audio (pthread, solo si hay WAV o SDL): saca las fotos en orden, lee la ISO (iso.c: descriptor propio, caché y
 *     lectura adelantada), decodifica y hace el render en tiempo virtual (render.c). Lo que sale va al WAV y/o a un anillo de PCM;
 *   - SDL3 (solo con sdl = 1 y SCON4_SDL): un AudioStream a 48 043 Hz s16 estéreo con callback (SDL remuestrea al dispositivo). El
 *     callback solo lee el anillo de PCM y nunca bloquea; aplica el volumen y el silencio de las opciones y la pausa del port con
 *     rampas de 5 ms; si se queda sin muestras (carga, tirón) baja en rampa con lo que queda y vuelve a subir cuando hay 50 ms.
 *     SINCRONÍA: con la ventana el tiempo virtual va al ritmo real; el hilo de audio mide el nivel del anillo (media móvil) y corrige
 *     la deriva con SDL_SetAudioStreamFrequencyRatio (±0,5 % como mucho) hacia ≈ 50 ms; si pasa de 100 ms por encima, el callback
 *     baja en rampa, salta lo que sobra y vuelve a subir.
 * WAV (SCON4_AUDIO_WAV): estéreo s16 a 48 043 Hz; la muestra 0 es la hora virtual de la PRIMERA FOTO (el primer frame lógico con el
 * gancho del mando) y la muestra i ≈ esa hora + i · 843 ticks (48 kHz exactos: 54 MHz / 1124). Mientras el stream suena seguido,
 * las muestras son las del stream una a una (sin relleno); el silencio (stream parado o AI en pausa) se ajusta a la hora virtual
 * (render.h). A 32 kHz, el stream se interpola a 48 043 Hz (2 → 3). Volumen del AI-stream por canal: muestra · g / (255 · 256) con
 * g = ((vP · (N − i) + vC · i) · 256) / N (división entera de C, trunca hacia 0), rampa de la foto anterior a la actual a lo largo
 * de las N muestras del intervalo (a 255: la muestra exacta). El WAV no lleva las opciones (volumen, silencio, pausa del port) pero sí
 * «sin hueco» (cambia lo que suena; va en la foto). Guiado solo por las fotos: dos ejecuciones iguales = el mismo fichero.
 * APAGADO (gos_sonido() == 0), o sdl = 0 sin WAV: au_abrir no hace nada (ni hilo, ni fichero, ni SDL) y las demás vuelven.
 * SCON4_AUDIO_DIAG=1: resumen en stderr al cerrar (fotos, muestras, lecturas, subflujos, saltos, cociente de frecuencia, el intervalo
 * más largo entre fotos y el origen t0 del WAV). SCON4_AUDIO_SIN_HUECO=1: «sin hueco» desde el principio (pruebas y escenarios sin
 * ventana; con ella manda la opción del menú, que B aplica después de au_abrir).
 *
 * RKO (20/11/26 01:21) — T8.16 (C): LOS EFECTOS DE MUSYX. Con la salida abierta (WAV o SDL), au_abrir abre también el flujo sin pérdidas de la DSP
 * (os/dsp_cola.h): la simulación mete en él cada foto de la DSP (un tic de 5 ms de MusyX) y cada escritura en la ARAM, y estampa en cada
 * foto de la música un número de secuencia común. El hilo de audio JUNTA las dos colas por ese número (el orden exacto de la simulación,
 * sin relojes): las escrituras van a la ARAM propia del host, las fotos de la DSP a efectos.c (A + B: los buses a 32 029 Hz,
 * remuestreados 2 → 3 a 48 043 Hz y puestos en su muestra de salida por su hora virtual) y las de la música a render.c como antes. Lo
 * que emite la música se mezcla con los efectos de esas mismas muestras (saturando a 16 bits) antes del WAV y del anillo de SDL.
 * Nunca espera a la simulación: si falta la foto siguiente, el hilo duerme 1 ms y lo vuelve a mirar; una foto perdida es silencio.
 * Opciones de depuración y de escucha (se leen en au_abrir; valen para el WAV y para SDL): SCON4_AUDIO_EFECTOS=0 calla los efectos (no
 * se sintetizan) y SCON4_AUDIO_MUSICA=0 calla la música (WAV solo de efectos). El volumen «musica» de las opciones se aplica ahora solo
 * a la música (en el hilo de audio, con rampa por trozo; antes, en el callback a todo); el «general», a todo en el callback. El WAV no
 * lleva las opciones del menú (como en T8.3). SCON4_AUDIO_DIAG añade el resumen de los efectos y, al cerrar, compara la ARAM del host
 * con la de la consola (con la simulación ya parada: punto de control).
 *
 * RKO (20/11/26 07:08) — T8.17 (B): LA SALIDA FINAL. Los efectos llevan los auxiliares de A (reverb HI y eco; SCON4_AUDIO_AUX=0 los quita, para escuchar) y
 * la salida final del microcódigo (el bus S en contrafase en L/R un tic después: efectos.h); el 2 → 3 de los efectos es un FIR con tabla propia
 * (SCON4_AUDIO_REMUESTREO=lineal vuelve a la de T8.16). EL NIVEL, como la consola: la DSP satura L/R a 16 bits (OUTPUT) y la AI suma la DSP
 * remuestreada (a 1,0) y el DTK con el volumen del AI-stream que pone el juego (render.c: v/255; Dolphin, Source/Core/AudioCommon/Mixer.cpp,
 * solo leído: DMA a 256/256 y el stream a (v + (v >> 7))/256, sumados y saturados a s16; a v = 120, 0,03 dB de diferencia) y satura a 16 bits
 * al sumar (au_fx_mezclar): ni ganancia ni limitador que la consola no tenga. Opciones del port (solo el dispositivo; el WAV es la consola):
 * «efectos» (au_volumen_efectos, en rampa como «musica») y la salida mono del host (au_salida_mono, fundido de 5 ms); au_abierta para el
 * menú. Y el pendiente de T8.3: al salir de la pausa del port el callback espera a que la simulación vuelva a meter muestras y el anillo
 * tenga su objetivo antes de sonar (anillo_dar), en vez de gastar lo que quedaba y quedarse sin nada en el primer frame lento.
 *
 * RKO (06/12/26 17:36) — T9.14 (A): LA SALIDA DE LA VITA (audio/salida_disp.h). Bajo __vita__, au_abrir con sdl = 1 abre el DISPOSITIVO PROPIO en vez de
 * SDL: un hilo que, por bloques de AU_DISP_GRANO muestras, corre el control de deriva, saca del anillo de PCM con el mismo núcleo del callback de
 * SDL (anillo_dar: rampas, faltas, el salto), remuestrea 48 043 → 48 000 (salida_disp.c) y llama a sceAudioOutOutput (puerto MAIN, bloqueante).
 * El hilo de audio (el mezclador) y el del dispositivo se crean con los ganchos de au_disp_hilos (el banco: plat_hilo_crear, registrados en el
 * trampolín por hilo, en los núcleos de au_disp_config) y con el entorno de coma flotante que diga la configuración. En el PC, nada de eso
 * cambia lo que suena: au_abrir sigue con SDL; el dispositivo propio solo lo abren el banco (pase «escucha», con un dispositivo NULO que solo
 * lleva el reloj) y test_salida_disp.
 * «SONIDO REDUCIDO» (au_sonido_reducido, SCON4_AUDIO_REDUCIDO=1; apagado por defecto): sin los auxiliares + el remuestreo de las voces lineal + el
 * 2 → 3 lineal (las variantes de efectos.h); solo el host. Se aplica antes de la foto de la DSP siguiente. */
#include "audio/salida.h"

#include <errno.h>
#include <math.h> /* T9.19 (C): exp del estirado */
#include <pthread.h>
#include <stdatomic.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "audio/efectos.h"
#include "audio/grabacion.h"
#include "audio/iso.h"
#include "audio/mx_aux.h"
#include "audio/render.h"
#include "audio/salida_prueba.h"
#include "audio/salida_disp.h" /* RKO (06/12/26 17:36) — T9.14 (A) */
#include "guest/gmem.h"
#include "os/ai.h"
#include "os/gos.h"
#include "os/dsp_cola.h"
#include "os/gos_host.h"
#include "os/sonido.h"
#ifdef SCON4_AUDIO_SDL
#include <SDL3/SDL.h>
#endif
#ifdef __vita__ /* RKO (06/12/26 17:36) — T9.14 (A): el dispositivo de la Vita */
#include <psp2/audioout.h>
#include <psp2/kernel/threadmgr.h>
#endif

/* el gancho de os/pad.c */
extern void (*gos_audio_frame)(void);

/* ------------------------------------------------------------------------------------------------- opciones (cualquier hilo) ---- */
static atomic_int op_pausa, op_silencio, op_sin_hueco;
static atomic_int op_general = 100, op_musica = 100;
static atomic_int op_efectos = 100, op_mono; /* RKO (20/11/26 07:05) — T8.17 (B) */
static atomic_int abierta_ya;                /* lo que da au_abierta */

static int recorta(int v) { return v < 0 ? 0 : v > 100 ? 100 : v; }
void au_pausa(int pausado) { atomic_store(&op_pausa, pausado ? 1 : 0); }
void au_volumen(int general, int musica) {
    atomic_store(&op_general, recorta(general));
    atomic_store(&op_musica, recorta(musica));
}
void au_silencio(int on) { atomic_store(&op_silencio, on ? 1 : 0); }
void au_sin_hueco(int on) { atomic_store(&op_sin_hueco, on ? 1 : 0); }
void au_volumen_efectos(int efectos) { atomic_store(&op_efectos, recorta(efectos)); }
void au_salida_mono(int on) { atomic_store(&op_mono, on ? 1 : 0); }
int au_abierta(void) { return atomic_load(&abierta_ya); }

/* ---------------------------------------------------------------------------------------------------------- la cola de fotos ---- */
#define COLA_N 1024u /* potencia de 2: ≈ 17 s de frames */
static AuFoto cola[COLA_N];
static atomic_uint cola_esc, cola_lec; /* índices que solo crecen (módulo 2^32) */
/* lista privada del productor si el anillo está lleno */
static AuFoto* pend;
static size_t npend, cap_pend;
static uint32_t n_foto;
static atomic_int retener;      /* pruebas: el hilo no saca fotos */
static atomic_uint fotos_render; /* fotos que ha procesado el render */
static atomic_ullong consumidas; /* muestras que se ha llevado el callback de SDL */

static int cola_meter(const AuFoto* f) {
    unsigned e = atomic_load_explicit(&cola_esc, memory_order_relaxed);
    unsigned l = atomic_load_explicit(&cola_lec, memory_order_acquire);

    if (e - l >= COLA_N) return 0;
    cola[e % COLA_N] = *f;
    atomic_store_explicit(&cola_esc, e + 1, memory_order_release);
    return 1;
}

/* RKO (20/11/26 01:21) — T8.16 (C): la foto siguiente sin sacarla (NULL: no hay) */
static const AuFoto* cola_mirar(void) {
    unsigned l = atomic_load_explicit(&cola_lec, memory_order_relaxed);
    unsigned e = atomic_load_explicit(&cola_esc, memory_order_acquire);

    return l == e ? NULL : &cola[l % COLA_N];
}

static int cola_sacar(AuFoto* f) {
    unsigned l = atomic_load_explicit(&cola_lec, memory_order_relaxed);
    unsigned e = atomic_load_explicit(&cola_esc, memory_order_acquire);

    if (l == e) return 0;
    *f = cola[l % COLA_N];
    atomic_store_explicit(&cola_lec, l + 1, memory_order_release);
    return 1;
}

/* vuelca la lista privada en orden; 1 si ha quedado vacía */
static int pend_volcar(void) {
    size_t i = 0;

    while (i < npend && cola_meter(&pend[i])) i++;
    if (i) memmove(pend, pend + i, (npend - i) * sizeof *pend);
    npend -= i;
    return npend == 0;
}

static void encolar(const AuFoto* f) {
    if ((npend == 0 || pend_volcar()) && cola_meter(f)) return;
    if (npend == cap_pend) {
        size_t nc = cap_pend ? cap_pend * 2 : 256;
        AuFoto* p = realloc(pend, nc * sizeof *p);

        if (p == NULL) return; /* sin memoria: se pierde (el WAV ya no sería repetible; no pasa) */
        pend = p, cap_pend = nc;
    }
    pend[npend++] = *f;
}

/* --------------------------------------------------------------------------------------------- lo que se lee del juego (DTK) ---- */
/* src/game/dtk.c (mismas direcciones en G4NJDA y SG4JDA, config/<v>/symbols.txt) */
extern gs32 lbl_80277298; /* repetición: 0 no, 1 toda la cola, 2 la pista */
extern gu32 lbl_8027729C; /* estado: 0 parado, 1 sonando, 2 en pausa, 3 cambiando */
extern gu32 lbl_802772A4; /* primera pista de la cola */
extern gu32 lbl_802772A8; /* pista en curso (DTKTrack: +0x04 next) */
extern gu8 lbl_8027728C, lbl_8027728D; /* volumen guardado del DTK: derecho, izquierdo */
#define AU_FRAME_LOGICO 0x80223460u /* GameState+0x34: frames lógicos (1.ª columna de SCON4_PAD_LOG; la traza del DTK) */

static uint8_t dtk_misma(void) {
    u32 st = lbl_8027729C.v, cur = lbl_802772A8.v;
    s32 rep = lbl_80277298.v;

    if ((st != 1 && st != 3) || cur == 0) return 0;
    if (rep == 2) return 1;
    return rep == 1 && cur == lbl_802772A4.v && DP(gu32, cur + 4)->v == 0;
}

/* ------------------------------------------------------------------------------------------------------------ estado global ---- */
static int abierto;        /* au_abrir arrancó el hilo */
static atomic_int terminar;
static pthread_t hilo;
static AuIso iso;
static AuRender render;
static FILE* wav;
static uint64_t wav_muestras;
static int diag;
/* RKO (20/11/26 01:21) — T8.16 (C): los efectos (solo el hilo de audio, salvo al abrir y cerrar) */
static int con_flujo;         /* el flujo de la DSP está abierto: las fotos de la música llevan número de secuencia */
static AuEfectos efx;
/* RKO (24/11/26 09:25) — T8.25 (B): HERRAMIENTA SCON4_AUDIO_GRABAR=fichero: la grabación MXG1 de lo que consume el hilo de audio, en su orden
 * (audio/grabacion.h; la reproduce el pase M de scon4-banco). Solo la escribe el hilo de audio; solo escribe: nada de lo que suena cambia */
static MxgEscritor grabar;
static int efx_ok;
static uint64_t sec_sig;      /* el número de secuencia que toca */
static uint64_t mix_pos;      /* la muestra de salida siguiente (las que ha emitido la música) */
static int op_sin_efectos, op_sin_musica; /* SCON4_AUDIO_EFECTOS=0, SCON4_AUDIO_MUSICA=0 */
static int32_t g_musica_sdl = 65536;      /* ganancia de la música para SDL (opción «musica»), Q16, con rampa por trozo */
static int32_t g_efectos_sdl = 65536;     /* RKO (20/11/26 07:05) — T8.17 (B): la de los efectos para SDL (opción «efectos»), igual */
static int op_lineal;                     /* SCON4_AUDIO_REMUESTREO=lineal: el 2 → 3 de los efectos con la lineal de T8.16 */
static int op_sin_aux;                    /* SCON4_AUDIO_AUX=0: sin los auxiliares de A */
static uint32_t huecos_sec;   /* saltos de numeración resueltos al cerrar (no debería haber) */
/* RKO (06/12/26 17:36) — T9.14 (A): «SONIDO REDUCIDO» (salida.h: au_sonido_reducido; SCON4_AUDIO_REDUCIDO=1 al abrir): lo pedido (cualquier hilo) y lo
 * puesto en los efectos (solo el hilo de audio, antes de cada foto de la DSP: nunca a mitad de un tic). Apagado = lo de siempre, byte a byte (lo
 * que pone reducido_aplicar con 0 es lo mismo que pone au_abrir) */
static atomic_int op_reducido;
static int reducido_puesto = -1;
void au_sonido_reducido(int on) { atomic_store(&op_reducido, on ? 1 : 0); }
int au_sonido_reducido_vale(void) { return atomic_load(&op_reducido); }
static void reducido_aplicar(void) {
    int r = atomic_load_explicit(&op_reducido, memory_order_relaxed);

    if (r == reducido_puesto) return;
    reducido_puesto = r;
    au_fx_sin_aux(&efx, op_sin_aux || r); /* aux=0 */
    efx.lineal = op_lineal || r;          /* remuestreo=lineal (el 2 → 3) */
    efx.src_lineal = r;                   /* src=lineal (las voces) */
}

/* ------------------------------------------------------------------------ lo que la AI DMA lee de la RAM (el vídeo) ---- */
/* RKO (23/11/26 21:35) — T8.24 (D): LA TERCERA COLA. En la consola la AI DMA reproduce lo que haya en la RAM; con MusyX son sus 4 búferes, que
 * escribe la DSP (y aquí los rehacen las fotos de la DSP: efectos.c); el vídeo (fn_800CC97C de src/game/movie_sub_HVQM.c) cambia el
 * callback de la AI DMA por el suyo y le da sus propios búferes de PCM (0x3C0 B, 240 pares s16 big-endian; en cada par +0 = derecha y
 * +2 = izquierda). La AI DMA virtual (os/ai.c) llama a gos_ai_dma_gancho al EMPEZAR cada bloque (en la consola la AI lee el bloque
 * mientras suena, y el juego no lo toca hasta 2 callbacks después: triple búfer); si el bloque NO está en los búferes de MusyX, el gancho
 * copia sus muestras (L, R) a un evento de esta cola con un número de secuencia común (gos_dsp_flujo_secuencia): el hilo de audio lo junta
 * en el orden exacto de la simulación con las fotos de la música y de la DSP, y lo pasa a efectos.c (au_fx_ai: su propio búfer de salida,
 * el FIR 2 → 3 y su muestra exacta, sin la latencia de MusyX). Sin pérdidas (lista enlazada SPSC con nodo de guarda, como el flujo de la
 * DSP: un evento de ≈ 1 KB cada 7,5 ms virtuales). Solo con la salida abierta y el flujo de la DSP abierto; sin vídeos nadie más usa la AI
 * DMA fuera de MusyX: el gancho no copia nada y la salida sale igual byte a byte. */
#define AI_EV_MAX AU_FX_AI_MAX /* muestras estéreo por evento (un bloque mayor se parte) */
typedef struct AiEvento {
    struct AiEvento* _Atomic sig;
    uint64_t secuencia;
    int64_t t0;          /* hora virtual a la que empieza a sonar */
    uint32_t medios;     /* medios ticks por muestra (2529 = 32 029 Hz, 1686 = 48 043 Hz) */
    uint32_t n;          /* muestras estéreo */
    int16_t lr[2 * AI_EV_MAX]; /* L, R intercaladas (ya en el orden del host) */
} AiEvento;
static AiEvento* ai_cabeza;               /* consumidor: el nodo de guarda (el siguiente es el primero sin leer) */
static AiEvento* ai_cola;                 /* productor: el último */
static uint64_t ai_bloques, ai_fuera;     /* productor: bloques copiados y descartados (fuera de MEM1, frecuencia rara o sin memoria) */
extern gu32 salAIBufferBase_80277C8C;     /* port/src/musyx/hw_dolphin.c: los 4 búferes de MusyX (4 × 0x280 B) */
#define AI_MUSYX_BYTES (4u * 0x280u)

static void ai_cola_abrir(void) {
    ai_cabeza = ai_cola = calloc(1, sizeof(AiEvento));
    ai_bloques = ai_fuera = 0;
}
static void ai_cola_cerrar(void) {
    while (ai_cabeza != NULL) {
        AiEvento* s = atomic_load(&ai_cabeza->sig);
        free(ai_cabeza);
        ai_cabeza = s;
    }
    ai_cola = NULL;
}
static const AiEvento* ai_mirar(void) {
    return ai_cabeza ? atomic_load_explicit(&ai_cabeza->sig, memory_order_acquire) : NULL;
}
static void ai_avanzar(void) {
    AiEvento* s = atomic_load_explicit(&ai_cabeza->sig, memory_order_acquire);

    if (s == NULL) return;
    free(ai_cabeza);
    ai_cabeza = s; /* el leído pasa a ser el de guarda */
}

/* el gancho (hilo de la simulación, contexto de la alarma de la AI DMA): solo lee la RAM de consola */
static void ai_gancho(u32 addr, u32 len, OSTime t0, u32 medios) {
    u32 fis = addr & 0x03FFFFE0u, mx = salAIBufferBase_80277C8C.v & 0x03FFFFE0u, hecho = 0;

    if (ai_cola == NULL || !con_flujo) return;
    if (salAIBufferBase_80277C8C.v != 0 && fis >= mx && fis < mx + AI_MUSYX_BYTES) return; /* MusyX: lo dan las fotos de la DSP */
    if ((medios != AI_MEDIOS_TICKS_32K && medios != AI_MEDIOS_TICKS_48K) || !gos_dsp_cola_en_mem1(0x80000000u | fis, len)) {
        ai_fuera++;
        return;
    }
    while (hecho < len / 4) {
        u32 k = len / 4 - hecho, i;
        AiEvento* e;

        if (k > AI_EV_MAX) k = AI_EV_MAX;
        e = malloc(sizeof *e);
        if (e == NULL) { /* sin memoria: se pierde (no pasa) */
            ai_fuera++;
            return;
        }
        atomic_init(&e->sig, NULL);
        e->t0 = (int64_t)t0 + (int64_t)((uint64_t)hecho * medios / 2u);
        e->medios = medios;
        e->n = k;
        for (i = 0; i < k; i++) {
            u32 p = 0x80000000u | (fis + 4u * (hecho + i));
            e->lr[2 * i] = (int16_t)DP(gs16, p + 2u)->v;   /* izquierda */
            e->lr[2 * i + 1] = (int16_t)DP(gs16, p)->v;    /* derecha */
        }
        e->secuencia = gos_dsp_flujo_secuencia();
        atomic_store_explicit(&ai_cola->sig, e, memory_order_release);
        ai_cola = e;
        ai_bloques++;
        hecho += k;
    }
}

/* --------------------------------------------------------------------------------------------------------------- el WAV ---- */
static void le32(uint8_t* p, uint32_t v) { p[0] = (uint8_t)v, p[1] = (uint8_t)(v >> 8), p[2] = (uint8_t)(v >> 16), p[3] = (uint8_t)(v >> 24); }
static void le16(uint8_t* p, uint32_t v) { p[0] = (uint8_t)v, p[1] = (uint8_t)(v >> 8); }

/* RKO (22/11/26 20:10) — T8.18 (C): la cabecera con otra frecuencia (el volcado de la DSP, SCON4_AUDIO_WAV_DSP, a 32 029 Hz) */
#define AU_DSP_HZ 32029u /* T8.18 (C): la DSP (54 MHz / 1686), redondeada como la cabecera de Dolphin */
static void wav_cabecera_hz(FILE* f, uint64_t muestras, uint32_t hz);
static void wav_cabecera(FILE* f, uint64_t muestras) { wav_cabecera_hz(f, muestras, AU_HZ); }
static void wav_cabecera_hz(FILE* f, uint64_t muestras, uint32_t hz) {
    uint8_t h[44];
    uint64_t datos = muestras * 4u;

    if (datos > 0xFFFFFFFFu - 36u) datos = 0xFFFFFFFFu - 36u;
    memcpy(h, "RIFF", 4), le32(h + 4, (uint32_t)(36 + datos)), memcpy(h + 8, "WAVEfmt ", 8);
    le32(h + 16, 16), le16(h + 20, 1), le16(h + 22, 2), le32(h + 24, hz), le32(h + 28, hz * 4u), le16(h + 32, 4), le16(h + 34, 16);
    memcpy(h + 36, "data", 4), le32(h + 40, (uint32_t)datos);
    fwrite(h, 1, sizeof h, f);
}

static void wav_escribir(const int16_t* pcm, uint32_t n) {
    uint8_t b[4 * 1024];
    uint32_t i, k;

    while (n > 0) {
        k = n > 1024 ? 1024 : n;
        for (i = 0; i < 2 * k; i++) le16(b + 2 * i, (uint16_t)pcm[i]);
        fwrite(b, 4, k, wav);
        pcm += 2 * k, n -= k;
        wav_muestras += k;
    }
}

/* RKO (22/11/26 20:11) — T8.18 (C): SCON4_AUDIO_WAV_DTK: la música sola a 48 043 Hz con el volumen del AI-stream, antes de sumar los efectos (lo que vuelca
 * Dolphin en dtkdump.wav); el mismo eje que SCON4_AUDIO_WAV. Herramienta para comparar con Dolphin: no cambia lo que suena */
static FILE* wav_dtk;
static uint64_t wav_dtk_muestras;
static void wav_dtk_escribir(const int16_t* pcm, uint32_t n) {
    uint8_t b[4 * 1024];
    uint32_t i, k;

    while (n > 0) {
        k = n > 1024 ? 1024 : n;
        for (i = 0; i < 2 * k; i++) le16(b + 2 * i, (uint16_t)pcm[i]);
        fwrite(b, 4, k, wav_dtk);
        pcm += 2 * k, n -= k;
        wav_dtk_muestras += k;
    }
}

/* -------------------------------------------------------------------------------------------------------- SDL3 (opcional) ---- */
#define PCM_N      (1u << 16)  /* anillo de PCM: 65 536 muestras estéreo ≈ 1,36 s */
#define OBJETIVO   2400u       /* ≈ 50 ms en el anillo (+ ≈ 10 ms del dispositivo): aguanta los 50 ms sin foto de las cargas */
#define SALTO      4800u       /* ≈ 100 ms por encima del objetivo: salta */
/* el objetivo crece con lo que pide el dispositivo de una vez (un búfer de 2048 muestras necesita más colchón): objetivo =
 * max(OBJETIVO, pedido máx. + 2 fotos) */
static uint32_t objetivo_de(uint32_t pedido) { return pedido + 2 * 801u > OBJETIVO ? pedido + 2 * 801u : OBJETIVO; }
static int16_t pcm_anillo[2 * PCM_N];
static atomic_uint pcm_esc, pcm_lec;
static atomic_uint st_subflujos, st_saltos, st_perdidas, st_pedido_max, st_llamadas;
static int usa_sdl;

static void pcm_meter(const int16_t* pcm, uint32_t n) {
    unsigned e = atomic_load_explicit(&pcm_esc, memory_order_relaxed);
    unsigned l = atomic_load_explicit(&pcm_lec, memory_order_acquire);
    uint32_t libre = PCM_N - (e - l), i;

    if (n > libre) {   /* el dispositivo no consume (no pasa con la ventana): se pierde lo nuevo */
        atomic_fetch_add(&st_perdidas, n - libre);
        n = libre;
    }
    for (i = 0; i < n; i++) {
        pcm_anillo[2 * ((e + i) % PCM_N)] = pcm[2 * i];
        pcm_anillo[2 * ((e + i) % PCM_N) + 1] = pcm[2 * i + 1];
    }
    atomic_store_explicit(&pcm_esc, e + n, memory_order_release);
}

/* estado del callback (solo lo toca el hilo de SDL, o la prueba del anillo) */
static int32_t cb_g;        /* ganancia actual, Q16 (0..65536) */
static int cb_hambre = 1;   /* sin muestras: espera a tener el objetivo */
static int cb_pausa_ant;    /* RKO (20/11/26 07:05) — T8.17 (B): la pausa del port en la vuelta anterior */
static int cb_espera;       /* tras la pausa: en silencio hasta que el hilo de audio meta algo nuevo y el anillo tenga el objetivo */
static unsigned cb_esc_pausa;/* pcm_esc al salir de la pausa */
static int32_t cb_mono;     /* mezcla hacia mono, Q16 (0 estéreo .. 65536 mono), en rampa de 5 ms */

/* RKO (20/11/26 07:05) — T8.17 (B): EL NÚCLEO DEL CALLBACK, sin SDL (lo llama sdl_pedir y la prueba del anillo: au_prueba_pedir): k ≤ 512
 * muestras del anillo con las rampas; nunca bloquea.
 * EL PENDIENTE DE T8.3 (subflujos al salir de la pausa o del menú): durante la pausa del port la simulación está parada y el anillo se queda
 * con lo que tenía (menos los 5 ms de la rampa de bajada y lo que se llevó el dispositivo entre la última foto y la pausa); al reanudar, el
 * callback volvía a sonar en el acto con ESE nivel, y el primer frame tras el menú (la ventana se redibuja, el juego puede cargar) tarda más
 * de lo que queda → subflujo. Ahora, al quitar la pausa, el callback sigue en silencio y sin consumir hasta que el hilo de audio meta algo
 * NUEVO (la simulación ha vuelto a correr: prueba de vida) y el anillo tenga el objetivo, y entonces sube con la rampa: lo mismo que tras un
 * subflujo, pero sin pasar por él. Cuesta lo que tarde el primer frame tras la pausa (lo que antes era el subflujo). */
static void anillo_dar(int16_t* b, int k) {
    const int32_t paso = 65536 / (int32_t)AU_FUNDIDO;
    unsigned l = atomic_load_explicit(&pcm_lec, memory_order_relaxed);
    unsigned e = atomic_load_explicit(&pcm_esc, memory_order_acquire);
    uint32_t hay = e - l, ob = objetivo_de(atomic_load_explicit(&st_pedido_max, memory_order_relaxed));
    int32_t obj, mono_obj = atomic_load_explicit(&op_mono, memory_order_relaxed) ? 65536 : 0;
    int i;

    {
        int pausa = atomic_load_explicit(&op_pausa, memory_order_relaxed);
        if (cb_pausa_ant && !pausa) cb_espera = 1, cb_esc_pausa = e; /* sale de la pausa: espera a la simulación */
        cb_pausa_ant = pausa;
        if (cb_espera && e != cb_esc_pausa && hay >= ob) cb_espera = 0;
        if (cb_espera) cb_hambre = 1;
    }
    if (hay > ob + SALTO && !cb_hambre && cb_g == 0) {   /* demasiado retraso y ya en silencio: salta al objetivo */
        l = e - ob;
        hay = ob;
        atomic_fetch_add(&st_saltos, 1);
    }
    if (cb_hambre && hay >= ob && !cb_espera) cb_hambre = 0;   /* tras quedarse sin muestras (o tras la pausa), vuelve a sonar con el objetivo lleno */
    for (i = 0; i < k; i++) {
        int desfase = hay > ob + SALTO;   /* baja a 0 para saltar sin chasquido */
        int pausa = atomic_load_explicit(&op_pausa, memory_order_relaxed);

        if (!cb_hambre && cb_g > 0 && hay * (uint32_t)paso <= (uint32_t)cb_g) {
            cb_hambre = 1;   /* se acaba: rampa con lo que queda */
            atomic_fetch_add(&st_subflujos, 1);
        }
        obj = (pausa || atomic_load_explicit(&op_silencio, memory_order_relaxed) || cb_hambre || desfase)
                  ? 0
                  : (int32_t)(atomic_load_explicit(&op_general, memory_order_relaxed) * 65536 / 100); /* RKO (20/11/26 01:21) — T8.16 (C): la
                              * «musica» ya va en el hilo de audio, solo en la música (emitir) */
        if (cb_g < obj) cb_g = cb_g + paso > obj ? obj : cb_g + paso;
        else if (cb_g > obj) cb_g = cb_g - paso < obj ? obj : cb_g - paso;
        /* RKO (15/11/26 09:25) — T8.3 (R): con el silencio o el volumen 0 de las opciones el juego sigue: consume a ganancia 0 (antes no consumía:
         * el anillo se llenaba en 1,4 s, lo nuevo se perdía, el PI se iba al tope y, al quitar el silencio, salto con 50 ms viejos y
         * subflujos hasta que la integral se descargaba). Solo la pausa del port (el juego parado), el hambre y el salto no consumen. */
        if (hay > 0 && (cb_g > 0 || obj > 0 || (!pausa && !cb_hambre && !desfase))) {   /* suena, sube/baja o calla con el juego en marcha */
            int32_t a = (int32_t)pcm_anillo[2 * (l % PCM_N)] * cb_g / 65536;
            int32_t d = (int32_t)pcm_anillo[2 * (l % PCM_N) + 1] * cb_g / 65536;

            /* RKO (20/11/26 07:05) — T8.17 (B): la salida mono del host (au_salida_mono), en fundido de 5 ms */
            if (cb_mono < mono_obj) cb_mono = cb_mono + paso > mono_obj ? mono_obj : cb_mono + paso;
            else if (cb_mono > mono_obj) cb_mono = cb_mono - paso < mono_obj ? mono_obj : cb_mono - paso;
            if (cb_mono) {
                int32_t m = (a + d) / 2;
                a += (int32_t)((int64_t)(m - a) * cb_mono / 65536);
                d += (int32_t)((int64_t)(m - d) * cb_mono / 65536);
            }
            b[2 * i] = (int16_t)a;
            b[2 * i + 1] = (int16_t)d;
            l++, hay--;
        } else {   /* en silencio (pausa del port, hambre, salto): no consume */
            b[2 * i] = b[2 * i + 1] = 0;
            if (hay == 0) cb_g = 0;
        }
    }
    atomic_fetch_add_explicit(&consumidas, l - atomic_load_explicit(&pcm_lec, memory_order_relaxed), memory_order_relaxed);
    atomic_store_explicit(&pcm_lec, l, memory_order_release);
}

/* RKO (20/11/26 07:05) — T8.17 (B): la prueba del anillo (audio/salida_prueba.h): sin hilo ni dispositivo */
void au_prueba_anillo_reiniciar(uint32_t pedido) {
    atomic_store(&pcm_esc, 0), atomic_store(&pcm_lec, 0), atomic_store(&consumidas, 0);
    atomic_store(&st_subflujos, 0), atomic_store(&st_saltos, 0), atomic_store(&st_perdidas, 0);
    atomic_store(&st_pedido_max, pedido);
    cb_g = 0, cb_hambre = 1, cb_pausa_ant = 0, cb_mono = 0, cb_espera = 0;
}
void au_prueba_meter(const int16_t* pcm, uint32_t n) { pcm_meter(pcm, n); }
void au_prueba_pedir(int16_t* b, uint32_t n) {
    while (n > 0) {
        uint32_t k = n > 512 ? 512 : n;
        anillo_dar(b, (int)k);
        b += 2 * k, n -= k;
    }
}
uint32_t au_prueba_nivel(void) { return atomic_load(&pcm_esc) - atomic_load(&pcm_lec); }

/* ------------------------------------------------------------------------------- el dispositivo propio (audio/salida_disp.h) ---- */
/* RKO (06/12/26 17:36) — T9.14 (A): todo su estado en una estructura (una fila en tools/estado_host.tsv: presentación, como lo de SDL). El hilo del
 * dispositivo es el único que toca rem/der y las sumas; cuentas se rellena al cerrar (y a mano en la prueba). */
#define DISP_ENT_MAX (2u * AU_DISP_GRANO + 8u) /* entrada por bloque como mucho (razón ≤ 1,005: ≈ 258) */
static struct {
    AuDispHilos hilos;       /* au_disp_hilos (todo NULL = pthread) */
    AuDispCfg cfg;           /* la de au_disp_config (para au_abrir) o la de au_disp_abrir */
    unsigned nuc_audio;      /* núcleos del hilo de audio (au_disp_config) */
    int con_cfg;             /* au_disp_config llamado */
    AuRemuestreo rem;
    AuDeriva der;
    AuDispCuentas c;
    atomic_int parar, vivo;
    int h;                   /* el hilo (ganchos) */
    int h_audio;             /* el hilo de audio, si lo crearon los ganchos (Vita) */
    pthread_t th;            /* el hilo (pthread) */
    int puerto;
    double lat_suma, bloque_suma, espera_suma;
    uint64_t t_ini_ns;       /* dispositivo nulo: hora del primer bloque */
    int16_t ent[2 * DISP_ENT_MAX];
    /* RKO (06/12/26 18:11) — T9.14 (A): ARREGLO DEL RUIDO DE LA ENTREGA 1: sceAudioOutOutput deja el búfer en cola y el hardware lo lee DESPUÉS de volver (la
     * llamada solo espera a que acabe el anterior): con un búfer único, el bloque siguiente lo pisaba mientras sonaba. Dos alternos, alineados */
    int16_t sal[2][2 * AU_DISP_GRANO] __attribute__((aligned(64)));
    unsigned sal_i;          /* el que toca */
    int16_t* volc;           /* au_disp_volcado: copia de lo que sale (NULL = no) */
    uint32_t volc_max, volc_n;
    uint32_t volc_desde;     /* T9.14 (A, 06/12/26 18:29): las muestras de salida que se salta el volcado */
    uint64_t t2_ant;         /* T9.14 (A, 06/12/26 18:29): la vuelta anterior de la salida (huecos) */
    /* RKO (11/12/26 10:56) — T9.19 (C): el estirado del tiempo (solo con cfg.estirar; lo toca solo el hilo del dispositivo) y el reloj del mezclador */
    AuEstirar est;
    int est_modo;            /* 0 = el camino de siempre; 1 = estirando; 2 = drenando hacia el de siempre */
    double est_rin;          /* ritmo de entrada al anillo (muestras/s de 48 043), media móvil de ≈ 0,5 s */
    double est_bajo_s, est_alto_s; /* tiempo seguido por debajo / por encima de los umbrales de entrar / salir */
    unsigned est_esc_ant;    /* pcm_esc del bloque anterior */
    int est_ini;             /* est_rin empezado */
    int est_hambre;          /* sin entrada para seguir: en silencio hasta tener el objetivo entero (tras entrar y tras una falta) */
    double est_g;            /* la entrada guardada, media móvil de ≈ 0,15 s (los pasos la mueven a saltos de S − O) */
    int16_t est_tmp[2 * DISP_ENT_MAX];
    atomic_ullong mezcla_ns, mezcla_fotos; /* el hilo de audio: tiempo trabajando (de pared) y fotos hechas */
} disp = {.puerto = -1, .h = -1, .h_audio = -1};

static uint64_t disp_ns(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1000000000u + (uint64_t)ts.tv_nsec;
}
static unsigned disp_fp_leer(void) {
#if defined(__arm__)
    unsigned x;
    __asm__ volatile("vmrs %0, fpscr" : "=r"(x));
    return x;
#elif defined(__x86_64__) || defined(__i386__)
    return __builtin_ia32_stmxcsr();
#else
    return 0;
#endif
}
static void disp_fp_poner(unsigned x) {
#if defined(__arm__)
    __asm__ volatile("vmsr fpscr, %0" : : "r"(x));
#elif defined(__x86_64__) || defined(__i386__)
    __builtin_ia32_ldmxcsr(x);
#else
    (void)x;
#endif
}

void au_disp_hilos(const AuDispHilos* h) {
    if (h) disp.hilos = *h;
    else memset(&disp.hilos, 0, sizeof disp.hilos);
}
void au_disp_config(const AuDispCfg* c, unsigned nucleos_audio) {
    disp.cfg = *c;
    disp.nuc_audio = nucleos_audio;
    disp.con_cfg = 1;
}

/* el objetivo del anillo con el colchón pedido: anillo_dar lo saca de st_pedido_max (objetivo_de: pedido + 2 fotos, como poco 2400) */
static void disp_reiniciar(unsigned colchon) {
    unsigned ped = DISP_ENT_MAX;

    if (colchon > ped + 2 * 801u) ped = colchon - 2 * 801u;
    atomic_store(&pcm_esc, 0), atomic_store(&pcm_lec, 0), atomic_store(&consumidas, 0);
    atomic_store(&st_subflujos, 0), atomic_store(&st_saltos, 0), atomic_store(&st_perdidas, 0), atomic_store(&st_llamadas, 0);
    atomic_store(&st_pedido_max, ped);
    cb_g = 0, cb_hambre = 1, cb_pausa_ant = 0, cb_mono = 0, cb_espera = 0;
    au_rem_iniciar(&disp.rem);
    au_deriva_iniciar(&disp.der);
    memset(&disp.c, 0, sizeof disp.c);
    disp.c.puerto = -1, disp.c.nucleo = -1;
    disp.lat_suma = disp.bloque_suma = disp.espera_suma = 0;
    disp.t2_ant = 0;
    disp.est_modo = 0, disp.est_ini = 0, disp.est_bajo_s = disp.est_alto_s = 0; /* T9.19 (C) */
}

/* un bloque de n muestras de salida: deriva → anillo (con las rampas, las faltas y el salto de anillo_dar) → remuestreo */
static void disp_bloque(int16_t* sal, uint32_t n) {
    unsigned hay = atomic_load_explicit(&pcm_esc, memory_order_acquire) - atomic_load_explicit(&pcm_lec, memory_order_relaxed);
    double ob = (double)objetivo_de(atomic_load_explicit(&st_pedido_max, memory_order_relaxed));
    double lat = (double)hay / (double)AU_HZ + (double)n / (double)AU_DISP_HZ;
    uint64_t paso = au_rem_paso(au_deriva_paso(&disp.der, (double)hay, ob, (double)n / (double)AU_DISP_HZ));
    uint32_t k = au_rem_necesita(&disp.rem, n, paso), i;

    if (k > DISP_ENT_MAX) k = DISP_ENT_MAX; /* no pasa (razón ≤ 1,005) */
    for (i = 0; i < k;) {
        uint32_t m = k - i > 512 ? 512 : k - i;
        anillo_dar(disp.ent + 2 * i, (int)m);
        i += m;
    }
    au_rem_hacer(&disp.rem, disp.ent, sal, n, paso);
    atomic_fetch_add_explicit(&st_llamadas, 1, memory_order_relaxed);
    disp.c.bloques++;
    disp.c.entrada += k;
    disp.lat_suma += lat * 1000.0;
    if (lat * 1000.0 > disp.c.lat_max_ms) disp.c.lat_max_ms = lat * 1000.0;
}

/* RKO (11/12/26 10:56) — T9.19 (C): EL ESTIRADO DEL TIEMPO EN EL HILO DEL DISPOSITIVO (solo con cfg.estirar: la app de la Vita). audio/salida_disp.h.
 * Modo 0 = el camino de siempre (disp_bloque: deriva ±0,5 % + anillo_dar); mide el ritmo al que el hilo de audio mete muestras en el anillo (media
 * móvil de ≈ 0,5 s): si pasa 0,3 s por debajo del 97 % del tiempo real (el juego por debajo de ≈ 58 frames/s), modo 1. Modo 1: todo lo del anillo
 * pasa a la entrada del estirado y la salida se saca de él a tempo = ritmo de entrada · (1 + 0,5 · (guardado − objetivo) / objetivo), con el
 * objetivo = S + W + 3 fotos en la entrada (lo justo para un paso y el vaivén de 1-2 frames); el volumen, el silencio, la pausa del menú y el mono, con las
 * rampas de anillo_dar (cb_g, cb_mono: los dos caminos no corren a la vez); al entrar y tras una falta, en silencio hasta tener el objetivo. Si el ritmo vuelve a ≥ 99 % con el colchón lleno durante 1,5 s,
 * modo 2: se drena lo guardado tal cual (sin repetir ni saltar) y se vuelve al 0. Sin entrada para un paso = falta (rampa y silencio). */
static uint32_t anillo_tomar(uint32_t max) { /* lo del anillo (sin ganancia) a la entrada del estirado */
    unsigned l = atomic_load_explicit(&pcm_lec, memory_order_relaxed);
    unsigned e = atomic_load_explicit(&pcm_esc, memory_order_acquire);
    uint32_t hay = e - l, t = 0;

    if (hay > max) hay = max;
    while (t < hay) {
        uint32_t m = hay - t > DISP_ENT_MAX ? DISP_ENT_MAX : hay - t, i;
        for (i = 0; i < m; i++) {
            disp.est_tmp[2 * i] = pcm_anillo[2 * ((l + t + i) % PCM_N)];
            disp.est_tmp[2 * i + 1] = pcm_anillo[2 * ((l + t + i) % PCM_N) + 1];
        }
        au_est_meter(&disp.est, disp.est_tmp, m);
        t += m;
    }
    atomic_fetch_add_explicit(&consumidas, hay, memory_order_relaxed);
    atomic_store_explicit(&pcm_lec, l + hay, memory_order_release);
    return hay;
}

static void est_ganancia(int16_t* b, uint32_t k) { /* las rampas de anillo_dar, sobre lo que sale del estirado */
    const int32_t paso = 65536 / (int32_t)AU_FUNDIDO;
    int32_t obj = (atomic_load_explicit(&op_pausa, memory_order_relaxed) || atomic_load_explicit(&op_silencio, memory_order_relaxed))
                      ? 0
                      : (int32_t)(atomic_load_explicit(&op_general, memory_order_relaxed) * 65536 / 100);
    int32_t mono_obj = atomic_load_explicit(&op_mono, memory_order_relaxed) ? 65536 : 0;
    uint32_t i;

    for (i = 0; i < k; i++) {
        int32_t a, d;
        if (cb_g < obj) cb_g = cb_g + paso > obj ? obj : cb_g + paso;
        else if (cb_g > obj) cb_g = cb_g - paso < obj ? obj : cb_g - paso;
        if (cb_mono < mono_obj) cb_mono = cb_mono + paso > mono_obj ? mono_obj : cb_mono + paso;
        else if (cb_mono > mono_obj) cb_mono = cb_mono - paso < mono_obj ? mono_obj : cb_mono - paso;
        a = (int32_t)b[2 * i] * cb_g / 65536;
        d = (int32_t)b[2 * i + 1] * cb_g / 65536;
        if (cb_mono) {
            int32_t m = (a + d) / 2;
            a += (int32_t)((int64_t)(m - a) * cb_mono / 65536);
            d += (int32_t)((int64_t)(m - d) * cb_mono / 65536);
        }
        b[2 * i] = (int16_t)a, b[2 * i + 1] = (int16_t)d;
    }
}

static void disp_bloque_est(int16_t* sal, uint32_t n) {
    const double dt = (double)n / (double)AU_DISP_HZ;
    const unsigned e = atomic_load_explicit(&pcm_esc, memory_order_acquire);
    const int pausa = atomic_load_explicit(&op_pausa, memory_order_relaxed);
    const uint64_t paso = au_rem_paso(1.0);
    double rel, tempo = 1.0;
    uint32_t k, got = 0;
    uint64_t t0;

    if (!disp.est_ini) disp.est_rin = AU_HZ, disp.est_esc_ant = e, disp.est_ini = 1;
    disp.est_rin += ((double)(e - disp.est_esc_ant) / dt - disp.est_rin) * (1.0 - exp(-dt / 0.5));
    disp.est_esc_ant = e;
    rel = disp.est_rin / (double)AU_HZ;
    if (disp.est_modo == 0) {
        disp.est_bajo_s = !pausa && rel < 0.97 ? disp.est_bajo_s + dt : 0;
        if (disp.est_bajo_s < 0.3) {
            disp_bloque(sal, n);
            return;
        }
        {
            const double hz = (double)AU_HZ / 1000.0;
            /* RKO (11/12/26 13:02) — T9.19 (C2): de serie 40/8/10 (antes 80/10/20): la mitad de retraso real (usuario, vuelta 5: «golpes a ligero destiempo») */
            const unsigned s = disp.cfg.est_sec_ms ? disp.cfg.est_sec_ms : 40u, o = disp.cfg.est_sol_ms ? disp.cfg.est_sol_ms : 8u,
                           w = disp.cfg.est_busca_ms ? disp.cfg.est_busca_ms : 10u;
            au_est_iniciar(&disp.est, (uint32_t)(s * hz), (uint32_t)(o * hz), (uint32_t)(w * hz));
        }
        disp.est_modo = 1, disp.est_alto_s = 0, disp.est_hambre = 1, disp.est_g = 0;
        disp.c.est_entradas++;
    }
    t0 = disp_ns();
    k = au_rem_necesita(&disp.rem, n, paso);
    if (k > DISP_ENT_MAX) k = DISP_ENT_MAX;
    if (disp.est_modo == 1) {
        /* RKO (11/12/26 12:31) — T9.19 (C2): el margen, de cfg (0 = el de serie: 2 fotos desde las 13:02; antes 3) */
        const double ob = (double)(disp.est.s + disp.est.w + (disp.cfg.est_margen_fotos ? disp.cfg.est_margen_fotos : 2u) * 801u);
        double g;
        anillo_tomar(au_est_libre(&disp.est));
        g = (double)disp.est.n_ent; /* la entrada guardada (un paso necesita S + W) */
        if (disp.est_hambre && g >= ob) disp.est_hambre = 0, disp.est_g = g; /* lleno: vuelve a sonar (en rampa) */
        disp.est_g += (g - disp.est_g) * (1.0 - exp(-dt / 0.15));
        g = disp.est_g;
        tempo = rel * (1.0 + 0.5 * (g - ob) / ob);
        if (tempo < 0.08) tempo = 0.08;
        if (disp.cfg.est_tempo_min_pct > 8u && disp.cfg.est_tempo_min_pct <= 100u && tempo < disp.cfg.est_tempo_min_pct / 100.0)
            tempo = disp.cfg.est_tempo_min_pct / 100.0; /* RKO (11/12/26 12:27) — T9.19 (C2): el suelo elegido (salida_disp.h) */
        if (tempo > 1.1) tempo = 1.1;
        /* salir: el ritmo de entrada ≥ 99 % con la entrada casi llena, 1,5 s en total (lo que no cumple, descuenta a la mitad: el vaivén de los frames) */
        if (!pausa && rel >= 0.99 && g >= 0.8 * ob) disp.est_alto_s += dt;
        else if ((disp.est_alto_s -= dt / 2) < 0) disp.est_alto_s = 0;
        if ((pausa && cb_g == 0) || disp.est_hambre) { /* el menú abierto, o llenándose: silencio sin gastar */
            memset(disp.ent, 0, (size_t)k * 4u);
            cb_g = 0;
        } else {
            const uint64_t p0 = disp.est.pasos;
            got = au_est_sacar(&disp.est, disp.ent, k, tempo);
            disp.c.est_pasos += disp.est.pasos - p0;
            if (got < k) { /* sin entrada para un paso: falta (fundido de lo que haya y silencio; la vuelta sube en rampa) */
                uint32_t f = got < 64 ? got : 64, i;
                for (i = 0; i < f; i++) {
                    int32_t q = (int32_t)(f - i);
                    disp.ent[2 * (got - f + i)] = (int16_t)(disp.ent[2 * (got - f + i)] * q / (int32_t)(f + 1));
                    disp.ent[2 * (got - f + i) + 1] = (int16_t)(disp.ent[2 * (got - f + i) + 1] * q / (int32_t)(f + 1));
                }
                memset(disp.ent + 2 * got, 0, (size_t)(k - got) * 4u);
                disp.c.est_faltas++; /* una por episodio: luego, en silencio hasta llenarse */
                atomic_fetch_add(&st_subflujos, 1);
                est_ganancia(disp.ent, got);
                cb_g = 0, disp.est_hambre = 1;
            } else {
                est_ganancia(disp.ent, k);
            }
        }
        if (disp.est_alto_s >= 1.5) disp.est_modo = 2, disp.c.est_salidas++;
    } else { /* 2: drenar y volver al camino de siempre */
        got = au_est_drenar(&disp.est, disp.ent, k);
        est_ganancia(disp.ent, got);
        if (got < k) {
            cb_hambre = 0, cb_espera = 0;
            anillo_dar(disp.ent + 2 * got, (int)(k - got)); /* k ≤ 520 */
            disp.est_modo = 0, disp.est_bajo_s = 0;
            au_deriva_iniciar(&disp.der);
        }
    }
    au_rem_hacer(&disp.rem, disp.ent, sal, n, paso);
    atomic_fetch_add_explicit(&st_llamadas, 1, memory_order_relaxed);
    disp.c.bloques++;
    disp.c.entrada += k;
    disp.c.est_bloques++;
    disp.c.est_tempo_suma += tempo;
    if (disp.c.est_tempo_min == 0 || tempo < disp.c.est_tempo_min) disp.c.est_tempo_min = tempo;
    disp.c.est_us += (double)(disp_ns() - t0) / 1000.0;
    {
        double lat = (double)(au_est_guardado(&disp.est) + (atomic_load(&pcm_esc) - atomic_load(&pcm_lec))) / (double)AU_HZ + dt;
        disp.lat_suma += lat * 1000.0;
        if (lat * 1000.0 > disp.c.lat_max_ms) disp.c.lat_max_ms = lat * 1000.0;
        { /* RKO (11/12/26 12:31) — T9.19 (C2): el mismo retraso en tiempo REAL (lo guardado sale a tempo; R, 12:29) */
            const double r = ((lat - dt) / (tempo > 0.01 ? tempo : 0.01) + dt) * 1000.0;
            disp.c.est_retraso_suma_ms += r;
            if (r > disp.c.est_retraso_max_ms) disp.c.est_retraso_max_ms = r;
        }
    }
}

/* el dispositivo: la Vita (sceAudioOut, MAIN, 48 000 Hz estéreo, bloqueante) o el nulo (duerme hasta la hora del bloque siguiente) */
static int dev_abrir(void) {
#ifdef __vita__
    int vol[2] = {SCE_AUDIO_VOLUME_0DB, SCE_AUDIO_VOLUME_0DB};
    int p = sceAudioOutOpenPort(SCE_AUDIO_OUT_PORT_TYPE_MAIN, (int)AU_DISP_GRANO, (int)AU_DISP_HZ, SCE_AUDIO_OUT_MODE_STEREO);

    if (p < 0) {
        disp.c.error = p;
        fprintf(stderr, "scon4: audio: sceAudioOutOpenPort(MAIN, %u, %u, estéreo) = 0x%08X: sin dispositivo\n", AU_DISP_GRANO, AU_DISP_HZ, (unsigned)p);
        return -1;
    }
    sceAudioOutSetVolume(p, (SceAudioOutChannelFlag)(SCE_AUDIO_VOLUME_FLAG_L_CH | SCE_AUDIO_VOLUME_FLAG_R_CH), vol);
    disp.puerto = p;
#else
    disp.puerto = 0; /* el nulo */
#endif
    disp.c.puerto = disp.puerto;
    return 0;
}
static void dev_sacar(const int16_t* b, uint32_t n) {
#ifdef __vita__
    int r = sceAudioOutOutput(disp.puerto, b);
    (void)n;
    if (r < 0) disp.c.error = r;
#else
    /* la hora del final de este bloque en el reloj del nulo (deriva_ppm: + = más rápido = bloques más cortos) */
    uint64_t fin;
    struct timespec ts;

    (void)b;
    if (disp.t_ini_ns == 0) disp.t_ini_ns = disp_ns();
    fin = disp.t_ini_ns + (uint64_t)((double)disp.c.bloques * n * 1e9 / (double)AU_DISP_HZ / (1.0 + disp.cfg.deriva_ppm * 1e-6));
    ts.tv_sec = (time_t)(fin / 1000000000u), ts.tv_nsec = (long)(fin % 1000000000u);
    while (clock_nanosleep(CLOCK_MONOTONIC, TIMER_ABSTIME, &ts, NULL) == EINTR) {}
#endif
}
static void dev_cerrar(void) {
#ifdef __vita__
    if (disp.puerto >= 0) sceAudioOutReleasePort(disp.puerto);
#endif
    disp.puerto = -1;
}

static int disp_hilo(void* arg) {
    (void)arg;
    disp.c.fp_hilo = disp_fp_leer();
    if (disp.cfg.con_fp) disp_fp_poner(disp.cfg.fp);
    while (!atomic_load_explicit(&disp.parar, memory_order_acquire)) {
        uint64_t t0 = disp_ns(), t1, t2;
        double b;

        int16_t* sal = disp.sal[disp.sal_i];

        disp.sal_i ^= 1u; /* T9.14 (A): el otro, la vuelta siguiente (este sigue en cola en el dispositivo) */
        if (disp.cfg.estirar) disp_bloque_est(sal, AU_DISP_GRANO); /* T9.19 (C) */
        else disp_bloque(sal, AU_DISP_GRANO);
        if (disp.volc && disp.volc_n < disp.volc_max && (disp.c.bloques - 1) * AU_DISP_GRANO >= disp.volc_desde) {
            uint32_t k = disp.volc_max - disp.volc_n < AU_DISP_GRANO ? disp.volc_max - disp.volc_n : AU_DISP_GRANO;
            memcpy(disp.volc + 2 * disp.volc_n, sal, (size_t)k * 4u);
            disp.volc_n += k;
        }
        t1 = disp_ns();
        dev_sacar(sal, AU_DISP_GRANO);
        t2 = disp_ns();
        b = (double)(t1 - t0) / 1000.0;
        disp.bloque_suma += b;
        if (b > disp.c.bloque_us_max) disp.c.bloque_us_max = b;
        disp.espera_suma += (double)(t2 - t1) / 1000.0;
        if (disp.c.bloques > 16) { /* T9.14 (A): tardes y huecos (tras el arranque: los primeros llenan la cola del dispositivo sin esperar) */
            double iv = disp.t2_ant ? (double)(t2 - disp.t2_ant) / 1e6 : 0;
            if (t2 - t1 < 1000000u) disp.c.tardes++;
            if (iv > 1.25e3 * AU_DISP_GRANO / AU_DISP_HZ) disp.c.huecos++;
            if (iv > disp.c.hueco_max_ms) disp.c.hueco_max_ms = iv;
        }
        disp.t2_ant = t2;
    }
    return 0;
}
static void* disp_hilo_pth(void* arg) {
    disp_hilo(arg);
    return NULL;
}

/* crea un hilo con los ganchos (la Vita: plat_hilo_crear) o con pthread; 0 = bien */
static int hilo_nuevo(const char* nombre, int (*fn)(void*), void* (*fn_pth)(void*), unsigned pila, unsigned nucleos, int prio, int* h, pthread_t* th) {
    if (disp.hilos.crear) {
        *h = disp.hilos.crear(nombre, fn, NULL, pila, nucleos, prio);
        return *h >= 0 ? 0 : -1;
    }
    *h = -1;
#ifdef __vita__ /* la Vita no enlaza pthread: sin ganchos, sin hilo */
    (void)fn_pth, (void)th;
    return -1;
#else
    return pthread_create(th, NULL, fn_pth, NULL) == 0 ? 0 : -1;
#endif
}
static void hilo_esperar(int* h, pthread_t* th) {
    if (*h >= 0 && disp.hilos.esperar) disp.hilos.esperar(*h, NULL, 0);
#ifndef __vita__
    else pthread_join(*th, NULL);
#else
    (void)th;
#endif
    *h = -1;
}

int au_disp_abrir(const AuDispCfg* c) {
    if (atomic_load(&disp.vivo)) return 0;
    if (c) disp.cfg = *c;
    disp_reiniciar(disp.cfg.colchon);
    if (dev_abrir() != 0) return -1;
    disp.t_ini_ns = 0;
    atomic_store(&disp.parar, 0);
    /* más prioridad que el hilo de audio (en la Vita, menos es más: 0x10000100 es la de serie): la salida no debe esperar al mezclador */
    if (hilo_nuevo("scon4-disp", disp_hilo, disp_hilo_pth, 256u << 10, disp.cfg.nucleos, disp.hilos.crear ? 0x10000100 - 8 : 0, &disp.h, &disp.th) != 0) {
        fprintf(stderr, "scon4: audio: no se puede crear el hilo del dispositivo\n");
        dev_cerrar();
        return -1;
    }
    disp.c.abierto = 1;
    atomic_store(&disp.vivo, 1);
    return 0;
}
void au_disp_meter(const int16_t* pcm, uint32_t n) { pcm_meter(pcm, n); }
uint32_t au_disp_nivel(void) { return atomic_load(&pcm_esc) - atomic_load(&pcm_lec); }
void au_disp_volcado(int16_t* buf, uint32_t max, uint32_t desde) { disp.volc = buf, disp.volc_max = buf ? max : 0, disp.volc_n = 0, disp.volc_desde = desde; }
uint32_t au_disp_volcadas(void) { return disp.volc_n; }
static void disp_cuentas_al_dia(void) {
    uint64_t nb = disp.c.bloques;

    disp.c.faltas = atomic_load(&st_subflujos);
    disp.c.recortes = atomic_load(&st_saltos);
    disp.c.perdidas = atomic_load(&st_perdidas);
    disp.c.lat_media_ms = nb ? disp.lat_suma / (double)nb : 0;
    disp.c.bloque_us_media = nb ? disp.bloque_suma / (double)nb : 0;
    disp.c.espera_us_media = nb ? disp.espera_suma / (double)nb : 0;
    disp.c.razon = disp.der.razon, disp.c.razon_min = disp.der.razon_min, disp.c.razon_max = disp.der.razon_max;
    disp.c.mezcla_us = atomic_load(&disp.mezcla_ns) / 1000u, disp.c.mezcla_fotos = atomic_load(&disp.mezcla_fotos); /* T9.19 (C) */
}
void au_disp_cerrar(void) {
    if (!atomic_load(&disp.vivo)) return;
    atomic_store(&disp.parar, 1);
    hilo_esperar(&disp.h, &disp.th);
    dev_cerrar();
    disp_cuentas_al_dia();
    atomic_store(&disp.vivo, 0);
}
void au_disp_cuentas(AuDispCuentas* c) {
    if (!atomic_load(&disp.vivo)) {
        *c = disp.c;
        return;
    }
    *c = disp.c; /* con el hilo vivo: aproximado (sin cerrojo) */
    c->faltas = atomic_load(&st_subflujos), c->recortes = atomic_load(&st_saltos), c->perdidas = atomic_load(&st_perdidas);
    c->mezcla_us = atomic_load(&disp.mezcla_ns) / 1000u, c->mezcla_fotos = atomic_load(&disp.mezcla_fotos); /* T9.19 (C) */
}
void au_disp_prueba_reiniciar(unsigned colchon) { disp_reiniciar(colchon); }
void au_disp_prueba_bloque(int16_t* sal, uint32_t n) {
    while (n > 0) { /* de grano en grano como mucho (la entrada de un bloque cabe en disp.ent) */
        uint32_t k = n > AU_DISP_GRANO ? AU_DISP_GRANO : n;
        if (disp.cfg.estirar) disp_bloque_est(sal, k); /* T9.19 (C) */
        else disp_bloque(sal, k);
        sal += 2 * k, n -= k;
    }
    disp_cuentas_al_dia();
}

#ifdef SCON4_AUDIO_SDL
static SDL_AudioStream* sdl_st;
static float sdl_cociente = 1.0f, cociente_min = 1.0f, cociente_max = 1.0f;
static double nivel_media = -1, integral;

/* SDL pide additional bytes: los da del anillo con las rampas (anillo_dar); nunca bloquea */
static void SDLCALL sdl_pedir(void* ud, SDL_AudioStream* st, int additional, int total) {
    int16_t b[2 * 512];
    int n = additional / 4;

    (void)ud, (void)total;
    atomic_fetch_add_explicit(&st_llamadas, 1, memory_order_relaxed);
    if ((unsigned)n > atomic_load_explicit(&st_pedido_max, memory_order_relaxed)) atomic_store_explicit(&st_pedido_max, (unsigned)n, memory_order_relaxed);
    while (n > 0) {
        int k = n > 512 ? 512 : n;

        anillo_dar(b, k);
        SDL_PutAudioStreamData(st, b, k * 4);
        n -= k;
    }
}

static int sdl_abrir(void) {
    SDL_AudioSpec spec;

    cb_g = 0, cb_hambre = 1, cb_pausa_ant = 0, cb_mono = 0, cb_espera = 0, nivel_media = -1, integral = 0;
    sdl_cociente = cociente_min = cociente_max = 1.0f;
    if (!SDL_InitSubSystem(SDL_INIT_AUDIO)) {
        fprintf(stderr, "scon4: audio: SDL_InitSubSystem(SDL_INIT_AUDIO): %s (sigue sin dispositivo)\n", SDL_GetError());
        return -1;
    }
    {   /* ≈ 21 ms de búfer del dispositivo (lo pide; el controlador decide); SCON4_AUDIO_BUFER=N lo cambia (0 = lo de SDL)
         * RKO (15/11/26 09:25) — T8.3 (R): 1024 por defecto (antes 512): es lo que SDL3 pide solo a 48 kHz; con PipeWire el búfer pedido baja el
         * «quantum» de TODO el grafo (los demás programas también); la latencia la marca el anillo (≥ 50 ms), no esto; y es solo música
         * (sin sincronía con efectos hasta MusyX, T8.16). 512 sigue disponible con SCON4_AUDIO_BUFER=512. */
        const char* b = getenv("SCON4_AUDIO_BUFER");
        if (b == NULL || *b == 0) b = "1024";
        if (strcmp(b, "0") != 0) SDL_SetHint(SDL_HINT_AUDIO_DEVICE_SAMPLE_FRAMES, b);
    }
    spec.format = SDL_AUDIO_S16;
    spec.channels = 2;
    spec.freq = (int)AU_HZ;
    sdl_st = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, sdl_pedir, NULL);
    if (sdl_st == NULL) {
        fprintf(stderr, "scon4: audio: SDL_OpenAudioDeviceStream: %s (sigue sin dispositivo)\n", SDL_GetError());
        SDL_QuitSubSystem(SDL_INIT_AUDIO);
        return -1;
    }
    SDL_ResumeAudioStreamDevice(sdl_st);
    return 0;
}

/* hilo de audio, tras meter PCM: corrige la deriva con el cociente de frecuencia hacia el objetivo */
static void sdl_sincronizar(void) {
    unsigned hay = atomic_load(&pcm_esc) - atomic_load(&pcm_lec);
    double err;
    float c;

    if (sdl_st == NULL) return;
    if (diag >= 2) {   /* SCON4_AUDIO_DIAG=2: el nivel del anillo en cada foto (stderr) */
        static unsigned nf;
        if (++nf % 30 == 0)
            fprintf(stderr, "scon4: audio: nivel %u media %.0f cociente %.4f subflujos %u consumidas %llu\n", hay, nivel_media, sdl_cociente,
                    atomic_load(&st_subflujos), (unsigned long long)atomic_load(&consumidas));
    }
    nivel_media = nivel_media < 0 ? hay : nivel_media + (hay - nivel_media) / 64.0;
    /* PI sobre el desfase en segundos (+ media foto: el anillo sube a saltos de ≈ 800): la parte proporcional sigue los tirones y la
     * integral se come la deriva constante entre el reloj del dispositivo y el del juego (hasta ±0,5 %, sin acumular más) */
    err = (nivel_media - (objetivo_de(atomic_load(&st_pedido_max)) + 400.0)) / (double)AU_HZ;
    integral += err / 59.94;
    if (integral > 0.2) integral = 0.2;
    if (integral < -0.2) integral = -0.2;
    err = err * 0.05 + integral * 0.025;
    c = (float)(1.0 + (err > 0.005 ? 0.005 : err < -0.005 ? -0.005 : err));
    if (c > sdl_cociente + 0.0002f || c < sdl_cociente - 0.0002f) {
        sdl_cociente = c;
        SDL_SetAudioStreamFrequencyRatio(sdl_st, c);
        if (c < cociente_min) cociente_min = c;
        if (c > cociente_max) cociente_max = c;
    }
}

static void sdl_cerrar(void) {
    if (sdl_st == NULL) return;
    SDL_DestroyAudioStream(sdl_st);
    sdl_st = NULL;
    SDL_QuitSubSystem(SDL_INIT_AUDIO);
}
#endif

/* --------------------------------------------------------------------------------------------------------- hilo de audio ---- */
/* RKO (20/11/26 01:21) — T8.16 (C): lo que emite la música, mezclado con los efectos de esas mismas muestras: al WAV (sin las opciones del menú) y a
 * SDL (con el volumen «musica» solo en la música; el «general» lo pone el callback). Por trozos de 1024 como mucho (los del render) */
static void emitir(void* ctx, const int16_t* pcm, uint32_t n) {
    int16_t m[2 * 1024], w[2 * 1024], d[2 * 1024];
    int32_t gf = op_sin_efectos ? 0 : 65536;
    uint32_t i;

    (void)ctx;
    while (n > 0) {
        uint32_t k = n > 1024 ? 1024 : n;
        const int16_t* mw = pcm; /* la música del WAV: tal cual, o a cero con SCON4_AUDIO_MUSICA=0 */

        if (op_sin_musica) {
            memset(m, 0, (size_t)k * 4);
            mw = m;
        }
        if (usa_sdl) { /* la música de SDL con el volumen «musica», en rampa a lo largo del trozo (sin chasquido al mover la opción) */
            int32_t obj = op_sin_musica ? 0 : 65536 * atomic_load_explicit(&op_musica, memory_order_relaxed) / 100, g0 = g_musica_sdl;

            for (i = 0; i < k; i++) {
                int32_t g = g0 + (int32_t)((int64_t)(obj - g0) * (int32_t)(i + 1) / (int32_t)k);
                d[2 * i] = (int16_t)((int32_t)pcm[2 * i] * g / 65536);
                d[2 * i + 1] = (int16_t)((int32_t)pcm[2 * i + 1] * g / 65536);
            }
            g_musica_sdl = obj;
        }
        /* RKO (20/11/26 07:05) — T8.17 (B): los efectos de SDL con el deslizador «efectos» del port, en rampa por trozo como la música; el WAV, sin él */
        if (efx_ok) {
            int32_t ge = op_sin_efectos ? 0 : 65536 * atomic_load_explicit(&op_efectos, memory_order_relaxed) / 100, g0 = g_efectos_sdl;

            au_fx_mezclar_g(&efx, mix_pos, k, gf, mw, w, g0, ge, usa_sdl ? d : NULL, d);
            g_efectos_sdl = ge;
        } else {
            memcpy(w, mw, (size_t)k * 4);
        }
        mix_pos += k;
        if (wav_dtk) wav_dtk_escribir(pcm, k); /* T8.18 (C) */
        if (wav) wav_escribir(w, k);
        if (usa_sdl) pcm_meter(d, k);
        pcm += 2 * k, n -= k;
    }
}

static void dormir_ms(long ms) {
    struct timespec ts = {0, ms * 1000000L};

    while (nanosleep(&ts, &ts) != 0 && errno == EINTR) {}
}

static double real_ini, real_fin; /* diagnóstico: reloj de pared de la primera y la última foto (solo SCON4_AUDIO_DIAG; nada lo usa) */
static int64_t virt_ini, virt_fin;
static double ahora_s(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double)ts.tv_sec + ts.tv_nsec * 1e-9;
}

/* la foto de la música, al render */
static void hacer_musica(const AuFoto* f) {
    if (diag) {
        if (atomic_fetch_add(&fotos_render, 1) == 0) real_ini = ahora_s(), virt_ini = f->t;
        real_fin = ahora_s(), virt_fin = f->t;
    } else {
        atomic_fetch_add(&fotos_render, 1);
    }
    if (grabar.fp) mxg_musica(&grabar, f); /* T8.25 (B) */
    au_render_foto(&render, f);
    efx.frame = f->frame; /* T8.16 (C): para la traza de los efectos */
}

/* RKO (20/11/26 01:21) — T8.16 (C): un evento del flujo de la DSP (en el orden de la simulación) */
static void hacer_evento(const DspEvento* e) {
    if (grabar.fp) { /* T8.25 (B) */
        if (e->tipo == DSP_EV_ARAM) mxg_aram(&grabar, e->aram, e->datos, e->bytes);
        else if (e->tipo == DSP_EV_FOTO) mxg_foto(&grabar, gos_dsp_evento_foto(e));
        else mxg_perdido(&grabar, e->aram);
    }
    if (!efx_ok) return;
    if (e->tipo == DSP_EV_FOTO) reducido_aplicar(); /* RKO (06/12/26 17:36) — T9.14 (A): «sonido reducido», entre dos tics */
    if (e->tipo == DSP_EV_ARAM) au_fx_aram(&efx, e->aram, e->datos, e->bytes);
    else if (e->tipo == DSP_EV_FOTO) au_fx_foto(&efx, gos_dsp_evento_foto(e), render.hay_prev, render.t0);
    else au_fx_perdido(&efx, e->aram);
}

/* RKO (20/11/26 01:21) — T8.16 (C): lo siguiente en el orden de la simulación: la foto de la música o el evento de la DSP con el número que toca.
 * 1 = hecho uno; 0 = el que toca aún no ha llegado. Con «cerrando» (todo publicado ya), un hueco de numeración (un evento que ni el
 * PERDIDO pudo reservar) se salta al menor de los que haya */
static int siguiente(int cerrando) {
    const AuFoto* m = cola_mirar();
    const DspEvento* e;
    AuFoto f;

    if (!con_flujo) {
        if (m == NULL) return 0;
        cola_sacar(&f);
        hacer_musica(&f);
        return 1;
    }
    if (m != NULL && m->sec == sec_sig) {
        cola_sacar(&f);
        hacer_musica(&f);
        sec_sig++;
        return 1;
    }
    e = gos_dsp_flujo_mirar();
    if (e != NULL && e->secuencia == sec_sig) {
        hacer_evento(e);
        gos_dsp_flujo_avanzar();
        sec_sig++;
        return 1;
    }
    { /* RKO (23/11/26 21:35) — T8.24 (D): un bloque de la AI DMA leído de la RAM (el vídeo) */
        const AiEvento* x = ai_mirar();
        if (x != NULL && x->secuencia == sec_sig) {
            if (grabar.fp) mxg_ai(&grabar, x->t0, x->medios, x->lr, x->n); /* T8.25 (B) */
            if (efx_ok) au_fx_ai(&efx, x->t0, render.hay_prev, render.t0, x->lr, x->n, x->medios);
            ai_avanzar();
            sec_sig++;
            return 1;
        }
        if (cerrando && (m != NULL || e != NULL || x != NULL)) {
            uint64_t a = m ? m->sec : UINT64_MAX, b = e ? e->secuencia : UINT64_MAX, c = x ? x->secuencia : UINT64_MAX;
            uint64_t mn = a < b ? a : b;
            if (c < mn) mn = c;
            if (mn > sec_sig) {
                huecos_sec++;
                sec_sig = mn;
                return 1;
            }
        }
    }
    return 0;
}

static void* hilo_audio(void* arg);
#ifdef __vita__
/* RKO (06/12/26 17:36) — T9.14 (A): el hilo de audio con los ganchos: el entorno de coma flotante de la configuración (el del hilo que abrió) */
static int hilo_audio_vita(void* arg) {
    if (disp.cfg.con_fp) disp_fp_poner(disp.cfg.fp);
    hilo_audio(arg);
    return 0;
}
#endif
static void* hilo_audio(void* arg) {
    (void)arg;
    for (;;) {
        /* RKO (15/11/26 09:25) — T8.3 (R): «terminar» se lee ANTES de vaciar la cola. Antes se leía después de ver la cola vacía: si el hilo
         * se quedaba sin CPU entre ese cola_sacar vacío y la lectura, la última foto que au_frame publicó justo antes de exit() se
         * perdía (WAV un frame más corto: no repetible). Leído antes (seq_cst, posterior a las publicaciones en el productor), todo lo
         * publicado se ve en la pasada que sigue. */
        int fin = atomic_load(&terminar) && !atomic_load(&retener);
        int hubo = 0;
        uint64_t tm0 = disp_ns(); /* T9.19 (C): el reloj del mezclador (solo diagnóstico) */

        while (!atomic_load(&retener) && siguiente(fin)) hubo++;
        if (hubo) atomic_fetch_add_explicit(&disp.mezcla_ns, disp_ns() - tm0, memory_order_relaxed),
                  atomic_fetch_add_explicit(&disp.mezcla_fotos, (unsigned long long)hubo, memory_order_relaxed);
#ifdef SCON4_AUDIO_SDL
        if (hubo && usa_sdl) sdl_sincronizar();
#endif
        if (!hubo) {
            if (fin) break; /* au_cerrar ya volcó todo antes de pedirlo (y esta pasada lo ha visto: «fin» se leyó antes) */
            dormir_ms(1);
        }
    }
    return NULL;
}

/* -------------------------------------------------------------------------------------- pruebas (audio/salida_prueba.h) ---- */
/* RKO (15/11/26 08:25) — T8.3 (A) */
void au_prueba_foto(const AuFoto* f) {
    AuFoto c;

    if (!abierto) return;
    c = *f;
    c.n = ++n_foto;
    c.sec = gos_dsp_flujo_secuencia(); /* RKO (20/11/26 01:21) — T8.16 (C) */
    encolar(&c);
}
void au_prueba_retener(int on) { atomic_store(&retener, on ? 1 : 0); }
void au_prueba_cuentas(AuCuentas* c) {
    memset(c, 0, sizeof *c);
    c->abierto = abierto;
    c->hilo = abierto;
    c->sdl = usa_sdl;
    c->wav = wav != NULL;
    c->fotos_render = atomic_load(&fotos_render);
    c->muestras = render.emitidas; /* (sin cerrojo: exacto tras au_cerrar o con el hilo retenido) */
    c->pendientes = (uint32_t)npend;
    c->subflujos = atomic_load(&st_subflujos);
    c->saltos = atomic_load(&st_saltos);
    c->perdidas = atomic_load(&st_perdidas);
    c->consumidas = atomic_load(&consumidas);
}

/* ------------------------------------------------------------------------------------------------------------- interfaz ---- */
void au_frame(void) {
    AuFoto f;

    if (!abierto) return;
    memset(&f, 0, sizeof f);
    f.n = ++n_foto;
    f.frame = DP(gu32, AU_FRAME_LOGICO)->v;
    f.t = (int64_t)OSGetTime();
    gos_dvd_stream(&f.s);
    f.vol_l = AIGetStreamVolLeft();
    f.vol_r = AIGetStreamVolRight();
    f.dtk_misma = dtk_misma();
    f.sin_hueco = (uint8_t)atomic_load_explicit(&op_sin_hueco, memory_order_relaxed);
    f.dtk_estado = (uint8_t)lbl_8027729C.v;
    f.dtk_vol_l = lbl_8027728D.v;
    f.dtk_vol_r = lbl_8027728C.v;
    f.sec = gos_dsp_flujo_secuencia(); /* RKO (20/11/26 01:21) — T8.16 (C): el orden común con el flujo de la DSP */
    encolar(&f);
}

int au_abrir(const char* iso_ruta, int sdl, const char* wav_ruta) {
    const char* d;

    if (abierto || !gos_sonido()) return 0;
#if !defined(SCON4_AUDIO_SDL) && !defined(__vita__) /* RKO (06/12/26 17:36) — T9.14 (A): la Vita tiene su dispositivo propio */
    if (sdl) fprintf(stderr, "scon4: audio: este binario no tiene SDL3 (-DSCON4_SDL=OFF): sin dispositivo\n");
    sdl = 0;
#endif
    if (wav_ruta != NULL && wav_ruta[0] == 0) wav_ruta = NULL;
    if (!sdl && wav_ruta == NULL) return 0;
    /* todo a cero (las pruebas abren y cierran varias veces; no hay ningún hilo nuestro vivo aquí; el dispositivo aún no está abierto) */
    atomic_store(&terminar, 0);
    atomic_store(&cola_esc, 0), atomic_store(&cola_lec, 0), atomic_store(&pcm_esc, 0), atomic_store(&pcm_lec, 0);
    atomic_store(&fotos_render, 0), atomic_store(&consumidas, 0);
    atomic_store(&st_subflujos, 0), atomic_store(&st_saltos, 0), atomic_store(&st_perdidas, 0);
    atomic_store(&st_pedido_max, 0), atomic_store(&st_llamadas, 0);
    n_foto = 0;
    if (au_iso_abrir(&iso, iso_ruta) != 0) {
        fprintf(stderr, "scon4: audio: no se puede abrir la ISO %s: sin música\n", iso_ruta ? iso_ruta : "(nula)");
        return -1;
    }
    if (wav_ruta != NULL) {
        wav = fopen(wav_ruta, "wb");
        if (wav == NULL) {
            fprintf(stderr, "scon4: SCON4_AUDIO_WAV: no se puede escribir %s\n", wav_ruta);
            au_iso_cerrar(&iso);
            return -1;
        }
        wav_cabecera(wav, 0);
        wav_muestras = 0;
    }
    { /* RKO (22/11/26 20:11) — T8.18 (C): la música sola (SCON4_AUDIO_WAV_DTK), solo junto a SCON4_AUDIO_WAV */
        const char* t = getenv("SCON4_AUDIO_WAV_DTK");
        if (wav != NULL && t && *t) {
            wav_dtk = fopen(t, "wb");
            if (wav_dtk == NULL) fprintf(stderr, "scon4: SCON4_AUDIO_WAV_DTK: no se puede escribir %s\n", t);
            else wav_cabecera(wav_dtk, 0), wav_dtk_muestras = 0;
        }
    }
#ifdef SCON4_AUDIO_SDL
    if (sdl && sdl_abrir() == 0) usa_sdl = 1;
#endif
#ifdef __vita__ /* RKO (06/12/26 17:36) — T9.14 (A): el dispositivo propio (usa_sdl = «hay dispositivo»: emitir mete en el anillo de PCM) */
    if (sdl && au_disp_abrir(disp.con_cfg ? &disp.cfg : NULL) == 0) usa_sdl = 1;
#endif
    if (wav == NULL && !usa_sdl) {
        au_iso_cerrar(&iso);
        return 0;
    }
    d = getenv("SCON4_AUDIO_DIAG");
    diag = d && *d && strcmp(d, "0") != 0 ? atoi(d) > 1 ? 2 : 1 : 0;
    d = getenv("SCON4_AUDIO_SIN_HUECO"); /* pruebas y escenarios sin ventana (con ella, la opción del menú F10) */
    if (d && *d && strcmp(d, "0") != 0) au_sin_hueco(1);
    /* RKO (20/11/26 01:22) — T8.16 (C): los efectos: sus opciones, la ARAM del host y el flujo de la DSP (antes de que corra la simulación: así la ARAM
     * del host empieza igual que la de la consola, a cero, y ve todas las escrituras) */
    d = getenv("SCON4_AUDIO_EFECTOS");
    op_sin_efectos = d && strcmp(d, "0") == 0;
    d = getenv("SCON4_AUDIO_MUSICA");
    op_sin_musica = d && strcmp(d, "0") == 0;
    mix_pos = 0, sec_sig = 1, huecos_sec = 0;
    g_musica_sdl = op_sin_musica ? 0 : 65536 * atomic_load(&op_musica) / 100;
    /* RKO (20/11/26 07:05) — T8.17 (B): el deslizador «efectos» y el remuestreo de los efectos (SCON4_AUDIO_REMUESTREO=lineal|fir; fir por defecto) */
    g_efectos_sdl = op_sin_efectos ? 0 : 65536 * atomic_load(&op_efectos) / 100;
    d = getenv("SCON4_AUDIO_REMUESTREO");
    op_lineal = d && strcmp(d, "lineal") == 0;
    if (d && *d && strcmp(d, "lineal") != 0 && strcmp(d, "fir") != 0)
        fprintf(stderr, "scon4: SCON4_AUDIO_REMUESTREO=%s: no lo conozco (lineal o fir); sigue con fir\n", d);
    efx_ok = au_fx_iniciar(&efx, op_sin_efectos) == 0;
    if (!efx_ok) fprintf(stderr, "scon4: audio: sin memoria para la ARAM del host: sin efectos\n");
    if (efx_ok) {
        efx.lineal = op_lineal;
        d = getenv("SCON4_AUDIO_AUX"); /* RKO (20/11/26 07:07) — T8.17 (B): 0 = sin los auxiliares de A (escuchar sin la reverb y el eco) */
        op_sin_aux = d && strcmp(d, "0") == 0;
        au_fx_sin_aux(&efx, op_sin_aux);
        d = getenv("SCON4_AUDIO_REDUCIDO"); /* RKO (06/12/26 17:36) — T9.14 (A): «sonido reducido» desde el principio (después manda au_sonido_reducido) */
        if (d && *d && strcmp(d, "0") != 0) au_sonido_reducido(1);
        reducido_puesto = -1;
        d = getenv("SCON4_AUDIO_EFECTOS_TRAZA"); /* herramienta: una línea por arranque y corte de voz (hora, frame, voz, muestra del WAV) */
        if (d && *d) {
            efx.traza = fopen(d, "w");
            if (efx.traza == NULL) fprintf(stderr, "scon4: SCON4_AUDIO_EFECTOS_TRAZA: no se puede escribir %s\n", d);
            else fprintf(efx.traza, "# hora\tframe\tqué\tvoz\tsubtrama\tmuestra_wav\tsuena_desde\n");
        }
        d = getenv("SCON4_AUDIO_WAV_DSP"); /* RKO (22/11/26 20:10) — T8.18 (C): herramienta: la salida de la DSP a 32 029 Hz (como dspdump.wav de Dolphin) */
        if (d && *d) {
            efx.wav_dsp = fopen(d, "wb");
            if (efx.wav_dsp == NULL) fprintf(stderr, "scon4: SCON4_AUDIO_WAV_DSP: no se puede escribir %s\n", d);
            else wav_cabecera_hz(efx.wav_dsp, 0, AU_DSP_HZ), efx.wav_dsp_muestras = 0;
        }
        gos_dsp_flujo_abrir();
    }
    con_flujo = efx_ok && gos_dsp_flujo_abierto();
    d = getenv("SCON4_AUDIO_GRABAR"); /* RKO (24/11/26 09:25) — T8.25 (B): herramienta, la grabación MXG1 del hilo de audio (audio/grabacion.h) */
    if (d && *d && mxg_abrir(&grabar, d) != 0) fprintf(stderr, "scon4: SCON4_AUDIO_GRABAR: no se puede escribir %s\n", d);
    if (con_flujo) ai_cola_abrir(); /* RKO (23/11/26 21:35) — T8.24 (D): la cola de la AI DMA (sin memoria: sin ella, el vídeo mudo) */
    au_render_iniciar(&render, au_iso_leer, &iso, emitir, NULL);
#ifdef __vita__ /* RKO (06/12/26 17:36) — T9.14 (A): con los ganchos (plat_hilo_crear: trampolín por hilo) y en sus núcleos; pila de 1 MiB */
    if (hilo_nuevo("scon4-audio", hilo_audio_vita, hilo_audio, 1u << 20, disp.nuc_audio, 0, &disp.h_audio, &hilo) != 0) {
#else
    if (pthread_create(&hilo, NULL, hilo_audio, NULL) != 0) {
#endif
        fprintf(stderr, "scon4: audio: no se puede crear el hilo de audio\n");
        gos_dsp_flujo_cerrar(), con_flujo = 0;
        ai_cola_cerrar(); /* T8.24 (D) */
        if (efx.traza) fclose(efx.traza), efx.traza = NULL;
        if (efx.wav_dsp) fclose(efx.wav_dsp), efx.wav_dsp = NULL;
        if (grabar.fp) mxg_cerrar(&grabar); /* T8.25 (B) */
        if (efx_ok) au_fx_cerrar(&efx), efx_ok = 0;
#ifdef SCON4_AUDIO_SDL
        sdl_cerrar();
#endif
#ifdef __vita__
        au_disp_cerrar(); /* T9.14 (A) */
#endif
        if (wav) fclose(wav), wav = NULL;
        if (wav_dtk) fclose(wav_dtk), wav_dtk = NULL; /* T8.18 (C) */
        au_iso_cerrar(&iso);
        usa_sdl = 0;
        return -1;
    }
    abierto = 1;
    atomic_store(&abierta_ya, 1); /* RKO (20/11/26 07:05) — T8.17 (B): au_abierta */
    gos_audio_frame = au_frame;
    if (ai_cola != NULL) gos_ai_dma_gancho = ai_gancho; /* RKO (23/11/26 21:35) — T8.24 (D) */
    atexit(au_cerrar);
    return 0;
}

#ifdef __vita__
static uint32_t disp_f0, disp_r0; /* RKO (06/12/26 18:03) — T9.14 (A): faltas y recortes al acabar de producir (cerrar_host; solo la Vita) */
#endif
/* en la pila del host (au_cerrar puede llegar por exit desde la corrutina del juego) */
static void cerrar_host(void* arg) {
    (void)arg;
    while (!pend_volcar()) dormir_ms(1); /* al salir sí se puede esperar: que el WAV lo tenga todo */
    atomic_store(&terminar, 1);
#ifdef __vita__
    hilo_esperar(&disp.h_audio, &hilo); /* RKO (06/12/26 17:36) — T9.14 (A) */
    /* RKO (06/12/26 18:03) — T9.14 (A): HALLAZGO 3c de R: las faltas y los recortes al acabar de producir (el dispositivo vacía el anillo mientras se
     * cierra: esa última falta no es del pase) */
    disp_f0 = atomic_load(&st_subflujos), disp_r0 = atomic_load(&st_saltos);
#else
    pthread_join(hilo, NULL);
#endif
    if (grabar.fp) { /* RKO (24/11/26 09:25) — T8.25 (B): la grabación, entera (el hilo ya no corre) */
        uint64_t ev = grabar.eventos[MXG_FOTO], cr = grabar.foto_cruda, by = grabar.bytes;
        int e = mxg_cerrar(&grabar);
        fprintf(stderr, "scon4: SCON4_AUDIO_GRABAR: %s; %llu bytes, %llu fotos de la DSP (%llu bytes sin comprimir)\n", e ? "ERROR al escribir" : "escrita",
                (unsigned long long)by, (unsigned long long)ev, (unsigned long long)cr);
    }
    if (wav) {
        fflush(wav);
        if (fseek(wav, 0, SEEK_SET) == 0) wav_cabecera(wav, wav_muestras);
        fclose(wav);
        wav = NULL;
    }
    if (wav_dtk) { /* T8.18 (C) */
        if (fseek(wav_dtk, 0, SEEK_SET) == 0) wav_cabecera(wav_dtk, wav_dtk_muestras);
        fclose(wav_dtk);
        wav_dtk = NULL;
    }
#ifdef SCON4_AUDIO_SDL
    sdl_cerrar();
#endif
#ifdef __vita__
    au_disp_cerrar(); /* RKO (06/12/26 17:36) — T9.14 (A): las cuentas quedan en au_disp_cuentas */
    disp.c.faltas = disp_f0, disp.c.recortes = disp_r0; /* T9.14 (A): sin el vaciado del cierre (18:03) */
#endif
    if (diag) {
        fprintf(stderr, "scon4: audio: %u fotos, %llu muestras (%.3f s), %u lecturas de la ISO, %u saltos del decodificador, %u errores; "
                        "bucles «sin hueco» %u (salidas %u); entre fotos, máx. %.1f ms y %u de más de 50 ms; origen del WAV (1.ª foto) t0=%lld",
                render.fotos, (unsigned long long)render.emitidas, (double)render.emitidas / AU_HZ, iso.lecturas, render.saltos,
                render.errores, render.bucles, render.salidas_bucle, (double)render.dt_max / 40500.0, render.dt_largos,
                (long long)render.t0);
#ifdef SCON4_AUDIO_SDL
        fprintf(stderr, "; %.3f s de reloj de pared para %.3f s virtuales", real_fin - real_ini, (double)(virt_fin - virt_ini) / 40500000.0);
        if (usa_sdl)
            fprintf(stderr, "; SDL: %u subflujos, %u saltos, %u perdidas, cociente %.4f..%.4f, %u llamadas (pedido máx. %u muestras)",
                    atomic_load(&st_subflujos), atomic_load(&st_saltos), atomic_load(&st_perdidas), cociente_min, cociente_max,
                    atomic_load(&st_llamadas), atomic_load(&st_pedido_max));
#endif
#ifdef __vita__
        if (usa_sdl) { /* RKO (06/12/26 17:36) — T9.14 (A): el dispositivo propio */
            AuDispCuentas c;
            au_disp_cuentas(&c);
            fprintf(stderr, "; dispositivo: %llu bloques, %u faltas, %u recortes, %u perdidas, latencia %.1f ms de media (máx %.1f), razón %.5f "
                            "(%.5f..%.5f), bloque %.1f µs (máx %.1f), error 0x%08X", (unsigned long long)c.bloques, c.faltas, c.recortes, c.perdidas,
                    c.lat_media_ms, c.lat_max_ms, c.razon, c.razon_min, c.razon_max, c.bloque_us_media, c.bloque_us_max, (unsigned)c.error);
        }
#endif
        fputc('\n', stderr);
        /* RKO (20/11/26 01:22) — T8.16 (C): los efectos y la ARAM del host (la simulación ya no corre: comparar con la de la consola es un punto de control) */
        if (efx_ok) {
            DspFlujoCuentas c;
            const u8* a = gos_aram_host(0);
            uint32_t dist = 0, i, pri = 0;

            gos_dsp_flujo_cuentas(&c);
            for (i = 0; i < AU_FX_ARAM; i++)
                if (efx.aram[i] != a[i] && dist++ == 0) pri = i;
            fprintf(stderr, "scon4: audio: efectos: %llu fotos de la DSP (%llu sintetizadas, %llu antes de la música, %llu recortadas, %llu "
                            "perdidas), %llu saltos de la AI, %llu tarde, %llu lejos; pico %d, %llu muestras con efectos, %llu recortes al mezclar; "
                            "coste del tic %.1f µs de media y %.1f µs máx. (informativo); flujo: %llu eventos, %llu B pendientes como mucho, "
                            "%u huecos de numeración; ARAM del host: %llu escrituras (%llu B, %llu fuera, %llu perdidas), %s",
                    (unsigned long long)efx.fotos, (unsigned long long)efx.sintetizadas, (unsigned long long)efx.antes_t0,
                    (unsigned long long)efx.recortadas, (unsigned long long)efx.perdidas_fotos, (unsigned long long)efx.saltos,
                    (unsigned long long)efx.tarde, (unsigned long long)efx.lejos, efx.pico, (unsigned long long)efx.muestras_no_cero,
                    (unsigned long long)efx.recortes_salida, efx.sintetizadas ? efx.ns_total / 1000.0 / (double)efx.sintetizadas : 0.0,
                    efx.ns_max / 1000.0, (unsigned long long)c.eventos, (unsigned long long)c.max_pendientes, huecos_sec,
                    (unsigned long long)efx.escrituras, (unsigned long long)efx.bytes_aram, (unsigned long long)efx.aram_fuera,
                    (unsigned long long)efx.perdidas_aram, dist == 0 ? "IGUAL a la de la consola" : "DISTINTA de la de la consola");
            if (dist) fprintf(stderr, " (%u bytes, el primero en 0x%06X)", dist, pri);
            fprintf(stderr, "\nscon4: audio: efectos: %llu arranques y %llu cortes de voz; %llu tics con errores de la lista (bits 0x%X), %llu sin "
                            "lista; %llu muestras del bus S distintas de 0 (en contrafase en L/R, un tic después); %llu muestras de L/R saturadas "
                            "en la DSP (%llu a 32 bits); remuestreo %s: %llu muestras de más de 16 bits; %llu subtramas de voz "
                            "(%.2f voces de media; %.3f µs por voz y ms, informativo)",
                    (unsigned long long)efx.arranques, (unsigned long long)efx.cortes, (unsigned long long)efx.errores_lista,
                    efx.errores_bits, (unsigned long long)efx.sin_lista, (unsigned long long)efx.s_no_cero,
                    (unsigned long long)efx.recortes_dsp, (unsigned long long)efx.recortes_32, efx.lineal ? "lineal" : "fir",
                    (unsigned long long)efx.sobre16, (unsigned long long)efx.voces_ms,
                    efx.sintetizadas ? (double)efx.voces_ms / (5.0 * (double)efx.sintetizadas) : 0.0,
                    efx.voces_ms ? efx.ns_total / 1000.0 / (double)efx.voces_ms : 0.0);
            fputc('\n', stderr);
            { /* RKO (20/11/26 07:07) — T8.17 (B): los auxiliares de A */
                const MxaCuentas* x = au_fx_aux_cuentas(&efx);
                if (x != NULL)
                    fprintf(stderr, "scon4: audio: auxiliares%s: %llu tics, %llu envíos, %llu vueltas, %llu callbacks, %llu reinicios; muestras enviadas "
                                    "≠ 0 %llu (pico %lld), devueltas ≠ 0 %llu (pico %lld); %llu saturadas\n",
                            op_sin_aux ? " (APAGADOS: SCON4_AUDIO_AUX=0)" : "",
                            (unsigned long long)x->tics, (unsigned long long)x->envios, (unsigned long long)x->vueltas,
                            (unsigned long long)x->callbacks, (unsigned long long)x->reinicios, (unsigned long long)x->muestras_envio_no0,
                            (long long)x->pico_envio, (unsigned long long)x->muestras_vuelta_no0, (long long)x->pico_vuelta,
                            (unsigned long long)x->saturados);
            }
            /* RKO (23/11/26 21:35) — T8.24 (D): lo que la AI DMA leyó de la RAM (el vídeo) */
            fprintf(stderr, "scon4: audio: AI DMA desde la RAM (no MusyX): %llu eventos copiados, %llu descartados; %llu colocados (%llu tramos "
                            "seguidos, %llu antes de la música, %llu tarde), %llu muestras ≠ 0, pico %d; %llu cortes de los efectos (%llu muestras tiradas)\n",
                    (unsigned long long)ai_bloques, (unsigned long long)ai_fuera, (unsigned long long)efx.ai.colocados,
                    (unsigned long long)efx.ai.tramos, (unsigned long long)efx.ai.antes_t0, (unsigned long long)efx.ai.tarde,
                    (unsigned long long)efx.ai.no_cero, efx.ai.pico, (unsigned long long)efx.ai.cortes, (unsigned long long)efx.ai.tiradas);
        }
    }
    gos_dsp_flujo_cerrar(), con_flujo = 0;
    ai_cola_cerrar(); /* T8.24 (D) */
    if (efx.traza) fclose(efx.traza), efx.traza = NULL;
    if (efx.wav_dsp) { /* T8.18 (C): la cabecera con el tamaño de verdad */
        if (fseek(efx.wav_dsp, 0, SEEK_SET) == 0) wav_cabecera_hz(efx.wav_dsp, efx.wav_dsp_muestras, AU_DSP_HZ);
        fclose(efx.wav_dsp), efx.wav_dsp = NULL;
    }
    if (efx_ok) au_fx_cerrar(&efx), efx_ok = 0;
    au_iso_cerrar(&iso);
    free(pend);
    pend = NULL, npend = cap_pend = 0;
    usa_sdl = 0;
}

void au_cerrar(void) {
    if (!abierto) return;
    abierto = 0;
    atomic_store(&abierta_ya, 0); /* RKO (20/11/26 07:05) — T8.17 (B) */
    gos_audio_frame = NULL;
    gos_ai_dma_gancho = NULL; /* RKO (23/11/26 21:35) — T8.24 (D) */
#if defined(__vita__)
    /* RKO (06/12/26 19:26) — T9.14 (A): EL CUELGUE DEL PASE TA mezn=1 (volcado de orq, vita_e3f): al tope de frames el juego llama a exit() desde la corrutina
     * (vi_retrace) y este atexit hacía la PRIMERA gos_host_call de la ejecución: gos_host.c reserva entonces la pila del host (8 MiB) y, con la
     * memoria ya tomada (el mezclador, sus hilos y la ARAM del host), no puede → abort() (pila: abort ← gos_host_call ← __call_exitprocs ← exit ←
     * vi_retrace). En la Vita las llamadas al sistema desde la corrutina ya van bien (trampolín) y al salir no hay lockstep que cuidar: si no
     * estamos en el host, se cierra aquí mismo, sin pedir la pila del host */
    if (!gos_en_host()) {
        cerrar_host(NULL);
        return;
    }
#endif
    gos_host_call(cerrar_host, NULL);
}
