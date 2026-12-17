/* RKO (24/11/26 09:20) — T8.25 (orq): el contrato de los pases nuevos de scon4-banco (ADR 007, T8.25: medir el sonido y los vídeos en la Vita real).
 * banco.c (A) lee escenarios.txt y, para los pases que no son de simulación, llama a la función de su pieza con un BancoCtx:
 *   «nombre iso frames M [arg]» → banco_mezclador (B, banco_mezclador.c): el mezclador del host (port/src/audio) sobre fotos de la DSP grabadas en el PC
 *   «nombre iso frames V [arg]» → banco_video (C, banco_video.c): el decodificador HVQM4 (port/src/hvqm4) sobre los .h4m de la ISO
 * (los pases T/L de T7.12b y los nuevos de simulación con sonido o vídeos, de A, siguen en banco.c). Mismo código en Linux (scon4-banco DIR -e N)
 * y en la Vita. Los resultados, en ctx->base + sufijo (.tiempos.tsv, .resumen.txt…): base = <dir>/res/<nombre>.<pase>.<variante>. */
#ifndef SCON4_VITA_BANCO_EXT_H
#define SCON4_VITA_BANCO_EXT_H
#include <stdint.h>

typedef struct BancoCtx {
    const char* dir;    /* plat_dir(): ux0:data/scon4 en la Vita; en Linux, el primer argumento */
    const char* iso;    /* ruta completa de la ISO (<dir>/<iso>.iso) */
    const char* nombre; /* 1.ª columna de escenarios.txt */
    const char* base;   /* <dir>/res/<nombre>.<pase>.<variante> (sin sufijo); la carpeta res/ ya existe */
    uint32_t frames;    /* 3.ª columna (lo que la pieza entienda por «frames»: fotos, fotogramas…) */
    const char* arg;    /* 5.ª columna y siguientes, tal cual (o ""): las opciones de la pieza */
    /* en pantalla (debugScreen en la Vita, stdout en Linux), printf; sin \n final se queda en la línea */
    void (*pant)(const char* fmt, ...) __attribute__((format(printf, 1, 2)));
    void (*despierta)(void); /* llamar de vez en cuando (≥ 1 por segundo) en bucles largos: mantiene encendida la Vita */
} BancoCtx;

/* 0 = bien (medido y, si había referencia, igual); 1 = medido pero distinto de la referencia; otro = no se pudo (dice por qué con pant) */
int banco_mezclador(const BancoCtx* ctx); /* B */
int banco_video(const BancoCtx* ctx);     /* C */
/* RKO (26/11/26 08:03) — T9.2 (A): «nombre iso frames G [opciones]» → banco_gx (banco_gx.c): gxdec en el A9 sobre <dir>/dff/<nombre>.dff (la cabecera
 * de banco_gx.c dice qué mide y sus opciones); resultados <base>.gx.tsv y <base>.gx.txt */
int banco_gx(const BancoCtx* ctx);
/* RKO (03/12/26 07:30) — T9.12 (B): «hilos iso 0 H [seg=N] [nucleo3=0|1] [monton=N] [bucle=N]» → banco_hilos (banco_hilos.c): la autoprueba de hilos del
 * trampolín de las llamadas al sistema por hilo (varios hilos a la vez llamando desde pilas que no son la suya); todo en el .log, OK/FALLO por apartado */
int banco_hilos(const BancoCtx* ctx);
/* RKO (04/12/26 18:16) — T9.13b-2a (A): el banco con vitaGL (opción de CMake SCON4_BANCO_VITAGL; sin ella, stubs débiles en banco.c que dicen que falta):
 *   «<id> <iso> 0 R [opciones]» → banco_gl (banco_gl.c, A): gxgl sobre vitaGL, frame a frame de <dir>/dff/<id>.dff, con la lectura de la imagen (la
 *   cabecera de banco_gl.c dice las opciones y los ficheros); «nombre iso 0 S [opciones]» → banco_somb (banco_somb.c, B): los sombreadores en el aparato.
 *   banco_gl_iniciar: vitaGL una vez por proceso, igual en los dos pases (vglInitExtended 960×544 sin MSAA y umbral de RAM de 12 MiB, sin la
 *   presentación de arranque; el compilador de la consola con SHARK_OPT_DEFAULT y fastmath/fastprecision/fastint APAGADOS); 0 = bien (también si ya
 *   estaba); escribe en pant los pools de vitaGL. Los contadores del compilador (envoltorio de shark_compile_shader_extended, en banco_gl.c): cuántas
 *   compilaciones de verdad en este proceso y cuántos µs dentro. */
