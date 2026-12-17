/* RKO (06/12/26 17:36) — T9.14 (A): EL DISPOSITIVO DE SALIDA PROPIO (sin SDL): lo que usa la Vita (sceAudioOut, puerto MAIN a 48 000 Hz estéreo) y,
 * en el PC, un dispositivo «nulo» que solo lleva el reloj (duerme lo que tardaría en sonar cada bloque; nada suena) para probar el camino entero.
 *
 * Piezas:
 *   - el REMUESTREO 48 043 → 48 000 (AuRemuestreo): interpolación cúbica de 4 puntos (Catmull-Rom) en coma fija, con el paso en Q32 (entrada por
 *     muestra de salida = 48 043 / 48 000 · razón); entero y determinista (igual en x86 y ARM);
 *   - el CONTROL DE DERIVA (AuDeriva): un PI sobre el nivel del anillo de PCM (media móvil de ≈ 1 s) hacia el objetivo (+ media foto), que da la
 *     razón en [0,995, 1,005] (> 1 = consume más deprisa); el mismo criterio que la sincronía de SDL de salida.c, con dt explícito (lo llama el
 *     hilo del dispositivo una vez por bloque, no el de audio por foto);
 *   - el HILO DEL DISPOSITIVO (salida.c, au_disp_*): por bloque, el control de deriva, las muestras del anillo de PCM con las rampas y el salto
 *     del callback de SDL (anillo_dar: falta = se queda sin muestras, recorte = salta lo que sobra), el remuestreo y la salida bloqueante.
 * Las dos primeras son funciones puras (las prueba test_salida_disp con un reloj simulado). El PC no las usa en lo que suena por defecto (SDL). */
#ifndef PORT_AUDIO_SALIDA_DISP_H
#define PORT_AUDIO_SALIDA_DISP_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define AU_DISP_HZ 48000u   /* el dispositivo (sceAudioOut MAIN) */
#define AU_DISP_GRANO 256u  /* muestras de salida por bloque (≈ 5,33 ms; múltiplo de 64 como pide sceAudioOutOpenPort) */

/* --------------------------------------------------------------------------------------------------------- remuestreo ---- */
typedef struct AuRemuestreo {
    uint64_t fase;        /* posición entre h[1] y h[2], Q32 (0 ≤ fase < 2^32) */
    int32_t h[4][2];      /* las 4 últimas muestras de entrada (L, R): se interpola entre h[1] y h[2] */
} AuRemuestreo;
void au_rem_iniciar(AuRemuestreo* r);
/* el paso (entrada por salida, Q32) para una razón dada: 48 043 / 48 000 · razón */
uint64_t au_rem_paso(double razon);
/* cuántas muestras de entrada consumirá au_rem_hacer con n salidas y ese paso */
uint32_t au_rem_necesita(const AuRemuestreo* r, uint32_t n, uint64_t paso);
/* n muestras de salida (estéreo intercalado) de las de entrada ent (exactamente au_rem_necesita(r, n, paso)) */
void au_rem_hacer(AuRemuestreo* r, const int16_t* ent, int16_t* sal, uint32_t n, uint64_t paso);

/* -------------------------------------------------------------------------------------------------- control de deriva ---- */
typedef struct AuDeriva {
    double media;         /* nivel medio del anillo (muestras de entrada); < 0 = sin empezar */
    double integral;      /* s·s */
    double razon, razon_min, razon_max;
} AuDeriva;
void au_deriva_iniciar(AuDeriva* d);
/* un paso del PI: nivel = muestras en el anillo ahora, objetivo = el del anillo (sin la media foto), dt = segundos desde el anterior. Devuelve la razón */
double au_deriva_paso(AuDeriva* d, double nivel, double objetivo, double dt);

/* ------------------------------------------------------------------------------------------- estirado del tiempo ---- */
/* RKO (11/12/26 10:53) — T9.19 (C): EL ESTIRADO DEL TIEMPO (WSOLA: superposición de trozos con búsqueda del mejor encaje; el tono no cambia).
 * Cuando el juego va por debajo de 60 frames/s produce menos sonido que el tiempo real: en vez de quedarse sin muestras (faltas = entrecortado),
 * la salida consume más despacio (tempo < 1): cada paso saca S − O muestras y avanza tempo · (S − O) en la entrada; el solape O se funde con el
 * trozo de la entrada (en [0, W)) que mejor encaja con la cola del anterior (correlación normalizada en mono, gruesa y luego fina). Código
 * propio (la idea es la de SoundTouch/TDStretch; nada copiado). Funciones puras sobre la estructura de quien llama; enteros + float. */
