/* RKO (04/12/26 13:48) — T9.13b-1 (B): gxcola, el lado de GX del frame N (gxpaq + gxtex: lo que LEE la RAM de consola) en SU hilo y núcleo, con UN
 * frame de cola, mientras el juego hace el N+1 (decisión del usuario, 04/12/26: docs/f9/coste-gx-aparato.md §6). C99 + las atómicas de gcc
 * (__atomic_*, valen con -std=c99); hilos: pthread + sem_t en Linux; plat_hilo_crear (trampolín por hilo, docs/f9/trampolin.md) + SceKernelSema
 * en la Vita (como port/src/musyx/aux_hilo.c: scon4-banco de la Vita no enlaza la pthread de newlib). Nada de %zu.
 *
 * Un productor (el hilo del juego, o el que haga de él: el pase G) y un trabajador (el hilo «scon4-gxcola»):
 *     GxCola c; gxcola_iniciar(&c, &cfg);              (cfg.trabajo = lo que se hace con cada frame: gxpaq_frame + gxtex…)
 *     por frame N: gxcola_meter(&c, &f);              (en C(N): la FIFO del frame N, que el productor NO toca hasta juntar)
 *                  … el juego sigue con el frame N+1 …
 *                  gxcola_juntar(&c);                 (la BARRERA: vuelve cuando el trabajo del frame N ha acabado; su rc)
 *     gxcola_cerrar(&c);
 * Cola de UNO: meter con un frame sin juntar junta antes (nunca hay dos frames en el trabajador). Con cfg.serie = 1 no hay hilo: meter hace el
 * trabajo en el acto, en el hilo que llama (el modo «serie»: la referencia del oráculo, con el mismo camino de código).
 *
 * M1 (el contrato con el juego; estudio de T9.13b-1, build/t913b/AVISOS.md): entre meter(N) y juntar el trabajador lee la FIFO del frame N y la RAM de
 * consola que lee el frame (las DL, los rangos de array, los LOAD_INDX de XF, las texturas y el origen de las TLUT) y escribe SOLO lo suyo (GxPaq,
 * GxEstado, la caché de texturas: nadie más los toca entre meter y juntar). La salida es la de serie si NADIE escribe esos bytes en ese tramo: el
 * juego debe juntar ANTES de su primera escritura en ellos. RKO (04/12/26 14:00): DÓNDE, decisión del usuario (04/12/26, «c1»): al SALIR del
 * dibujo N+1 (fn_80011884), antes de la lógica L1(N+1); el estudio (54 549 frames) no vio ninguna escritura en [C(N), salida de D(N+1)] y sí 23
 * (texturas/TLUT en cambios de escena) en L1(N+1). Es empírico: en el PC/lockstep, un modo «comprobar» (foto de lo leído en meter y comparación
 * en la barrera) debe avisar/fallar si cambia.
 * RKO (04/12/26 16:20) — orq, CONTRATOS PENDIENTES para 13b-2 (revisor R de T9.13b-1; decisión del usuario: se implementan con el render real):
 * (1) BARRERA DE RESERVA: hay frames sin dibujo entre dos copias al XFB (en el arranque: 6 por escenario en el estudio de M1); en ellos «la
 *     salida del dibujo N+1» no llega antes de la lógica del frame siguiente → el juego tiene que juntar también antes de esa lógica.
 * (2) LIBERADO POR EL RENDER: gxcola no tiene lado consumidor; el render del frame N lee las arenas de gxpaq y la caché de texturas que el
 *     trabajador reescribe con el N+1 → hace falta que el render libere el N antes de meter el N+1 (o arenas dobles, que rompen el «ya está»).
 * (3) La FIFO con doble búfer; la expansión de O1 diferido NO en otro hilo (gx_fifo y gos_fp_ni son globales); los vídeos HVQM4 en serie.
 *
 * ORDEN DE MEMORIA (el A9 no es x86): dos contadores que solo crecen (metidos, hechos) con __ATOMIC_SEQ_CST; lo que escribe el productor antes de
 * meter (la FIFO, la RAM) lo ve el trabajador al leer «metidos», y lo que escribe el trabajador antes de «hechos» (la salida) lo ve el productor
 * al juntar. Esperas: primero activas (giro), luego dormidas en un semáforo con la marca «durmiendo/esperando» puesta ANTES de volver a mirar el
 * contador (Dekker con seq_cst, como aux_hilo.c: no se pierde ningún despertar).
 * COMA FLOTANTE: el trabajador corre con el entorno (MXCSR / FPSCR) que tenía el productor al iniciar (la Vita nace con DN = 1; la salida de
 * gxpaq con uv del 16:9 multiplica floats). */