int banco_gl(const BancoCtx* ctx);
int banco_somb(const BancoCtx* ctx);
int banco_gl_iniciar(void (*pant)(const char* fmt, ...));
extern unsigned banco_gl_compilaciones;
extern uint64_t banco_gl_compila_us;
/* RKO (03/12/26 18:58) — T9.12b-3 (A): D2, la instrumentación de stores (banco_d2.c; solo en el banco compilado con SCON4_D2=ON: sin ella, los stubs
 * débiles de banco.c no hacen nada). En los pases de juego: d2_preparar con las opciones del pase P/PS («d2=0|1», por defecto 1 = la marca
 * encendida; 0 = la llamada se hace y vuelve sin marcar) antes de arrancar; d2_frame en el gancho de frame (fuera de la medida: barre el mapa,
 * cuenta los bloques marcados y lo cronometra); d2_resumen en fin() (su sección del resumen). */
#include <stdio.h>
void d2_preparar(const char* arg, const char* base, void (*pant)(const char* fmt, ...));
void d2_frame(uint32_t frame, int32_t escena);
void d2_resumen(FILE* f, void (*pant)(const char* fmt, ...));
/* RKO (03/12/26 19:01) — T9.12b-3 (B): «nombre iso frames D7 [opciones]» → un pase con zonas (sin sonido) con la 2.ª instancia del juego dibujando en otro
 * núcleo (banco_d7.c, solo con la opción de CMake SCON4_BANCO_D7; su cabecera dice las opciones). _preparar tras las zonas (0 = bien), _resumen en fin() */
int banco_d7_preparar(const char* arg, const char* base, unsigned frames, void (*pant)(const char* fmt, ...));
void banco_d7_resumen(FILE* f);
/* RKO (08/12/26 11:34) — T9.15 (A): el pase TJ, la tarjeta (banco_tarj.c; su cabecera dice las opciones). modo=guardar|cargar corre el juego: tj_preparar
 * antes de gos_init (tras on_exit(fin)) y tj_resumen en fin(); modo=bucle|comprobar es una pieza (banco_tarj). tj_etiqueta da el sufijo de los
 * resultados (todas las opciones, como en P y TA), tj_heap el montón del SCON4_PAD_LOG. */
#include <stddef.h>
int banco_tarj(const BancoCtx* ctx);
int tj_es_pieza(const char* arg);
unsigned tj_heap(const char* arg);
unsigned tj_sonido(const char* arg); /* RKO (08/12/26 12:56) — T9.15 (B): la opción sonido=1 del TJ (guardar/cargar con SCON4_SONIDO=1) */
void tj_etiqueta(const char* nombre, const char* arg, char* etq, size_t n);
int tj_preparar(const char* nombre, const char* arg, const char* base, void (*pant)(const char* fmt, ...));
void tj_resumen(FILE* f, void (*pant)(const char* fmt, ...));
/* RKO (08/12/26 15:58) — T9.16a (A): «<id> <iso> <iteraciones> MN [opciones]» → banco_menu (banco_menu.c): el menú propio de la Vita (menu_vita.h, ImGui sobre
 * vitaGL) encima de la imagen presentada de <dir>/dff/<id>.dff en bucle, con guion de pulsaciones opcional (su cabecera dice las opciones). Solo con la
 * opción de CMake SCON4_BANCO_MENU (sin ella, el stub débil de banco.c dice que falta). banco_gl_msaa: el MSAA que banco_gl_iniciar pasa a
 * vglInitExtended (0 = sin MSAA, como siempre; 1 = 2×, 2 = 4×; el pase MN lo pone desde las opciones antes de iniciar vitaGL) */
int banco_menu(const BancoCtx* ctx);
extern int banco_gl_msaa;
/* RKO (08/12/26 16:05) — T9.16a (A): un pase que pide salir del banco (el MN con «Salir del port»): banco.c escribe su .resumen.txt y sale con plat_salir (salida
 * limpia: el trampolín apagado, libperf descargada…) sin esperar a START ni encadenar */
extern int banco_salir_pedido;
#endif