#define AU_EST_CAP 16384u     /* entrada guardada como mucho (≈ 340 ms) */
#define AU_EST_SEC_MAX 8192u  /* S como mucho */
#define AU_EST_SOL_MAX 2048u  /* O como mucho */
typedef struct AuEstirar {
    uint32_t s, o, w;              /* secuencia, solape y búsqueda, en muestras (o < s / 2) */
    uint32_t n_ent;                /* entrada guardada */
    uint32_t n_sal, i_sal;         /* salida del paso en curso y lo ya sacado */
    uint32_t i_mid;                /* drenando: lo ya sacado del solape */
    int32_t fin_mid;               /* dónde acaba el solape guardado dentro de ent (para drenar sin repetir) */
    int con_mid, drenando;
    double frac;                   /* parte fraccionaria del avance */
    uint64_t pasos;                /* pasos hechos */
    int16_t ent[2 * AU_EST_CAP];
    int16_t mid[2 * AU_EST_SOL_MAX];
    int16_t sal[2 * AU_EST_SEC_MAX];
    /* RKO (11/12/26 11:29) — T9.19 (C): la búsqueda gruesa, en mono float diezmado de 4 en 4 (en la PSTV, la de antes costaba casi un bloque por
     * paso: «tardes» ≈ 14/s, el ritmo de los pasos) */
    float bm[AU_EST_SOL_MAX / 4 + 4];
    float be[AU_EST_CAP / 8 + 4];
} AuEstirar;
void au_est_iniciar(AuEstirar* e, uint32_t s, uint32_t o, uint32_t w);
uint32_t au_est_libre(const AuEstirar* e);                         /* cuánta entrada cabe */
void au_est_meter(AuEstirar* e, const int16_t* pcm, uint32_t n);    /* como mucho au_est_libre */
uint32_t au_est_guardado(const AuEstirar* e);                       /* entrada guardada + lo que queda del paso (para el control) */
/* hasta n muestras de salida a ese tempo (0,05..1,2); devuelve cuántas (menos si falta entrada: un paso necesita S + W guardadas) */
uint32_t au_est_sacar(AuEstirar* e, int16_t* sal, uint32_t n, double tempo);
/* para volver al camino normal sin repetir ni saltar nada: lo que queda del paso, el solape y la entrada desde donde acabó el solape, tal cual.
 * Devuelve cuántas; 0 con todo vacío */
uint32_t au_est_drenar(AuEstirar* e, int16_t* sal, uint32_t n);