#ifndef SCON4_GFX_GXCOLA_H
#define SCON4_GFX_GXCOLA_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct GxColaFrame {
    uint32_t n;          /* número de frame (para el trabajo) */
    const uint8_t* fifo; /* la FIFO del frame: viva y quieta hasta juntar */
    uint32_t len;
    void* extra;         /* del productor para el trabajo */
} GxColaFrame;

/* lo que hace el trabajador con cada frame; su valor vuelve en gxcola_juntar */
typedef int (*GxColaTrabajo)(void* ud, const GxColaFrame* f);

typedef struct GxColaCfg {
    GxColaTrabajo trabajo;
    void* ud;
    int nucleo;       /* -1 = cualquiera; Vita: 0-2 (3 = el 4.º con CapUnlocker); Linux: la K-ésima CPU permitida al proceso */
    uint32_t pila;    /* bytes de pila del trabajador (0 = 1 MiB) */
    uint32_t giro;    /* vueltas de espera activa antes de dormir (0 = 4096) */
    int serie;        /* 1 = sin hilo: el trabajo, en meter */
    /* reloj en µs para las cuentas (NULL = sin cuentas de tiempo) */
    uint64_t (*reloj)(void);
} GxColaCfg;

/* las cuentas (las escribe cada lado lo suyo; léanse tras juntar) */
typedef struct GxColaStats {
    uint32_t frames;          /* metidos */
    uint32_t us_trabajo;      /* último frame: µs del trabajo en el trabajador (con reloj) */
    uint32_t us_retraso;      /* último frame: µs de meter a que el trabajador empezó */
    uint32_t us_espera;       /* último juntar: µs que esperó el productor (0 si ya estaba) */
    uint32_t us_meter;        /* último meter (con la junta implícita si había uno pendiente) */
    uint64_t esperas, dormidas, juntas_implicitas, despertares;
    uint64_t reservas;        /* RKO (06/12/26 10:52) — T9.13c (A): juntas hechas por gxcola_reserva (frames sin dibujo: contrato (1)) */
} GxColaStats;

typedef struct GxCola {
    GxColaCfg cfg;
    GxColaStats st;
    /* interno */
    GxColaFrame f;            /* el frame en el trabajador */
    uint32_t metidos, hechos; /* atómicas */
    int durmiendo, esperando, parar, rc; /* atómicas (rc: la escribe el trabajador antes de «hechos») */
    uint64_t t_meter, t_ini;  /* reloj: lo escribe el productor antes de meter / el trabajador */
    uint32_t metidos_p;       /* solo el productor */
    int vivo, sems;
    unsigned long long fp;    /* el entorno de coma flotante del productor */
    void* priv;               /* semáforos e hilo (memoria propia) */
} GxCola;

/* 0 = OK (hilo en marcha, o serie); < 0 = no se pudo (sin hilo: no usar meter) */
int gxcola_iniciar(GxCola* c, const GxColaCfg* cfg);
/* entrega el frame f (junta antes si hay uno sin juntar); 0 */
int gxcola_meter(GxCola* c, const GxColaFrame* f);
/* la barrera: espera al último metido; devuelve el rc de su trabajo (0 si no hay nada pendiente) */
int gxcola_juntar(GxCola* c);
/* 1 si hay un frame metido sin juntar */
int gxcola_pendiente(const GxCola* c);
/* RKO (06/12/26 10:52) — T9.13c (A): CONTRATO (1), LA BARRERA DE RESERVA (arriba, «CONTRATOS PENDIENTES»). El juego la llama al EMPEZAR CADA FRAME LÓGICO
 * (el gancho del mando: una vez por frame lógico, haya habido dibujo o no), ANTES de escribir nada de la RAM de consola. En un frame con dibujo la c1
 * (gxcola_juntar al salir de fn_80011884) ya juntó y esto vuelve en el acto con 0; en un frame SIN dibujo (entre dos copias al XFB: 6 por escenario en
 * el arranque) hay un frame metido sin juntar y esto junta como gxcola_juntar (su rc) y lo cuenta en st.reservas. Solo el productor, como juntar.
 * Así el juego siempre junta antes de su primera escritura (M1) sin saber si dibujó. El banco (port/src/vita/banco_gl.c, hilos=3) la usa al empezar cada
 * frame y con «sindib=1» mete frames lógicos sin dibujo; el oráculo del PC de B la ejercita igual. */
int gxcola_reserva(GxCola* c);
/* junta, para el hilo y libera */
void gxcola_cerrar(GxCola* c);

#ifdef __cplusplus
}
#endif
#endif