/* ------------------------------------------------------------------------------------- el hilo del dispositivo (salida.c) ---- */
/* cómo se crean los hilos (la Vita: plat_hilo_crear, registrado en el trampolín por hilo, con su núcleo); NULL = pthread (PC) */
typedef struct AuDispHilos {
    int (*crear)(const char* nombre, int (*fn)(void*), void* arg, unsigned pila, unsigned nucleos, int prioridad);
    int (*esperar)(int h, int* estado, unsigned us);
} AuDispHilos;
typedef struct AuDispCfg {
    unsigned nucleos;     /* máscara de núcleos del hilo del dispositivo (bit k = núcleo k; 0 = cualquiera) */
    unsigned colchon;     /* objetivo del anillo en muestras de 48 043 Hz (0 = el de SDL, 2400 ≈ 50 ms) */
    int32_t deriva_ppm;   /* solo el dispositivo nulo (PC): su reloj va así de rápido (+) o lento (−) frente al de pared */
    unsigned fp;          /* el entorno de coma flotante del hilo (FPSCR en ARM; MXCSR en x86); 0 = el que tenga el hilo */
    int con_fp;           /* 1 = poner fp */
    /* RKO (11/12/26 10:53) — T9.19 (C): el estirado del tiempo (0 = apagado, como hasta T9.18b: el PC y el banco); est_* en ms (0 = 80 / 10 / 20) */
    int estirar;
    unsigned est_sec_ms, est_sol_ms, est_busca_ms; /* RKO (11/12/26 13:02) — T9.19 (C2): 0 = 40 / 8 / 10 desde ahora (margen 0 = 2) */
    /* RKO (11/12/26 12:27) — T9.19 (C2): el tempo más bajo del estirado, en % (0 = el de serie, 8 %). Por debajo de él la entrada se acaba y hay
     * faltas (trozos con silencio, como sin estirar, pero más largos): para que el usuario elija entre «muy lento y seguido» y «menos lento con cortes» */
    unsigned est_tempo_min_pct;
    /* RKO (11/12/26 12:30) — T9.19 (C2): el margen del control, en fotos de 1/60 s (0 = el de serie, 3): la entrada guardada objetivo es S + W + margen.
     * Ese objetivo es el RETRASO del sonido en tiempo del juego (R, 12:29): en tiempo real, objetivo ÷ tempo (a 11 frames/s, 150 ms → ≈ 0,8 s) */
    unsigned est_margen_fotos;
} AuDispCfg;
typedef struct AuDispCuentas {
    int abierto;          /* 1 = el puerto se abrió (Vita) o el nulo corre */
    int puerto;           /* sceAudioOutOpenPort (o −1) */
    int error;            /* el último error de sceAudioOut* (0 = ninguno) */
    uint64_t bloques;     /* bloques sacados */
    uint64_t entrada;     /* muestras del anillo que se llevó (48 043 Hz) */
    uint32_t faltas, recortes, perdidas; /* subflujos (se quedó sin muestras), saltos (recorte de lo que sobraba), lo que no cupo en el anillo */
    double lat_media_ms, lat_max_ms;     /* latencia = anillo + el bloque en el dispositivo, al empezar cada bloque */
    double razon, razon_min, razon_max;  /* la del control de deriva al acabar, y su rango */
    double bloque_us_media, bloque_us_max; /* lo que tarda el hilo en preparar un bloque (deriva + anillo + remuestreo), sin la espera */
    double espera_us_media;               /* lo que bloquea la salida por bloque (≈ el bloque entero si sobra CPU) */
    int nucleo;                            /* núcleo en el que corre (Vita: sceKernelGetProcessorId; −1 si no se sabe) */
    unsigned fp_hilo;                      /* el entorno FP que tenía el hilo al empezar (antes de poner cfg.fp) */
    /* RKO (06/12/26 18:29) — T9.14 (A): lo que el volcado no ve (huecos del propio dispositivo): tardes = bloques en los que la salida no esperó (< 1 ms:
     * el anterior ya se había acabado → el hardware pudo quedarse sin nada); huecos = de una vuelta de la salida a la siguiente más de 1,25 bloques */
    uint32_t tardes, huecos;
    double hueco_max_ms;
    /* RKO (11/12/26 10:53) — T9.19 (C): el estirado (bloques en él, entradas/salidas, tempo medio y mínimo de esos bloques, pasos de WSOLA, µs del hilo en
     * esos bloques) y el mezclador (µs de pared del hilo de audio trabajando: en su núcleo, con más prioridad que gxcola, ≈ CPU) */
    uint64_t est_bloques, est_pasos;
    uint32_t est_entradas, est_salidas, est_faltas;
    double est_tempo_suma, est_tempo_min, est_us;
    uint64_t mezcla_us, mezcla_fotos;
    /* RKO (11/12/26 12:30) — T9.19 (C2): el retraso del sonido en TIEMPO REAL en los bloques del estirado (lo guardado ÷ (tempo · 48 043) + el bloque):
     * suma y máximo en ms (la media = suma ÷ est_bloques) */
    double est_retraso_suma_ms, est_retraso_max_ms;
} AuDispCuentas;
/* Fija cómo crear los hilos y la configuración que usará au_abrir en la Vita (el hilo de audio y el del dispositivo) */
void au_disp_hilos(const AuDispHilos* h);
void au_disp_config(const AuDispCfg* c, unsigned nucleos_audio);
/* El dispositivo por su cuenta (pase «escucha» del banco): abre el puerto y arranca su hilo; el anillo de PCM y su estado, a cero. 0 = bien */
int au_disp_abrir(const AuDispCfg* c);
void au_disp_meter(const int16_t* pcm, uint32_t n);  /* como el hilo de audio: PCM de 48 043 Hz al anillo */
uint32_t au_disp_nivel(void);                         /* muestras en el anillo */
void au_disp_cerrar(void);                            /* para el hilo y suelta el puerto (idempotente) */
void au_disp_cuentas(AuDispCuentas* c);               /* las de la última apertura (valen también tras cerrar) */
/* RKO (06/12/26 18:11) — T9.14 (A): VOLCADO de lo que va al dispositivo (pase «escucha» con volcar=N): antes de au_disp_abrir, un búfer de max muestras
 * estéreo s16 (48 000 Hz, tras el remuestreo); el hilo copia ahí cada bloque hasta llenarlo. buf = NULL lo apaga. au_disp_volcadas = las copiadas */
void au_disp_volcado(int16_t* buf, uint32_t max, uint32_t desde); /* desde = muestras de salida que se salta antes de empezar a copiar */
uint32_t au_disp_volcadas(void);
/* Prueba sin hilo (test_salida_disp): un bloque de n muestras de salida como lo haría el hilo, con el reloj que diga quien llama (dt) */
void au_disp_prueba_reiniciar(unsigned colchon);
void au_disp_prueba_bloque(int16_t* sal, uint32_t n);

#ifdef __cplusplus
}
#endif

#endif
