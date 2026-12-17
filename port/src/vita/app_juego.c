/* RKO (10/12/26 16:20) — T9.18a (A): el juego en la app de la Vita (app_juego.h: qué hace y con qué hilos). Reutiliza lo del banco sin cambiarlo: el arranque
 * de banco.c (pilas en el hilo, pila del host, FPSCR con DN = 0, SCON4_UNIMPL tolerante, boot_from_iso + gos_dvd_mount, PPC_SET_NI + gos_init), el
 * «Tubo» de banco_gl.c hilos=3 (trabajador de gxcola: espera el «liberado por el render» y hace gxgl_frame_cpu; render: gxgl_frame_gl, libera,
 * presenta) y el lector vivo de banco_visor.c (vm_vivo_registrar). Lo nuevo: la FIFO del JUEGO VIVO (no una .dff) por el diagnóstico de gxfifo. */
/* RKO (11/12/26 06:42) — T9.18b (A): EL VISOR SOBRE EL JUEGO VIVO (visor_vita.h, el de T9.16b: cajas + la ventaja grande). Con la capa de cajas encendida
 * (eo_opciones()->capas, pestaña Visor): en cada copia al XFB, ANTES de meterla en gxcola, vs_cierre con la cámara del estado de GX de GXGL (las
 * perspectivas que dejó el trabajador en J.es con el último gxgl_frame_cpu: la proyección del juego no cambia de un frame a otro; la vista sale de
 * la RAM, la del CObj); en cada frame lógico (gos_visor_despues) vvv_logico; y el render lo pinta con ImGui EN EL FBO DE LA PRESENTACIÓN de gxgl
 * (pant_fbo, ivgl_fbo) antes de ivgl_blit, junto con el menú (appb_encima). Apagada: ni vs_cierre, ni vvv_logico, ni copia de perspectivas, ni frame
 * de ImGui (coste cero; las cuentas del registro lo dicen). Para que las cajas no vayan un frame por delante de la imagen, la copia k espera (como
 * mucho VIS_ESPERA_US) a que el render haya pintado la imagen k − 1.
 * Y los menores de R (T9.18a): A1 la salida normal no reescribe app.txt ni sale con 1 desde el hilo principal; A2/A5 las líneas de 10 s van a
 * registros/app_10s.txt (se añaden; a los 4 MiB vuelve a empezar), app.txt solo se vuelca si cambió; A3 el render fija su FPSCR; A4 el realloc
 * fallido se cuenta; A6 si el render no para en 3 s, no se cierra gxcola con él vivo. */
#if defined(__vita__)
#include <malloc.h>
#include <stdarg.h>
#include <stddef.h> /* T9.19 (A): offsetof */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <psp2/ctrl.h>
#include <psp2/io/stat.h>
#include <psp2/kernel/processmgr.h>
#include <psp2/kernel/sysmem.h>
#include <psp2/kernel/threadmgr.h>
#include <psp2/power.h>
#include <vitaGL.h>

#include "boot.h"
#include "coro.h"
#include "dolvars.h"
#include "guest/gxfifo.h"
#include "guest/ppcfp.h"
#include "guestfn.h"
#include "guestmem.h"
#include "os/gos.h"
#include "os/gos_host.h"
#include "os/gxfifo_entorno.h"
#include "os/sonido.h" /* T9.19 (A): gos_musyx_tic_gancho (solo mide) */
#include "reinicio.h"

#include "app_b.h"
#include "app_juego.h"
#include "gxcola.h"
#include "gxestado.h"
#include "gxgl.h"
#include "gxmtx.h"         /* T9.19 (A): gxmtx_fijar_modo (diagnóstico app_o1_diferido.txt) */
#include "gxmtx_exp.h"     /* T9.19 (A): O1 en el 4.º núcleo (el expansor) */
#include "imgui_impl_vgl.h" /* ivgl_blit: la imagen presentada (pant_tex) a la pantalla */
#include "plataforma.h"
#include "vita_mandos.h"
#include "vita_opciones.h" /* VoImagen (appb_imagen_tam) */
#include "entreno.h"       /* T9.18b (A): eo_opciones()->capas */
#include "gxtrad.h"        /* T9.18b (A): GxTrad (vs_cierre solo lee su es: perspectivas y 16:9) */
#include "visor2d.h"       /* T9.18b (A): VISOR_CAPA_CAJAS */
#include "visor_vita.h"    /* T9.18b (A): vvv_* */

unsigned ivgl_fbo; /* T9.18b (A): imgui_impl_vgl.cpp (MV_APP): el FBO donde pinta ImGui (0 = la pantalla) */

void guest_main(void); /* game/m_main.c */
extern void (*gos_visor_frame)(void);   /* os/pad.c: una vez por frame lógico, antes de consumir la fila */
extern void (*gos_visor_despues)(void); /* os/pad.c: después */

#define J_MEM1 0x01800000u
#define J_LOGICO 0x80223460u /* GameState+0x34 (frames lógicos, como os/pad.c) */
#define J_ESCENA 0x80223470u
#define J_SALIR_US 2000000u  /* Select+Start mantenidos (sin el menú de B) */
#define J_LINEA_US 10000000u /* una línea del registro cada ~10 s */
#define J_VENTANA 4096u      /* muestras por ventana de ~10 s (a 60 Hz son ≈ 600) */
#define X_N 16384u           /* RKO (11/12/26 11:49) — T9.19 (A): órdenes de O1 en la cola del expansor (potencia de 2; un frame entero: ver x_anillo) */
#define J_10S_MAX (4u << 20) /* T9.18b (A), A2: registros/app_10s.txt vuelve a empezar al pasar de esto */
#define VIS_ESPERA_US 60000u /* T9.18b (A): lo más que espera la copia k a que el render pinte la imagen k − 1 (visor encendido) */
#define VIS_ANILLO 3u        /* RKO (11/12/26 10:52) — T9.19 (A): los estados del visor guardados (uno por copia; el render pinta la imagen n con el de n) */
static GxmtxExpSal x_sal;     /* RKO (11/12/26 11:20) — T9.19 (A): la salida del expansor de O1 (solo la escribe él; el juego la lee tras x_esperar) */
/* RKO (11/12/26 10:52) — T9.19 (A): visor_sobre.cpp (solo con MV_APP): el anillo de estados del visor (guardar tras vs_cierre; poner/quitar alrededor del dibujo) */
void vs_anillo_guardar(unsigned i);
void vs_anillo_poner(unsigned i);
void vs_anillo_quitar(void);

/* ---------------------------------------------------------------- los ganchos de B, débiles (app_b.h) */
__attribute__((weak)) void appb_antes_de_boot(void) {}
__attribute__((weak)) int appb_preparar(const char* iso, FILE* reg) {
    (void)iso;
    if (reg) fprintf(reg, "B: sin app_b.c (sin sonido, tarjeta ni menú)\n");
    return 0;
}
__attribute__((weak)) uint32_t appb_mando(uint32_t botones, uint8_t lx, uint8_t ly, uint64_t ahora_us) {
    (void)lx, (void)ly, (void)ahora_us;
    return botones;
}
__attribute__((weak)) int appb_menu_abierto(void) { return 0; }
__attribute__((weak)) void appb_encima(int pausa) { (void)pausa; }
__attribute__((weak)) void appb_cerrar(void) {}
__attribute__((weak)) int appb_imagen_tam(struct VoImagen* im) {
    (void)im;
    return 0;
}
__attribute__((weak)) void appb_linea(char* buf, unsigned n) {
    if (n) buf[0] = 0;
}
/* RKO (11/12/26 06:49) — T9.18b (A): el lockstep con el código de la app (C: app_lockstep.{c,h}, AVISOS 06:43-06:50). Débiles: sin su .c, nada cambia */
__attribute__((weak)) int appl_activo(void) { return 0; }
__attribute__((weak)) void appl_entorno(FILE* reg) { (void)reg; }

/* ---------------------------------------------------------------- el estado */
static struct {
    const char* iso;
    AppRegistro reg;
    uint64_t t0;
    uint32_t fpscr_render;
    SceUID mtx_reg, mtx_med;
    /* la imagen */
    GxGl g;
    GxEstado es;
    GxMemView mem;
    float k169;
    uint32_t efb_w, efb_h;
    /* la tubería */
    uint8_t* fifo[2];
    uint32_t fifo_cap[2];
    uint32_t k;          /* frames metidos (el búfer es k & 1) */
    GxCola cola;
    int cola_viva;
    SceUID s_paq, s_lib;
    volatile int hueco_rc;
    volatile uint32_t hueco_us_cpu;
    int render_h;
    volatile SceUID render_tid;
    volatile int fin, pausa, salir; /* salir = código + 1 */
    volatile int apagando;
    volatile int sin_dibujo;
    volatile int sin_glfinish; /* RKO (10/12/26 17:00) — T9.18a (A), e6: DIAGNÓSTICO (pruebas/app_sin_glfinish.txt, en marcha): sin el glFinish de medida tras el
                                * swap, el render prepara el frame siguiente mientras la GPU pinta este (la columna GPU queda sin medir) */ /* RKO (10/12/26 16:52) — T9.18a (A), e5: DIAGNÓSTICO (pruebas/app_sin_dibujo.txt): el juego corre sin meter frames en gxcola (pantalla
                     * congelada): su CPU sola, para separar «el juego es así de caro» de «el trabajador/la GPU le quitan memoria» */
    /* el mando */
    uint32_t al_juego;
    uint8_t lx, ly, rx, ry;
    uint64_t t_ss;       /* desde cuándo están Select+Start (0 = no) */
    volatile uint32_t pulsados; /* RKO (10/12/26 16:33) — T9.18a (A), e2: botones vistos por el muestreo del render desde la última fila (un toque corto entre dos frames
                                 * lógicos de ≈ 120 ms se perdía: en la e1 el START de la PSTV no llegó al juego) */
    /* las medidas (mtx_med) */
    uint32_t sim[J_VENTANA], n_sim;     /* µs de simulación por frame lógico (de un gancho al siguiente, sin las pausas NI las esperas a gxcola: e2) */
    uint32_t par[J_VENTANA], n_par;     /* RKO (10/12/26 16:33) — T9.18a (A), e2: µs de pared por frame lógico (con las esperas a gxcola: el ritmo real) */
    uint64_t us_espera;                 /* e2: µs del frame lógico en curso esperando a gxcola (meter, c1, reserva) */
    uint32_t gpu[J_VENTANA], n_gpu;     /* µs de glFinish tras el swap (GPU: cota inferior, como banco_gl) */
    uint32_t ren[J_VENTANA], n_ren;     /* µs del render entero (frame_gl + presentar + encima + swap + glFinish) */
    uint32_t cpu[J_VENTANA], n_cpu;     /* µs de gxgl_frame_cpu en el trabajador */
    uint32_t err_cpu, err_gl;
    volatile uint32_t logicos, imagenes, metidos, reservas_pend;
    uint64_t t_sim_ant, us_pausa, t_pausa_total;
    uint64_t t_primera;  /* la primera imagen del juego (µs desde main) */
    /* RKO (10/12/26 16:45) — T9.18a (A), e4: la simulación por zonas (orq: «¿por qué 70 ms en combate?»), en µs del frame lógico en curso */
    uint64_t us_pad, us_copia;          /* el lector del mando (con appb_mando) y la copia de la FIFO (sin gxcola_meter) */
    uint64_t cpu_ant;                   /* runClocks del hilo del juego en el último gancho */
    uint32_t cpuj[J_VENTANA], n_cpuj;   /* µs de CPU del hilo del juego por frame lógico (runClocks: lo que corrió de verdad) */
    uint32_t zpad[J_VENTANA], n_zpad, zcop[J_VENTANA], n_zcop, zesp[J_VENTANA], n_zesp;
    uint32_t cput[J_VENTANA], n_cput;   /* µs de CPU del trabajador en gxgl_frame_cpu (frente a su pared: lo que le quitan el mezclador u otros) */
    volatile uint32_t hueco_cpu_trab;
    GxGlStats st_ult;    /* e3: las cuentas de gxgl del último frame (las copia el render tras gxgl_frame_gl, antes de liberar) */
    /* RKO (11/12/26 06:42) — T9.18b (A): el visor (mtx_vis: vs_cierre y vvv_logico en el juego, la copia de perspectivas en el trabajador, el dibujo en el render) */
    SceUID mtx_vis;
    volatile int vis_on;                 /* la capa de cajas encendida (la mira el juego en cada copia y frame lógico) */
    volatile int vis_con_espera;         /* RKO (11/12/26 10:52) — T9.19 (A): pruebas/app_visor_con_espera.txt (se mira cada ~10 s): lo de T9.18b (la copia espera a que
                                          * el render pinte la imagen anterior y se pinta el estado vivo); sin él, el anillo (sin espera). Sustituye a app_visor_sin_espera.txt */
    struct {
        GxEstPersp persp[GXESTADO_NPERSP];
        uint32_t n_persp, persp_ult, frame;
        uint8_t ancho;
        float ancho_k;
    } cam;                               /* lo del estado de GX de gxgl tras el último gxgl_frame_cpu (bajo mtx_vis) */
    volatile uint32_t hueco_n;           /* el frame (GxColaFrame.n) del último gxgl_frame_cpu */
    volatile uint32_t vis_cierres;       /* vs_cierre hechas = la imagen n tiene su instantánea si vis_cierres == n + 1 */
    volatile int32_t vis_pintada;        /* la última imagen (n) que el render pintó (−1 = ninguna; 32 bits: lectura atómica entre hilos) */
    uint32_t vis_bien, vis_adelantadas, vis_esperas, vis_esperas_vencidas, vis_sin_persp;
    uint64_t us_vis_cierre, us_vis_logico, us_vis_dibujo, us_vis_espera;
    uint32_t n_vis_cierre, n_vis_logico, n_vis_dibujo;
    uint32_t vis_logico_img;
    int32_t vis_escena_img;
    uint32_t err_realloc;                /* A4 */
    FILE* f10s;                          /* A2: registros/app_10s.txt */
    unsigned reg_n_volcado;              /* A5: lo que había en app.txt en el último volcado */
    /* RKO (11/12/26 10:52) — T9.19 (A): LAS FASES del hilo del juego (el bucle es D(N) → lógica → copia C(N) → D(N+1) → c1 junta N: el trabajador N
     * solo se solapa con el dibujo N+1). Por frame: CPU (runClocks) y pared del dibujo (fn_80011884 entero) y de la lógica (de la salida de la c1 a la
     * entrada del dibujo siguiente: mando, lógica, copia, meter), y la espera de la c1. El trabajador: lo que espera el «liberado» del render. */
    uint64_t d_t0, d_c0, post_t, post_c, us_pausa_fase;
    uint32_t fd[J_VENTANA], n_fd, fdw[J_VENTANA], n_fdw, fl[J_VENTANA], n_fl, flw[J_VENTANA], n_flw, fc1[J_VENTANA], n_fc1;
    uint32_t tlib[J_VENTANA], n_tlib;    /* µs que el trabajador espera el «liberado» del render (s_lib) antes de gxgl_frame_cpu */
    volatile uint32_t hueco_us_lib;
    /* RKO (11/12/26 10:52) — T9.19 (A): DIAGNÓSTICOS nuevos (pruebas/): app_fifo_descartar.txt (en marcha: la FIFO en «descartar», como el pase TA del
     * banco: el juego no guarda los bytes de GX ni dibuja) y app_gxcola_serie.txt (al arrancar: gxcola sin hilo, el trabajo en el hilo del juego) */
    volatile int fifo_descartar;         /* lo pedido (lo mira linea() cada ~10 s) */
    int fifo_descartar_puesto;           /* lo aplicado (el hilo del juego, en frame_host) */
    int saltar_copia;                    /* la 1.ª copia tras volver al búfer va a medias: no se mete */
    int serie;
    /* RKO (11/12/26 11:09) — T9.19 (A): DIAGNÓSTICO app_o1_diferido.txt (en marcha, SOLO junto a app_fifo_descartar.txt): O1 en «diferido» mientras la
     * FIFO descarta = lo que mide el pase TA del banco (las matrices solo-GX ni se calculan); sin descartar no se aplica (el trabajador expandiría
     * en otro hilo: gx_fifo y gos_fp_ni son globales) */
    volatile int o1_diferido;
    int o1_puesto;
    /* RKO (11/12/26 11:20) — T9.19 (A): O1 EN EL 4.º NÚCLEO (gxmtx_exp.h): el juego deja las órdenes de matriz solo-GX en una cola (x_anillo) con su
     * posición en la FIFO; el hilo expansor (núcleo 3) las ejecuta exactas en su búfer; la copia del frame espera lo que falte y junta (en vez del
     * memcpy). pruebas/app_o1_inmediato.txt (al arrancar) = O1 inmediato en el hilo del juego, como en T9.18b */
    int x_on, x_h, x_nucleo;
    volatile uint32_t x_pub, x_done;     /* órdenes metidas (solo el juego) y ejecutadas (solo el expansor), desde el arranque */
    volatile int x_salir, x_gen, x_vivo; /* x_gen: el hilo vale mientras sea el suyo (si el del núcleo 3 no arranca, se crea otro) */
    uint32_t x_base;                     /* la 1.ª orden del frame en curso */
    int x_primera;
    uint32_t x_fpscr;                    /* el del hilo del juego, con el FZ del NI */
    uint32_t x_llena, x_tiradas;         /* veces con la cola llena; órdenes de frames que no se meten (sin dibujo, descartar…) */
    int x_desborde;                      /* RKO (11/12/26 11:49) — T9.19 (A): el frame en curso tiene más de X_N órdenes (no se pinta) */
    uint32_t x_desbordes;                /* frames así */
    uint32_t x_fp_otro;                  /* RKO (11/12/26 12:53) — T9.19 (A), R-2: frames cuyo FPSCR del juego (modo: FZ/DN/RMode/AHP) no es x_fpscr */
    volatile int x_comprobar;           /* pruebas/app_o1_comprobar.txt (en marcha) */
    /* RKO (11/12/26 11:31) — T9.19 (A): DIAGNÓSTICO app_c1_relajada.txt (en marcha; NO EXACTO, solo para medir): sin la barrera c1 al salir del dibujo, el
     * trabajador del frame N sigue durante la lógica de N+1 (se junta al meter N+1): cuánto daría solapar trabajador y lógica. Rompe M1 en los frames en
     * que la lógica cambia lo que lee el trabajador (cambios de escena: texturas/TLUT); con el visor encendido, además, carrera en su estado */
    volatile int c1_relajada;
    /* RKO (11/12/26 11:29) — T9.19 (A): los tics de MusyX en el hilo del juego (gos_musyx_tic_gancho): pared y CPU por frame (dentro de la «lógica») */
    uint64_t tic_t0, tic_c0;
    uint32_t us_tic_f, cpu_tic_f;
    uint32_t ztic[J_VENTANA], n_ztic, ztc[J_VENTANA], n_ztc;
    /* RKO (11/12/26 11:42) — T9.19 (A): DIAGNÓSTICO app_trab_fases.txt (en marcha): el reloj de gxpaq (cfg.reloj) y por frame las fases del trabajador
     * (validar DL, repetir, frescos, abrir lotes; gxtex; ganchos de gxgl) frente a las del banco (gxpaq-nucleo.md: 7,2 / 6,5 / 5,1 / 1,5 con carga), y del
     * último frame las tablas que crecen con la sesión (la memo de gxtex por id, los ids de gxestado, la tabla de la caché con sus borradas) */
    volatile int tf_on;
    uint32_t tf[9][J_VENTANA], n_tf; /* RKO (11/12/26 12:22) — T9.19 (A): + [7] la espera al ayudante; 13:53: + [8] us_dec (gxpaq.h) */
    /* RKO (11/12/26 12:22) — T9.19 (A): EL AYUDANTE de gxgl_frame_cpu (gxgl.h): un hilo en el núcleo 3 que hace el barrido de la validación de gxpaq
     * mientras el trabajador valida gxtex. pruebas/app_barrido_serie.txt (en marcha): sin él, en serie como antes */
    int ay_on, ay_h, s_ay_ir, s_ay_hecho;
    volatile int ay_salir, ay_serie;
    uint32_t ay_espera_us;
    /* RKO (11/12/26 12:35) — T9.19 (A): la caché de DL con el 16:9 en bloque (gxpaq dl_rapido + gxestado_ancho_bloque). pruebas/app_dl_ancho_lento.txt
     * (en marcha): dibujo a dibujo como antes (cfg.ancho_lento; la misma salida). Del último frame, DL en bloque y dibujo a dibujo */
    volatile int dl_ancho_lento;
    volatile uint32_t dl_bloque_ult, dl_lentas_ult;
    volatile int dec_hash; /* RKO (11/12/26 13:31) — T9.19 (A): pruebas/app_dec_hash.txt (en marcha): con el hash FNV de la FIFO (gxdec_sin_hash = 0, como hasta la A-11) */
    struct { uint32_t dib, dib_cache, dl_ac, dl_fa, kb_hv, kb_copia, tramos, lote_ig, memo_hash, kb_memo_hash, ids_lentos, n_memo, n_ids, cap_ids, entradas,
             n_tabla, n_borradas, kb_vivos, memo_kb, cache_kb; } tfu;
    uint32_t x_cmp_frames, x_cmp_malos, x_cmp_ordenes, x_cmp_primera; /* frames y órdenes comprobados, frames con alguna distinta, la 1.ª (frame) */
    uint32_t xo[J_VENTANA], n_xo;        /* órdenes por frame */
    uint32_t xe[J_VENTANA], n_xe;        /* µs que la copia espera al expansor */
    /* RKO (11/12/26 10:52) — T9.19 (A): EL VISOR SIN ESPERA: un anillo de VIS_ANILLO estados del visor (vs_anillo_*, visor_sobre.cpp con MV_APP); la
     * copia k guarda el suyo en vis_anillo_n[k % VIS_ANILLO] y el render pinta la imagen n con el de n (si sigue ahí) */
    uint32_t vis_anillo_n[3];
    int32_t vis_img;                     /* la imagen que pinta el render ahora (presentar) */
    uint32_t vis_anillo_ok, vis_anillo_perdidas;
    /* RKO (11/12/26 10:53) — T9.19 (B): LA GPU POR PARTES (pruebas/app_gpu_*.txt, se miran cada ~10 s en linea(), en el hilo del render): partes = un glFinish
     * tras gxgl_frame_gl (la escena del EFB y sus copias; lo de después del swap queda en la presentación, ImGui y el blit); sin_copias = cfg.copias 0
     * (las copias del EFB a textura no se hacen; la del XFB sí); diag = gxgl_vita_diag (tijera 8×8 / sin lotes). Y lo que tarda vglSwapBuffers */
    volatile int b_partes, b_sin_copias;
    volatile unsigned b_diag;
    volatile int b_rap, b_sindesc; /* RKO (11/12/26 11:52) — T9.19 (B): app_gpu_somb_rapido.txt / app_gpu_sin_descarte.txt (en marcha; linea los aplica) */
    volatile int b_sin_aparte; /* RKO (11/12/26 12:40) — T9.19 (B2): sin las pasadas aparte de gxgl (gxgl.h, gxgl_aparte); 13:34: 1 salvo con app_gpu_aparte.txt */
    volatile int b_vbo_frame;  /* RKO (11/12/26 13:34) — T9.19 (B2): app_gpu_vbo_frame.txt (en marcha): gxgl_vbo_frame (gxgl.h) */
    volatile float b_lod;      /* RKO (11/12/26 13:08) — T9.19 (B2): app_gpu_lod.txt (en marcha): λ de más (gxgl.h, gxgl_vita_lod_mas) */
    volatile int b_fases;      /* RKO (11/12/26 12:46) — T9.19 (B2): app_gpu_cpu_fases.txt (en marcha): las fases de la CPU de gxgl_frame_gl (gxgl.h, gxgl_vita_fases) */
    uint32_t b_esc[J_VENTANA], n_b_esc;  /* µs del glFinish tras gxgl_frame_gl (con b_partes) */
    uint32_t b_swap[J_VENTANA], n_b_swap;/* µs de CPU de vglSwapBuffers */
    uint32_t b_fgl[J_VENTANA], n_b_fgl;  /* µs de CPU de gxgl_frame_gl (las llamadas de GL del frame) */
} J;
static GxTrad g_tr; /* T9.18b (A): solo su es (perspectivas y 16:9) para vs_cierre */
static char g_ruta10s[96]; /* T9.18b (A), A2 */

/* ---------------------------------------------------------------- el registro (el de app_main.c, con cerrojo) */
static void reg_v(const char* fmt, va_list ap) {
    int n;
    unsigned* pn = J.reg.n;
    if (J.mtx_reg >= 0) sceKernelLockMutex(J.mtx_reg, 1, NULL);
    if (*pn < J.reg.cap - 1) {
        n = vsnprintf(J.reg.buf + *pn, J.reg.cap - *pn, fmt, ap);
        if (n > 0) *pn += (unsigned)n;
        if (*pn > J.reg.cap - 1) *pn = J.reg.cap - 1;
    }
    if (J.mtx_reg >= 0) sceKernelUnlockMutex(J.mtx_reg, 1);
}
void app_reg(const char* fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    reg_v(fmt, ap);
    va_end(ap);
}
static void reg_volcar(void) {
    if (J.mtx_reg >= 0) sceKernelLockMutex(J.mtx_reg, 1, NULL);
    if (*J.reg.n != J.reg_n_volcado) J.reg.volcar(), J.reg_n_volcado = *J.reg.n; /* T9.18b (A), A5: solo si cambió (eran 128 KiB cada 10 s) */
    if (J.mtx_reg >= 0) sceKernelUnlockMutex(J.mtx_reg, 1);
}

struct GxGl* app_gxgl(void) { return &J.g; }
struct GxEstado* app_gxestado(void) { return &J.es; }

static uint32_t rd32(uint32_t a) {
    const uint8_t* q = (const uint8_t*)GMEM_HOST_BASE + (a & 0x3FFFFFFFu);
    return (uint32_t)q[0] << 24 | (uint32_t)q[1] << 16 | (uint32_t)q[2] << 8 | q[3];
}
static uint32_t fpscr_leer(void) {
    uint32_t r;
    __asm__ volatile("vmrs %0, fpscr" : "=r"(r));
    return r;
}
static void fpscr_poner(uint32_t r) { __asm__ volatile("vmsr fpscr, %0" : : "r"(r)); }

/* ---------------------------------------------------------------- medidas */
static void med_poner(uint32_t* v, uint32_t* n, uint32_t x) {
    if (*n < J_VENTANA) v[(*n)++] = x;
}
static int cmp_u32(const void* a, const void* b) {
    const uint32_t x = *(const uint32_t*)a, y = *(const uint32_t*)b;
    return x < y ? -1 : x > y;
}
/* p50 y p99 en ms de las n muestras (las ordena) */
static void pcts(uint32_t* v, uint32_t n, double* p50, double* p99) {
    if (n == 0) {
        *p50 = *p99 = 0.0;
        return;
    }
    qsort(v, n, sizeof *v, cmp_u32);
    *p50 = v[n / 2u] / 1000.0, *p99 = v[(n * 99u) / 100u] / 1000.0;
}

static void relojes(char* b, unsigned n);
/* RKO (11/12/26 06:42) — T9.18b (A), A2: las líneas de 10 s, a registros/app_10s.txt (se añaden y se vacían al disco; a los J_10S_MAX vuelve a empezar).
 * Sin el fichero (no se pudo abrir), al registro como antes. */
/* RKO (11/12/26 10:55) — T9.19 (A): EL TIRÓN DEL REGISTRO (A5 de T9.18a; C lo pidió): el render ya no escribe nada al disco. l10 formatea en memoria (L10B
 * bytes por ventana, dos búferes) y la E/S (fwrite + fflush de app_10s.txt, los existe_prueba de los diagnósticos, fflush de stdout/stderr y reg_volcar)
 * va en linea_es, que se encarga al hilo de E/S de C (appb_es_encargar; sin él, el débil de abajo la corre en el sitio). */
#define L10B 8192u
static char g_l10[2][L10B];
static unsigned g_l10_n[2], g_l10_i;   /* lo escrito en cada búfer; el que llena el render */
static volatile int g_es_ocupado;      /* un encargo de linea_es sin acabar (entonces el render la corre él: 20 s después, no pasa) */
static volatile uint32_t g_es_us;      /* lo que tardó el último linea_es (µs) */
static volatile int g_es_lleno = -1;   /* el búfer a escribir (−1 = ninguno) */
__attribute__((weak)) void appb_es_encargar(void (*fn)(void)) { fn(); }
static void l10(const char* fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    if (J.f10s) {
        const unsigned i = g_l10_i, n = g_l10_n[i];
        if (n < L10B - 1u) {
            const int k = vsnprintf(g_l10[i] + n, L10B - n, fmt, ap);
            if (k > 0) g_l10_n[i] = n + (unsigned)k < L10B - 1u ? n + (unsigned)k : L10B - 1u;
        }
    } else {
        reg_v(fmt, ap);
    }
    va_end(ap);
}
static int existe_prueba(const char* nombre) { /* A5: sceIoGetstat en vez de fopen + fclose */
    char ruta[96];
    SceIoStat st;
    snprintf(ruta, sizeof ruta, "%s/pruebas/%s", plat_dir(), nombre);
    return sceIoGetstat(ruta, &st) >= 0;
}
/* RKO (11/12/26 11:01) — T9.19 (B): los diagnósticos de la GPU por partes (J, bloque B): aquí solo se miran los ficheros; el bloque B de linea() los aplica en el render */
static void b_pruebas(void) {
    /* + copia_blanca y sin_cull (la cuña negra del suelo a 480×272; gxgl.h) */
    static const char* const NOM[6] = {"app_gpu_partes.txt", "app_gpu_sin_copias.txt", "app_gpu_tijera.txt", "app_gpu_sin_lotes.txt", "app_gpu_copia_blanca.txt",
                                       "app_gpu_sin_cull.txt"};
    int k, e[6];
    unsigned d;
    for (k = 0; k < 6; k++) e[k] = existe_prueba(NOM[k]);
    d = (e[2] ? GXGL_DIAG_TIJERA : 0u) | (e[3] ? GXGL_DIAG_SIN_LOTES : 0u) | (e[4] ? GXGL_DIAG_COPIA_BLANCA : 0u) | (e[5] ? GXGL_DIAG_SIN_CULL : 0u);
    if (e[0] != J.b_partes || e[1] != J.b_sin_copias || d != J.b_diag)
        app_reg("DIAGNÓSTICO (B): pruebas/ partes %d (glFinish tras gxgl_frame_gl), sin_copias %d, tijera %d, sin_lotes %d, copia_blanca %d, sin_cull %d\n", e[0], e[1],
                e[2], e[3], e[4], e[5]);
    J.b_partes = e[0], J.b_sin_copias = e[1], J.b_diag = d;
    { /* RKO (11/12/26 11:52) — T9.19 (B): los sombreadores rápidos / sin el discard trivial, en marcha */
        const int r = existe_prueba("app_gpu_somb_rapido.txt"), s = existe_prueba("app_gpu_sin_descarte.txt");
        if (r != J.b_rap || s != J.b_sindesc) app_reg("DIAGNÓSTICO (B): pruebas/ somb_rapido %d, sin_descarte %d (en marcha)\n", r, s);
        J.b_rap = r, J.b_sindesc = s;
    }
    { /* RKO (11/12/26 12:40) — T9.19 (B2): las pasadas aparte (en marcha). RKO (11/12/26 13:34): DE SERIE NO (la v6 a 960: GPU 86-96 con ellas y 84-91 sin
       * ellas, no ganan nada); app_gpu_aparte.txt las pone */
        const int a = !existe_prueba("app_gpu_aparte.txt");
        if (a != J.b_sin_aparte) app_reg("DIAGNÓSTICO (B): pruebas/app_gpu_aparte.txt %d (1 = con las pasadas aparte de gxgl)\n", !a);
        J.b_sin_aparte = a;
    }
    { /* RKO (11/12/26 13:34) — T9.19 (B2): el VBO y el IBO por frame (gxgl.h, gxgl_vbo_frame), en marcha */
        const int v = existe_prueba("app_gpu_vbo_frame.txt");
        if (v != J.b_vbo_frame) app_reg("DIAGNÓSTICO (B): pruebas/app_gpu_vbo_frame.txt %d (1 = un VBO y un IBO por frame)\n", v);
        J.b_vbo_frame = v;
    }
    { /* RKO (11/12/26 12:46) — T9.19 (B2): las fases de la CPU del render (en marcha) */
        const int f = existe_prueba("app_gpu_cpu_fases.txt");
        if (f != J.b_fases) app_reg("DIAGNÓSTICO (B): pruebas/app_gpu_cpu_fases.txt %d\n", f);
        J.b_fases = f;
    }
    { /* RKO (11/12/26 13:08) — T9.19 (B2): λ de más en todos los mapas (gxgl.h, gxgl_vita_lod_mas), en marcha: «x» (p. ej. 1); sin fichero, 0 */
        float x = 0.0f;
        if (existe_prueba("app_gpu_lod.txt")) {
            char ruta[96];
            FILE* f;
            snprintf(ruta, sizeof ruta, "%s/pruebas/app_gpu_lod.txt", plat_dir());
            if ((f = fopen(ruta, "r")) != NULL) {
                if (fscanf(f, "%f", &x) != 1 || x < -4.0f || x > 4.0f) x = 0.0f;
                fclose(f);
            }
        }
        if (x != J.b_lod) app_reg("DIAGNÓSTICO (B): pruebas/app_gpu_lod.txt → λ de más %.2f\n", (double)x);
        J.b_lod = x;
    }
}
/* los diagnósticos por fichero que se miran en marcha (cada ~10 s; en el hilo de E/S). B: los tuyos, aquí también */
static void linea_pruebas(void) {
    int sd;
    b_pruebas(); /* T9.19 (B) */
    sd = existe_prueba("app_sin_dibujo.txt"); /* e5 */
    if (sd != J.sin_dibujo) {
        J.sin_dibujo = sd;
        app_reg("DIAGNÓSTICO: pruebas/app_sin_dibujo.txt → %s\n", sd ? "existe: el juego corre SIN DIBUJAR desde aquí (no mete frames en gxcola)" : "ya no existe: vuelve a dibujar");
    }
    sd = existe_prueba("app_visor_con_espera.txt"); /* T9.18b (A); T9.19 (A): al revés (el defecto es el anillo, sin espera) */
    if (sd != J.vis_con_espera) {
        J.vis_con_espera = sd;
        app_reg("DIAGNÓSTICO: pruebas/app_visor_con_espera.txt → %s\n", sd ? "existe: con el visor, la copia ESPERA a que el render pinte la imagen anterior (T9.18b)" : "ya no existe: el anillo, sin espera");
    }
    sd = existe_prueba("app_sin_glfinish.txt"); /* e6 */
    if (sd != J.sin_glfinish) {
        J.sin_glfinish = sd;
        app_reg("DIAGNÓSTICO: pruebas/app_sin_glfinish.txt → %s\n", sd ? "existe: SIN glFinish tras el swap desde aquí (GPU sin medir: «GPU p50 0»)" : "ya no existe: vuelve el glFinish");
    }
    sd = existe_prueba("app_fifo_descartar.txt"); /* T9.19 (A): lo aplica el hilo del juego en frame_host */
    if (sd != J.fifo_descartar) {
        J.fifo_descartar = sd;
        app_reg("DIAGNÓSTICO: pruebas/app_fifo_descartar.txt → %s\n", sd ? "existe: la FIFO de GX en «descartar» (como el pase TA del banco: ni se guarda ni se dibuja)" : "ya no existe: vuelve el búfer");
    }
    sd = existe_prueba("app_o1_diferido.txt"); /* T9.19 (A) 11:09: solo con descartar; lo aplica frame_host */
    if (sd != J.o1_diferido) {
        J.o1_diferido = sd;
        app_reg("DIAGNÓSTICO: pruebas/app_o1_diferido.txt → %s\n", sd ? "existe: O1 «diferido» mientras la FIFO descarte (las matrices solo-GX no se calculan)" : "ya no existe: O1 inmediato");
    }
    sd = existe_prueba("app_c1_relajada.txt"); /* RKO (11/12/26 11:31) — T9.19 (A): sin la barrera c1 (NO exacto: solo para medir) */
    if (sd != J.c1_relajada) {
        J.c1_relajada = sd;
        app_reg("DIAGNÓSTICO: pruebas/app_c1_relajada.txt → %s\n", sd ? "existe: SIN la barrera c1 (el trabajador solapa también la lógica; NO exacto)" :
                "ya no existe: la barrera c1 de siempre");
    }
    sd = existe_prueba("app_trab_fases.txt"); /* RKO (11/12/26 11:42) — T9.19 (A): las fases del trabajador (las aplica el trabajador) */
    if (sd != J.tf_on) {
        J.tf_on = sd;
        app_reg("DIAGNÓSTICO: pruebas/app_trab_fases.txt → %s\n", sd ? "existe: el reloj de gxpaq y las fases del trabajador (línea «trabajador por fases»)" :
                "ya no existe: gxpaq sin reloj");
    }
    sd = existe_prueba("app_dl_ancho_lento.txt"); /* RKO (11/12/26 12:35) — T9.19 (A): la caché de DL con el 16:9 dibujo a dibujo (lo aplica el trabajador) */
    if (sd != J.dl_ancho_lento) {
        J.dl_ancho_lento = sd;
        app_reg("DIAGNÓSTICO: pruebas/app_dl_ancho_lento.txt → %s\n", sd ? "existe: con el 16:9 las DL de la caché van dibujo a dibujo (como antes de T9.19)" :
                "ya no existe: las DL de la caché en bloque también con el 16:9");
    }
    sd = existe_prueba("app_dec_hash.txt"); /* RKO (11/12/26 13:31) — T9.19 (A): el hash de la FIFO (lo aplica el trabajador entre frames) */
    if (sd != J.dec_hash) {
        J.dec_hash = sd;
        app_reg("DIAGNÓSTICO: pruebas/app_dec_hash.txt → %s\n", sd ? "existe: gxdec y gxpaq calculan el hash FNV de la FIFO (como hasta la A-11)" :
                "ya no existe: sin el hash de la FIFO (nadie lo lee en la Vita)");
    }
    sd = existe_prueba("app_barrido_serie.txt"); /* RKO (11/12/26 12:22) — T9.19 (A): el barrido de gxpaq sin el ayudante (lo aplica el trabajador) */
    if (sd != J.ay_serie) {
        J.ay_serie = sd;
        app_reg("DIAGNÓSTICO: pruebas/app_barrido_serie.txt → %s\n", sd ? "existe: el barrido de gxpaq EN SERIE en el trabajador (sin el ayudante del núcleo 3)" :
                "ya no existe: el barrido en el ayudante (si está en marcha)");
    }
    sd = existe_prueba("app_o1_comprobar.txt"); /* RKO (11/12/26 11:24) — T9.19 (A): el expansor frente al ejecutor de siempre, en el aparato */
    if (sd != J.x_comprobar) {
        J.x_comprobar = sd;
        app_reg("DIAGNÓSTICO: pruebas/app_o1_comprobar.txt → %s\n", sd ? "existe: cada frame, las órdenes otra vez con el ejecutor de gxmtx.c (en el hilo del juego) y "
                "sus bytes frente a los del expansor (cuesta ≈ lo de O1 inmediato)" : "ya no existe: sin comprobar");
    }
}
/* la E/S de la línea de ~10 s (hilo de E/S de C, o en el sitio) */
static void linea_es(void) {
    const uint64_t t0 = plat_us();
    const int i = g_es_lleno;
    if (i >= 0 && J.f10s) {
        if (g_l10_n[i]) fwrite(g_l10[i], 1, g_l10_n[i], J.f10s);
        g_l10_n[i] = 0;
        if (ftell(J.f10s) > (long)J_10S_MAX) { /* T9.18b (A), A2: el anillo (a lo bruto: vuelve a empezar) */
            static unsigned vueltas;
            fclose(J.f10s);
            J.f10s = fopen(g_ruta10s, "w");
            if (J.f10s) fprintf(J.f10s, "(registros/app_10s.txt: vuelta %u, pasó de %u MiB)\n", ++vueltas, J_10S_MAX >> 20);
            app_reg("app_10s.txt vuelve a empezar (vuelta %u)\n", vueltas);
        }
        if (J.f10s) fflush(J.f10s);
    }
    g_es_lleno = -1;
    linea_pruebas();
    fflush(stdout), fflush(stderr); /* e2 (B): juego.log al disco cada ~10 s */
    reg_volcar();
    g_es_us = (uint32_t)(plat_us() - t0);
    __atomic_store_n(&g_es_ocupado, 0, __ATOMIC_SEQ_CST);
}
/* la línea de cada ~10 s (en el hilo de render) */
static void linea(uint64_t ahora, uint64_t* t_ant, uint32_t* log_ant, uint32_t* img_ant) {
    static uint32_t s[J_VENTANA], gp[J_VENTANA], re[J_VENTANA], cp[J_VENTANA], pa[J_VENTANA];
    uint32_t ns, ng, nr, nc, np, lg = J.logicos, im = J.imagenes;
    double a50, a99, b50, b99, c50, c99, d50, d99, e50, e99, seg = (double)(ahora - *t_ant) / 1e6;
    char bl[1024]; /* T9.19 (A): 400 → 1024 (C añade el estirado y el mezclador) */
    SceKernelFreeMemorySizeInfo m;
    sceKernelLockMutex(J.mtx_med, 1, NULL);
    ns = J.n_sim, ng = J.n_gpu, nr = J.n_ren, nc = J.n_cpu, np = J.n_par;
    memcpy(pa, J.par, np * sizeof *pa);
    memcpy(s, J.sim, ns * sizeof *s), memcpy(gp, J.gpu, ng * sizeof *gp), memcpy(re, J.ren, nr * sizeof *re), memcpy(cp, J.cpu, nc * sizeof *cp);
    J.n_sim = J.n_gpu = J.n_ren = J.n_cpu = J.n_par = 0;
    sceKernelUnlockMutex(J.mtx_med, 1);
    pcts(s, ns, &a50, &a99), pcts(gp, ng, &b50, &b99), pcts(re, nr, &c50, &c99), pcts(cp, nc, &d50, &d99), pcts(pa, np, &e50, &e99);
    memset(&m, 0, sizeof m);
    m.size = sizeof m;
    sceKernelGetFreeMemorySize(&m);
    appb_linea(bl, sizeof bl);
    /* T9.19 (A): los diagnósticos (linea_pruebas), los fflush y el anillo de app_10s.txt van en linea_es (al final, encargada al hilo de E/S) */
    if (!J.f10s && *J.reg.n > (J.reg.cap / 10u) * 8u) { /* e2 (B): el 20 %% final del registro, para la salida (UNIMPL, gxcola, B) */
        static int avisado;
        if (!avisado++) app_reg("(registro al 80 %%: sin más líneas de 10 s; quedan para la salida)\n");
        g_es_lleno = -1;
        if (!__atomic_exchange_n(&g_es_ocupado, 1, __ATOMIC_SEQ_CST)) appb_es_encargar(linea_es);
        *t_ant = ahora, *log_ant = lg, *img_ant = im;
        return;
    }
    l10("t=%.1f s: frames lógicos %u (%.1f/s de juego), imágenes %u (%.1f/s), escena %d; frame lógico (pared) p50 %.1f p99 %.1f ms; simulación (sin esperar a gxcola) p50 %.1f p99 %.1f ms (n %u); GPU (glFinish) p50 %.1f "
            "p99 %.1f ms; render entero p50 %.1f p99 %.1f ms; gxgl_frame_cpu p50 %.1f p99 %.1f ms; errores cpu %u gl %u; libre de usuario %.1f MiB, "
            "vitaGL RAM %u KiB VRAM %u KiB libres, montón en uso %u KiB; pausa (menú) %.1f s%s%s\n",
            (double)(ahora - J.t0) / 1e6, lg, seg > 0 ? (double)(lg - *log_ant) / seg : 0.0, im, seg > 0 ? (double)(im - *img_ant) / seg : 0.0,
            (int)rd32(J_ESCENA), e50, e99, a50, a99, ns, b50, b99, c50, c99, d50, d99, J.err_cpu, J.err_gl, (double)m.size_user / 1048576.0,
            (unsigned)(vglMemFree(VGL_MEM_RAM) / 1024u), (unsigned)(vglMemFree(VGL_MEM_VRAM) / 1024u), (unsigned)(mallinfo().uordblks / 1024u),
            (double)J.t_pausa_total / 1e6, bl[0] ? "; " : "", bl);
    { /* e4: la simulación por zonas (p50 / p99 en ms) y los relojes */
        static uint32_t v[J_VENTANA];
        double z[5][2];
        uint32_t nn[5];
        uint32_t* src[5] = {J.cpuj, J.zpad, J.zcop, J.zesp, J.cput};
        uint32_t* nsrc[5] = {&J.n_cpuj, &J.n_zpad, &J.n_zcop, &J.n_zesp, &J.n_cput};
        char rl[96];
        int i;
        for (i = 0; i < 5; i++) {
            sceKernelLockMutex(J.mtx_med, 1, NULL);
            nn[i] = *nsrc[i];
            memcpy(v, src[i], nn[i] * sizeof *v);
            *nsrc[i] = 0;
            sceKernelUnlockMutex(J.mtx_med, 1);
            pcts(v, nn[i], &z[i][0], &z[i][1]);
        }
        relojes(rl, sizeof rl);
        l10("  mando ahora: botones 0x%08X sticks lx %u ly %u rx %u ry %u (128 = centro; e4)\n", (unsigned)J.al_juego, J.lx, J.ly, J.rx, J.ry);
        l10("  zonas del hilo del juego: CPU que corrió p50 %.1f p99 %.1f ms (n %u); mando %.2f / %.2f; copia de la FIFO %.2f / %.2f; esperas a gxcola "
                "%.1f / %.1f ms; trabajador: CPU en gxgl_frame_cpu p50 %.1f p99 %.1f ms (pared: arriba); %s\n",
                z[0][0], z[0][1], nn[0], z[1][0], z[1][1], z[2][0], z[2][1], z[3][0], z[3][1], z[4][0], z[4][1], rl);
    }
    { /* e3: de qué está hecho el último frame (dónde se va la GPU: dibujo frente a copias) */
        const GxGlStats* q = &J.st_ult;
        l10("  último frame: EFB %ux%u ss %d; lotes %u, dibujos %u, llamadas GL %u (+%u de copias), cambios de programa %u / estado %u / textura %u; "
                "copias del EFB %u (pantalla %u, borran %u, al XFB %u), texturas de copia vivas %u (%u KiB); CPU gxpaq %.1f, ganchos %.1f, GL %.1f, copias %.1f ms\n",
                J.g.cfg.ancho, J.g.cfg.alto, (int)J.g.cfg.ss, q->lotes, q->dibujos, q->llamadas, q->llamadas_copia, q->cambios_prog, q->cambios_estado,
                q->cambios_tex, q->copias_hechas, q->copias_pantalla, q->copias_borran, q->xfb_copias, q->copias_vivas, q->kb_copias, (double)q->ns_paq / 1e6,
                (double)q->ns_lotes / 1e6, (double)q->ns_dibujo / 1e6, (double)q->ns_copias / 1e6);
        /* RKO (11/12/26 12:35) — T9.19 (A): la caché de DL con el 16:9 */
        l10("  caché de DL (T9.19): último frame %u DL en bloque, %u dibujo a dibujo; con el 16:9 %s\n", (unsigned)J.dl_bloque_ult, (unsigned)J.dl_lentas_ult,
            J.dl_ancho_lento ? "dibujo a dibujo (app_dl_ancho_lento)" : "en bloque");
        l10("  hash FNV de la FIFO (T9.19): %s\n", J.dec_hash ? "SÍ (app_dec_hash)" : "no"); /* RKO (11/12/26 13:31) — T9.19 (A) */
    }
    { /* RKO (11/12/26 10:53) — T9.19 (B): LA GPU POR PARTES (J, bloque B): los diagnósticos se encienden y apagan EN MARCHA con su fichero (aquí, en el
       * hilo del render, entre dos frames: el trabajador no lee gxgl_vita_diag; cfg.copias sí, en cb_lote, y un frame a medias da igual en un diagnóstico) */
        static uint32_t v[J_VENTANA];
        double p[3][2];
        uint32_t nn[3];
        uint32_t* src[3] = {J.b_esc, J.b_swap, J.b_fgl};
        uint32_t* nsrc[3] = {&J.n_b_esc, &J.n_b_swap, &J.n_b_fgl};
        const unsigned d = J.b_diag; /* los ficheros los mira b_pruebas (en linea_pruebas, hilo de E/S); aquí se aplican */
        const int e[4] = {J.b_partes, J.b_sin_copias, (d & GXGL_DIAG_TIJERA) != 0, (d & GXGL_DIAG_SIN_LOTES) != 0};
        int k;
        gxgl_vita_diag = d;
        J.g.cfg.copias = (uint8_t)(e[1] ? 0 : 1);
        /* RKO (11/12/26 11:52) — T9.19 (B): los sombreadores rápidos / sin el discard trivial, también EN MARCHA (gxgl busca los programas con la variante:
         * al cambiarla, los lotes compilan la otra o la leen de la caché GXP; aquí, en el render, entre frames) */
        gxsomb_rapido = J.b_rap, gxsomb_descarte_trivial = !J.b_sindesc;
        gxgl_aparte = !J.b_sin_aparte; /* RKO (11/12/26 12:40) — T9.19 (B2): aquí, en el render entre frames (gxgl_frame_gl lo lee al empezar) */
        gxgl_vbo_frame = J.b_vbo_frame; /* RKO (11/12/26 13:34) — T9.19 (B2): igual */
        for (k = 0; k < 3; k++) {
            sceKernelLockMutex(J.mtx_med, 1, NULL);
            nn[k] = *nsrc[k];
            memcpy(v, src[k], nn[k] * sizeof *v);
            *nsrc[k] = 0;
            sceKernelUnlockMutex(J.mtx_med, 1);
            pcts(v, nn[k], &p[k][0], &p[k][1]);
        }
        l10("  B: GPU por partes: escena del EFB + copias (glFinish tras gxgl_frame_gl, solo con partes) p50 %.1f p99 %.1f ms (n %u); CPU de gxgl_frame_gl p50 %.1f "
                "p99 %.1f; vglSwapBuffers p50 %.2f p99 %.2f ms; diagnósticos: partes %d sin_copias %d tijera %d sin_lotes %d (gxgl_vita_diag 0x%X); EFB %ux%u\n",
                p[0][0], p[0][1], nn[0], p[2][0], p[2][1], p[1][0], p[1][1], e[0], e[1], e[2], e[3], d, J.g.cfg.ancho, J.g.cfg.alto);
        /* RKO (11/12/26 11:21) — T9.19 (B): el censo de las texturas subidas desde el arranque (gxgl_vita.tex_*) y gxgl_vita_bc1 */
        l10("  B: texturas subidas (acumulado): BC1 comprimidas %u (%u KiB), BC1 → RGBA8 %u (%u KiB), mips completados RGBA8 %u (%u KiB), otras RGBA8 %u (%u KiB); "
                "gxgl_vita_bc1 %u\n", gxgl_vita.tex_n[0], gxgl_vita.tex_kib[0], gxgl_vita.tex_n[1], gxgl_vita.tex_kib[1], gxgl_vita.tex_n[2], gxgl_vita.tex_kib[2],
                gxgl_vita.tex_n[3], gxgl_vita.tex_kib[3], gxgl_vita_bc1);
        /* RKO (11/12/26 12:40) — T9.19 (B2): las pasadas aparte (acumulado desde el arranque) */
        l10("  B: pasadas aparte %s: frames %u, copias %u (acumulado); VBO por frame %s: frames %u, el último %u KiB\n", gxgl_aparte ? "SÍ (app_gpu_aparte.txt)" : "no",
            gxgl_aparte_frames, gxgl_aparte_copias, gxgl_vbo_frame ? "SÍ" : "no", gxgl_vbo_frame_frames, gxgl_vbo_frame_kib); /* 13:34: + el VBO por frame */
        { /* RKO (11/12/26 12:46) — T9.19 (B2): las fases de la CPU de gxgl_frame_gl (media por frame en esta ventana; se aplica aquí, en el render) */
            uint32_t us[GXGL_FASES];
            const uint32_t nf = gxgl_fases_leer(us);
            if (nf) {
                const double d = (double)nf * 1000.0;
                l10("  B: CPU de gxgl_frame_gl por fases (ms por frame, n %u): copias %.2f, programa %.2f, estado %.2f, texturas %.2f, uniformes %.2f, paleta+IBO %.2f, "
                    "atributos+VBO %.2f, dibujo %.2f, lo demás %.2f\n", nf, us[1] / d, us[2] / d, us[3] / d, us[4] / d, us[5] / d, us[6] / d, us[7] / d, us[8] / d, us[0] / d);
            }
            gxgl_vita_fases = J.b_fases;
            if (gxgl_vita_lod_mas != J.b_lod) l10("  B: λ de más en todos los mapas %.2f (app_gpu_lod.txt)\n", (double)J.b_lod); /* T9.19 (B2) */
            gxgl_vita_lod_mas = J.b_lod;
        }
    }
    { /* RKO (11/12/26 06:42) — T9.18b (A): el visor en la ventana de ~10 s (apagado: todo 0 = coste cero) */
        uint32_t c, l, d;
        uint64_t uc, ul, ud, ue;
        sceKernelLockMutex(J.mtx_vis, 1, NULL);
        c = J.n_vis_cierre, l = J.n_vis_logico, d = J.n_vis_dibujo, uc = J.us_vis_cierre, ul = J.us_vis_logico, ud = J.us_vis_dibujo, ue = J.us_vis_espera;
        J.n_vis_cierre = J.n_vis_logico = J.n_vis_dibujo = 0, J.us_vis_cierre = J.us_vis_logico = J.us_vis_dibujo = J.us_vis_espera = 0;
        sceKernelUnlockMutex(J.mtx_vis, 1);
        l10("  visor %s (capas 0x%X): vs_cierre %u (media %.1f µs), vvv_logico %u (%.1f µs), dibujos %u (%.1f µs), espera al render %.1f ms en total; "
            "imágenes con su instantánea %u, adelantadas %u; esperas %u (vencidas %u); sin perspectiva de gxgl %u; A4 realloc fallidos %u\n",
            J.vis_on ? "ENCENDIDO" : "apagado", eo_opciones()->capas, c, c ? (double)uc / c : 0.0, l, l ? (double)ul / l : 0.0, d, d ? (double)ud / d : 0.0,
            (double)ue / 1000.0, J.vis_bien, J.vis_adelantadas, J.vis_esperas, J.vis_esperas_vencidas, J.vis_sin_persp, J.err_realloc);
        l10("  visor sin espera (T9.19, el anillo de %u): imágenes pintadas con su estado %u, sin su estado (no pintadas) %u%s\n", VIS_ANILLO, J.vis_anillo_ok,
            J.vis_anillo_perdidas, J.vis_con_espera ? " — app_visor_con_espera.txt: con la espera de T9.18b" : "");
    }
    { /* RKO (11/12/26 10:55) — T9.19 (A): LAS FASES del hilo del juego (p50 / p99 en ms; CPU = runClocks, pared = reloj) y lo que espera el trabajador al render */
        static uint32_t v[J_VENTANA];
        double z[6][2];
        uint32_t nn[6];
        uint32_t* src[6] = {J.fl, J.flw, J.fd, J.fdw, J.fc1, J.tlib};
        uint32_t* nsrc[6] = {&J.n_fl, &J.n_flw, &J.n_fd, &J.n_fdw, &J.n_fc1, &J.n_tlib};
        int i;
        for (i = 0; i < 6; i++) {
            sceKernelLockMutex(J.mtx_med, 1, NULL);
            nn[i] = *nsrc[i];
            memcpy(v, src[i], nn[i] * sizeof *v);
            *nsrc[i] = 0;
            sceKernelUnlockMutex(J.mtx_med, 1);
            pcts(v, nn[i], &z[i][0], &z[i][1]);
        }
        l10("  fases (T9.19): lógica CPU p50 %.1f p99 %.1f, pared %.1f / %.1f ms; dibujo CPU %.1f / %.1f, pared %.1f / %.1f ms; espera de la c1 %.1f / %.1f ms "
            "(n %u); trabajador esperando al render %.1f / %.1f ms; FIFO %s%s%s; linea() %.2f ms, su E/S %.2f ms\n",
            z[0][0], z[0][1], z[1][0], z[1][1], z[2][0], z[2][1], z[3][0], z[3][1], z[4][0], z[4][1], nn[4], z[5][0], z[5][1],
            J.fifo_descartar_puesto ? (J.o1_puesto ? "DESCARTAR + O1 diferido" : "DESCARTAR") : "búfer", J.serie ? "; gxcola EN SERIE (app_gxcola_serie.txt)" : "",
            J.c1_relajada ? "; SIN BARRERA c1 (app_c1_relajada.txt; la espera va al meter)" : "", (double)(plat_us() - ahora) / 1000.0,
            (double)g_es_us / 1000.0);
    }
    { /* RKO (11/12/26 11:20) — T9.19 (A): O1 en el 4.º núcleo (órdenes por frame y lo que la copia espera al expansor) */
        static uint32_t v[J_VENTANA];
        double o[2], e[2];
        uint32_t n;
        sceKernelLockMutex(J.mtx_med, 1, NULL);
        n = J.n_xo, memcpy(v, J.xo, n * sizeof *v), J.n_xo = 0;
        sceKernelUnlockMutex(J.mtx_med, 1);
        pcts(v, n, &o[0], &o[1]);
        sceKernelLockMutex(J.mtx_med, 1, NULL);
        n = J.n_xe, memcpy(v, J.xe, n * sizeof *v), J.n_xe = 0;
        sceKernelUnlockMutex(J.mtx_med, 1);
        pcts(v, n, &e[0], &e[1]);
        if (J.x_on)
            l10("  O1 (T9.19): EXPANSOR en el núcleo %d: órdenes por frame p50 %.0f p99 %.0f; la copia lo espera p50 %.2f p99 %.2f ms (n %u); %llu ejecutadas, "
                "NI distinto %u, sin memoria %u, cola llena %u, tiradas %u, frames sin pintar por > %u órdenes %u; comprobar%s: %u frames (%u órdenes), "
                "frames DISTINTOS %u (el 1.º, copia %u); frames con el FPSCR del juego distinto del del expansor %u\n",
                J.x_nucleo, o[0], o[1], e[0], e[1], n, (unsigned long long)x_sal.ordenes, x_sal.ni_distinto, x_sal.sin_memoria, J.x_llena, J.x_tiradas,
                X_N, J.x_desbordes, J.x_comprobar ? " (EN MARCHA)" : "", J.x_cmp_frames, J.x_cmp_ordenes, J.x_cmp_malos, J.x_cmp_primera, J.x_fp_otro);
        else
            l10("  O1 (T9.19): inmediato en el hilo del juego (sin expansor)\n");
        /* RKO (11/12/26 11:29) — T9.19 (A): los tics de MusyX por frame (dentro de la lógica) */
        sceKernelLockMutex(J.mtx_med, 1, NULL);
        n = J.n_ztic, memcpy(v, J.ztic, n * sizeof *v), J.n_ztic = 0;
        sceKernelUnlockMutex(J.mtx_med, 1);
        pcts(v, n, &o[0], &o[1]);
        sceKernelLockMutex(J.mtx_med, 1, NULL);
        n = J.n_ztc, memcpy(v, J.ztc, n * sizeof *v), J.n_ztc = 0;
        sceKernelUnlockMutex(J.mtx_med, 1);
        pcts(v, n, &e[0], &e[1]);
        l10("  tics de MusyX en el hilo del juego (T9.19), por frame: pared p50 %.2f p99 %.2f ms, CPU p50 %.2f p99 %.2f ms (n %u)\n", o[0], o[1], e[0], e[1], n);
    }
    if (J.tf_on) { /* RKO (11/12/26 11:42) — T9.19 (A): app_trab_fases.txt: las fases del trabajador (pared, p50 / p99 ms) y las tablas del último frame */
        static uint32_t w[9][J_VENTANA];
        double a[9], b[9];
        uint32_t m, k;
        __typeof__(J.tfu) u;
        sceKernelLockMutex(J.mtx_med, 1, NULL);
        m = J.n_tf;
        for (k = 0; k < 9; k++) memcpy(w[k], J.tf[k], m * sizeof w[k][0]);
        J.n_tf = 0, u = J.tfu;
        sceKernelUnlockMutex(J.mtx_med, 1);
        for (k = 0; k < 9; k++) pcts(w[k], m, &a[k], &b[k]);
        l10("  trabajador por fases (T9.19, app_trab_fases, pared p50/p99 ms, n %u): gxpaq entero %.1f/%.1f; validar DL %.1f/%.1f, repetir %.1f/%.1f, frescos %.1f/%.1f, "
            "abrir lotes %.1f/%.1f; gxtex %.1f/%.1f; ganchos de gxgl %.1f/%.1f; barrido %s, espera al ayudante %.1f/%.1f; por gxdec (frescos dentro) %.1f/%.1f\n",
            m, a[6], b[6], a[0], b[0], a[1], b[1], a[2], b[2], a[3], b[3], a[4], b[4], a[5], b[5],
            !J.ay_on ? "en serie (sin ayudante)" : J.ay_serie ? "en serie (app_barrido_serie)" : "en el ayudante (núcleo 3)", a[7], b[7], a[8], b[8]);
        l10("    último frame: dibujos %u (de la caché %u), DL aciertos %u fallos %u, hasheado %u KiB, copiado %u KiB, tramos %u, caché de DL %u KiB; gxtex: "
            "validadas en lote %u, hasheadas %u (%u KiB), ids lentos %u, memo %u entradas (%u KiB), caché %u entradas (%u KiB vivos), tabla %u (borradas %u); "
            "ids de gxestado %u / %u\n",
            u.dib, u.dib_cache, u.dl_ac, u.dl_fa, u.kb_hv, u.kb_copia, u.tramos, u.cache_kb, u.lote_ig, u.memo_hash, u.kb_memo_hash, u.ids_lentos, u.n_memo,
            u.memo_kb, u.entradas, u.kb_vivos, u.n_tabla, u.n_borradas, u.n_ids, u.cap_ids);
    }
    /* T9.19 (A): la E/S, al hilo de E/S (C) o en el sitio: este búfer se escribe; el render sigue en el otro */
    if (!__atomic_exchange_n(&g_es_ocupado, 1, __ATOMIC_SEQ_CST)) {
        g_es_lleno = (int)g_l10_i;
        g_l10_i ^= 1u;
        appb_es_encargar(linea_es);
    } /* (si el encargo anterior no acabó, las líneas siguen en este búfer y van con el próximo) */
    *t_ant = ahora, *log_ant = lg, *img_ant = im;
}

/* e4: µs de CPU que ha corrido el hilo (runClocks de sceKernelGetThreadInfo; 0 = el que llama) */
static uint64_t cpu_hilo(SceUID tid) {
    SceKernelThreadInfo ti;
    memset(&ti, 0, sizeof ti);
    ti.size = sizeof ti;
    if (sceKernelGetThreadInfo(tid ? tid : sceKernelGetThreadId(), &ti) < 0) return 0;
    return (uint64_t)ti.runClocks;
}
/* e4 (orq): los relojes que DE VERDAD tiene la consola (no los cambia la app salvo la CPU a 444, como el banco) */
static void relojes(char* b, unsigned n) {
    snprintf(b, n, "relojes CPU %d, bus %d, GPU %d, XBAR %d MHz", scePowerGetArmClockFrequency(), scePowerGetBusClockFrequency(),
             scePowerGetGpuClockFrequency(), scePowerGetGpuXbarClockFrequency());
}

/* ---------------------------------------------------------------- el ayudante del trabajador (núcleo 3) */
/* RKO (11/12/26 12:22) — T9.19 (A): gxgl.h (GxGlAyudante). Hace una cosa por frame (el barrido de gxpaq, ≈ 9 ms en la PSTV) mientras el trabajador valida
 * gxtex; los semáforos son la barrera de memoria entre los dos (antes de lanzar: gxpaq_frame_empezar; después de esperar: gxpaq_frame_seguir) */
static void (*volatile ay_fn)(void*);
static void* volatile ay_arg;
static int ay_hilo(void* a) {
    (void)a;
    for (;;) {
        while (sceKernelWaitSema(J.s_ay_ir, 1, NULL) < 0) {}
        if (J.ay_salir) break;
        ay_fn(ay_arg);
        sceKernelSignalSema(J.s_ay_hecho, 1);
    }
    return 0;
}
static void ay_lanzar(void (*fn)(void*), void* arg) {
    ay_fn = fn, ay_arg = arg;
    sceKernelSignalSema(J.s_ay_ir, 1);
}
static void ay_esperar(void) {
    const uint64_t t0 = plat_us();
    while (sceKernelWaitSema(J.s_ay_hecho, 1, NULL) < 0) {}
    J.ay_espera_us = (uint32_t)(plat_us() - t0);
}

/* ---------------------------------------------------------------- el trabajador de gxcola (núcleo 1) */
static int trabajo(void* ud, const GxColaFrame* f) {
    uint64_t t0;
    int rc;
    uint32_t fp_ant = 0;
    (void)ud;
    t0 = plat_us();
    while (sceKernelWaitSema(J.s_lib, 1, NULL) < 0) {} /* contrato 2: el render ya no lee lo del frame anterior */
    J.hueco_us_lib = (uint32_t)(plat_us() - t0); /* T9.19 (A): la espera al render */
    if (J.serie) fp_ant = fpscr_leer(), fpscr_poner(J.fpscr_render); /* T9.19 (A): en serie, en el hilo del juego: el FPSCR del render, como el trabajador */
    t0 = plat_us();
    const int tf = J.tf_on; /* RKO (11/12/26 11:42) — T9.19 (A): app_trab_fases.txt (el reloj de gxpaq solo con el diagnóstico) */
    J.g.paq.cfg.reloj = tf ? plat_us : NULL;
    const uint64_t tex0 = gxgl_vita.ns_tex;
    const uint64_t c0 = cpu_hilo(0);
    { /* RKO (11/12/26 12:22) — T9.19 (A): el ayudante, entre frames y en el mismo hilo que llama a gxgl_frame_cpu */
        const int ay = J.ay_on && !J.ay_serie;
        gxgl_ayudante.lanzar = ay ? ay_lanzar : NULL, gxgl_ayudante.esperar = ay ? ay_esperar : NULL;
        J.ay_espera_us = 0;
    }
    J.g.paq.cfg.ancho_lento = (uint8_t)(J.dl_ancho_lento != 0); /* RKO (11/12/26 12:35) — T9.19 (A): app_dl_ancho_lento.txt */
    gxdec_sin_hash = !J.dec_hash; /* RKO (11/12/26 13:31) — T9.19 (A): app_dec_hash.txt; solo el trabajador usa gxdec en la app (entre frames) */
    rc = gxgl_frame_cpu(&J.g, f->fifo, f->len, &J.mem);
    J.hueco_cpu_trab = (uint32_t)(cpu_hilo(0) - c0);
    J.dl_bloque_ult = J.g.paq.st.dl_bloque, J.dl_lentas_ult = J.g.paq.st.dl_lentas; /* T9.19 (A) */
    if (tf) {
        const GxPaqStats* s = &J.g.paq.st;
        const GxTexCacheStats* x = &J.g.tex.st;
        const uint32_t ttex = (uint32_t)((gxgl_vita.ns_tex - tex0) / 1000u), tgan = (uint32_t)(J.g.st.ns_lotes / 1000u);
        sceKernelLockMutex(J.mtx_med, 1, NULL);
        if (J.n_tf < J_VENTANA) {
            const uint32_t k = J.n_tf++;
            J.tf[0][k] = s->us_val, J.tf[1][k] = s->us_rep, J.tf[2][k] = s->us_fre, J.tf[3][k] = s->us_lote;
            J.tf[4][k] = ttex, J.tf[5][k] = tgan, J.tf[6][k] = (uint32_t)(J.g.st.ns_paq / 1000u), J.tf[7][k] = J.ay_espera_us, J.tf[8][k] = s->us_dec;
        }
        J.tfu.dib = s->dibujos, J.tfu.dib_cache = s->dib_cache, J.tfu.dl_ac = s->dl_aciertos, J.tfu.dl_fa = s->dl_fallos;
        J.tfu.kb_hv = s->bytes_hv / 1024u, J.tfu.kb_copia = s->bytes_copia / 1024u, J.tfu.tramos = s->tramos, J.tfu.cache_kb = s->cache_kb;
        J.tfu.lote_ig = x->lote_iguales, J.tfu.memo_hash = x->memo_hash, J.tfu.kb_memo_hash = (uint32_t)(x->memo_bytes_hash / 1024u);
        J.tfu.ids_lentos = x->ids_lentos, J.tfu.memo_kb = x->memo_kb, J.tfu.entradas = x->entradas, J.tfu.kb_vivos = x->kb_vivos;
        J.tfu.n_memo = J.g.tex.n_memo, J.tfu.n_tabla = J.g.tex.n_tabla, J.tfu.n_borradas = J.g.tex.n_borradas;
        J.tfu.n_ids = J.es.n_ids, J.tfu.cap_ids = J.es.cap_ids;
        sceKernelUnlockMutex(J.mtx_med, 1);
    }
    J.hueco_rc = rc, J.hueco_us_cpu = (uint32_t)(plat_us() - t0);
    J.hueco_n = f->n; /* T9.18b (A): qué imagen va a pintar el render */
    if (rc != 0) J.err_cpu++;
    if (J.vis_on) { /* RKO (11/12/26 06:42) — T9.18b (A): la cámara del estado de GX de gxgl (lo que el trabajador acaba de dejar en J.es) para vs_cierre */
        sceKernelLockMutex(J.mtx_vis, 1, NULL);
        memcpy(J.cam.persp, J.es.persp, sizeof J.cam.persp);
        J.cam.n_persp = J.es.n_persp, J.cam.persp_ult = J.es.persp_ult, J.cam.frame = f->n;
        J.cam.ancho = J.es.ancho, J.cam.ancho_k = J.es.ancho_k;
        sceKernelUnlockMutex(J.mtx_vis, 1);
    }
    if (J.serie) fpscr_poner(fp_ant);
    sceKernelSignalSema(J.s_paq, 1);
    return rc;
}

/* ---------------------------------------------------------------- el render (núcleo 2) */
/* RKO (10/12/26 16:33) — T9.18a (A), e2: el muestreo del mando a ≈ 50-60 Hz en el render (sceCtrl se puede leer desde cualquier hilo): lo pulsado entre dos filas */
static void muestrear(void) {
    SceCtrlData c;
    memset(&c, 0, sizeof c);
    if (vm_ext2()) sceCtrlPeekBufferPositiveExt2(0, &c, 1);
    else sceCtrlPeekBufferPositive(0, &c, 1);
    __atomic_or_fetch(&J.pulsados, c.buttons, __ATOMIC_SEQ_CST);
}
/* RKO (10/12/26 16:33) — T9.18a (A), e2: LA IMAGEN A LA PANTALLA. gxgl_presentar pinta el XFB en SU FBO (pant_fbo/pant_tex), no en el framebuffer 0: faltaba llevarlo a la
 * pantalla con ivgl_blit, como banco_menu.c y banco_visor.c (la e1 salía negra con la GPU trabajando) */
/* RKO (11/12/26 06:42) — T9.18b (A): presentar + lo de encima (el visor y el menú de B: appb_encima) EN EL FBO DE LA PRESENTACIÓN (pant_fbo: ivgl_fbo) y luego
 * el blit a la pantalla. n = la imagen que se pinta (−1 en la pausa del menú: la misma de antes) */
static void presentar(int pausa, int32_t n) {
    gxgl_presentar(&J.g, 960u, 544u, 0, NULL);
    if (J.vis_on && n >= 0) {
        const int32_t d = (int32_t)(J.vis_cierres - ((uint32_t)n + 1u)); /* la instantánea de la imagen n es la de la vs_cierre n + 1 (la de su copia) */
        if (d == 0) J.vis_bien++;
        else if (d > 0) J.vis_adelantadas++;
    }
    if (n >= 0) J.vis_pintada = n; /* (siempre: al encender el visor no hay que esperar a un valor viejo) */
    J.vis_img = n >= 0 ? n : J.vis_pintada; /* T9.19 (A): con qué estado del anillo se pinta (en la pausa, el de la última imagen) */
    ivgl_fbo = J.g.pant_fbo;
    appb_encima(pausa);
    ivgl_fbo = 0;
    ivgl_blit(J.g.pant_tex);
}
/* el dibujo del visor (lo llama mv_dibujar dentro del frame de ImGui de appb_encima: app_b.h) */
int app_visor_activo(void) { return (eo_opciones()->capas & VISOR_CAPA_CAJAS) != 0; } /* la opción (con el menú abierto también: VO_AL_MOMENTO) */
void app_visor_dibujar(void* ud) {
    SobreMarco m;
    const uint64_t t0 = plat_us();
    (void)ud;
    sceKernelLockMutex(J.mtx_vis, 1, NULL);
    vvv_marco(&m, J.g.cfg.ancho169, appb_menu_abierto(), J.vis_logico_img, J.vis_escena_img);
    vvv_capas = eo_opciones()->capas;
    if (!J.vis_con_espera) { /* RKO (11/12/26 10:52) — T9.19 (A): el anillo: la imagen n con el estado guardado en SU copia (si sigue ahí) */
        const int32_t n = J.vis_img;
        if (n >= 0 && J.vis_anillo_n[(uint32_t)n % VIS_ANILLO] == (uint32_t)n + 1u) {
            vs_anillo_poner((uint32_t)n % VIS_ANILLO);
            vvv_dibujar(&m);
            vs_anillo_quitar();
            J.vis_anillo_ok++;
        } else {
            J.vis_anillo_perdidas++; /* (sin su estado: no se pinta antes que pintarla adelantada) */
        }
    } else {
        vvv_dibujar(&m); /* T9.18b: el estado vivo (con la espera de la copia, el de esta imagen; sin ella, quizá el de la siguiente) */
    }
    J.us_vis_dibujo += plat_us() - t0, J.n_vis_dibujo++;
    sceKernelUnlockMutex(J.mtx_vis, 1);
}
static void reponer(void) { /* R1 de T9.16a: gxgl no repone FBO, viewport ni scissor al empezar su frame */
    glBindFramebuffer(GL_FRAMEBUFFER, J.g.fbo);
    glViewport(0, 0, (GLsizei)(J.g.cfg.ancho + (J.g.cfg.ancho & 1u)), (GLsizei)J.g.cfg.alto);
    glEnable(GL_SCISSOR_TEST);
}
static int render_hilo(void* a) {
    uint64_t t_lin = plat_us(), t_ant_img = 0;
    uint32_t log_ant = 0, img_ant = 0;
    (void)a;
    J.render_tid = sceKernelGetThreadId();
    fpscr_poner(J.fpscr_render); /* T9.18b (A), A3: el del render, explícito (hoy lo heredaba bien: 0x03000000) */
    vglWaitVblankStart(GL_FALSE);
    while (!J.fin) {
        SceUInt to = 20000;
        const int r = sceKernelWaitSema(J.s_paq, 1, &to);
        const uint64_t ahora = plat_us();
        muestrear();
        if (r == 0 && !J.fin) {
            const int rc = J.hueco_rc;
            const uint32_t uc = J.hueco_us_cpu, ut = J.hueco_cpu_trab, ul = J.hueco_us_lib;
            const int32_t n_img = (int32_t)J.hueco_n; /* T9.18b (A), R-A1: antes del «liberado» (luego el trabajador ya puede ir por la siguiente) */
            uint64_t t1, t2, tb0, tb1, tb2 = 0; /* tb*: T9.19 (B) */
            tb0 = plat_us();
            if (gxgl_frame_gl(&J.g, rc) != 0) J.err_gl++;
            tb1 = plat_us();
            J.st_ult = J.g.st; /* e3: antes de liberar (el trabajador las pone a 0 en el frame siguiente) */
            sceKernelSignalSema(J.s_lib, 1); /* «liberado por el render» */
            if (J.b_partes) glFinish(), tb2 = plat_us(); /* RKO (11/12/26 10:53) — T9.19 (B): la escena del EFB y sus copias, aparte */
            presentar(0, n_img); /* T9.18b (A): + appb_encima dentro (en el FBO de la presentación) */
            reponer();
            {
                const uint64_t ts = plat_us(); /* T9.19 (B): lo que tarda vglSwapBuffers (¿espera un búfer de pantalla?) */
                vglSwapBuffers(GL_FALSE);
                t1 = plat_us();
                sceKernelLockMutex(J.mtx_med, 1, NULL);
                med_poner(J.b_swap, &J.n_b_swap, (uint32_t)(t1 - ts));
                med_poner(J.b_fgl, &J.n_b_fgl, (uint32_t)(tb1 - tb0));
                if (tb2) med_poner(J.b_esc, &J.n_b_esc, (uint32_t)(tb2 - tb1));
                sceKernelUnlockMutex(J.mtx_med, 1);
            }
            if (!J.sin_glfinish) glFinish(); /* e6: la medida de la GPU (cota inferior) serializa CPU del render y GPU */
            t2 = plat_us();
            J.imagenes++;
            if (!J.t_primera) {
                J.t_primera = t2 - J.t0;
                app_reg("arranque: primera imagen del juego a %.2f s de main\n", (double)J.t_primera / 1e6);
                reg_volcar();
            }
            sceKernelLockMutex(J.mtx_med, 1, NULL);
            if (!J.sin_glfinish) med_poner(J.gpu, &J.n_gpu, (uint32_t)(t2 - t1));
            med_poner(J.ren, &J.n_ren, (uint32_t)(t2 - ahora));
            med_poner(J.cpu, &J.n_cpu, uc);
            med_poner(J.cput, &J.n_cput, ut);
            med_poner(J.tlib, &J.n_tlib, ul); /* T9.19 (A) */
            sceKernelUnlockMutex(J.mtx_med, 1);
            (void)t_ant_img;
            t_ant_img = t2;
        } else if (J.pausa && !J.fin) { /* el menú de B: la última imagen + el menú, a ≈ 60 Hz */
            presentar(1, -1);
            reponer();
            vglSwapBuffers(GL_FALSE);
            sceKernelDelayThread(12000);
        }
        if (plat_us() - t_lin >= J_LINEA_US) linea(plat_us(), &t_lin, &log_ant, &img_ant);
    }
    sceKernelSignalSema(J.s_lib, 1); /* que el trabajador no se quede esperando al salir */
    return 0;
}

/* ---------------------------------------------------------------- salir */
/* RKO (11/12/26 07:40) — T9.18b (A), e4: apagar en dos partes: parar los hilos y escribir (apagar_hilos) y salir (plat_salir). Un exit() del JUEGO
 * (SCON4_MAX_FRAMES → exit(4) en vi.c, el reinicio fallido exit(5), pad.c exit(2)…) no pasaba por aquí: el proceso moría con el render dentro de GXM
 * (la PSTV, lockstep de la entrega 3: «Ha crasheado», hilo scon4-render en SceGxm). Ahora on_exit(al_exit) hace apagar_hilos antes de que sigan
 * los atexit y la salida del proceso. */
static void apagar_hilos(int codigo) {
    char l[256];
    FILE* f;
    app_reg("salida: código %d tras %u frames lógicos y %u imágenes (%.1f s desde main)\n", codigo, J.logicos, J.imagenes,
            (double)(plat_us() - J.t0) / 1e6);
    J.fin = 1;
    sceKernelSignalSema(J.s_paq, 1);
    {
        const int rr = J.render_h >= 0 ? plat_hilo_esperar(J.render_h, NULL, 3000000) : 0;
        app_reg("  render parado: %d%s\n", rr, rr == 1 ? " (NO paró en 3 s: gxcola se queda sin cerrar; la salida del proceso lo para)" : "");
        /* T9.18b (A), A6: con el render vivo no se cierra gxcola (el trabajador podría estar esperando su «liberado») */
        if (J.cola_viva && rr != 1) gxcola_cerrar(&J.cola), J.cola_viva = 0;
    }
    app_reg("  gxcola: %u frames metidos, juntas implícitas %llu, reservas %llu, esperas %llu\n", J.metidos, (unsigned long long)J.cola.st.juntas_implicitas,
            (unsigned long long)J.cola.st.reservas, (unsigned long long)J.cola.st.esperas);
    if (J.ay_on) { /* RKO (11/12/26 12:22) — T9.19 (A): el ayudante (el trabajador ya está parado: gxcola cerrada) */
        J.ay_salir = 1;
        sceKernelSignalSema(J.s_ay_ir, 1);
        app_reg("  ayudante del trabajador: parado %d\n", plat_hilo_esperar(J.ay_h, NULL, 1000000));
    }
    if (J.x_on) { /* RKO (11/12/26 11:20) — T9.19 (A): el expansor de O1 */
        int rx;
        J.x_salir = 1;
        rx = plat_hilo_esperar(J.x_h, NULL, 1000000);
        app_reg("  O1 expansor: parado %d; %llu órdenes ejecutadas, NI distinto %u, sin memoria %u, cola llena %u, tiradas %u; comprobados %u frames "
                "(%u órdenes), DISTINTOS %u\n", rx, (unsigned long long)x_sal.ordenes, x_sal.ni_distinto, x_sal.sin_memoria, J.x_llena, J.x_tiradas,
                J.x_cmp_frames, J.x_cmp_ordenes, J.x_cmp_malos);
    }
    appb_cerrar();
    fflush(NULL);
    gunimpl_report();
    fflush(NULL);
    {
        char r[96];
        snprintf(r, sizeof r, "%s/registros/unimpl.tsv", plat_dir());
        if ((f = fopen(r, "r")) != NULL) {
            app_reg("UNIMPL (registros/unimpl.tsv):\n");
            while (fgets(l, sizeof l, f)) app_reg("  %s", l);
            fclose(f);
        } else {
            app_reg("UNIMPL: ninguno\n");
        }
    }
    app_reg("pila del host usada %u B (guarda %s)\n", gos_host_pila_usada(), gos_host_guarda_ok() ? "intacta" : "PISADA");
    app_reg("visor: imágenes con su instantánea %u, adelantadas %u, esperas %u (vencidas %u), sin perspectiva de gxgl %u; realloc fallidos %u\n", J.vis_bien,
            J.vis_adelantadas, J.vis_esperas, J.vis_esperas_vencidas, J.vis_sin_persp, J.err_realloc);
    { /* RKO (11/12/26 10:55) — T9.19 (A): lo que quede en el búfer de las líneas de 10 s (el encargo en curso, como mucho 1 s de espera) */
        int w = 0;
        while (__atomic_exchange_n(&g_es_ocupado, 1, __ATOMIC_SEQ_CST) && w++ < 100) sceKernelDelayThread(10000);
        g_es_lleno = (int)g_l10_i;
        linea_es();
    }
    if (J.f10s) fflush(J.f10s); /* (sin fclose: si el render no paró, aún podría escribir; R-A3: entonces este fflush y su l10 van a la vez sobre el mismo FILE —newlib
                                 * con su cerrojo si lo tiene; si no, como mucho una línea rota en app_10s.txt—; el proceso sale ya) */
    reg_volcar();
}
static void apagar(int codigo) {
    if (J.apagando++) return;
    apagar_hilos(codigo);
    plat_salir(codigo);
}
static void al_exit_host(void* a) {
    const int estado = *(const int*)a;
    if (J.apagando++) return; /* ya salía por apagar (plat_salir no pasa por exit) */
    app_reg("exit(%d) del juego (4 = tope de SCON4_MAX_FRAMES): paro los hilos antes de los atexit y la salida del proceso\n", estado);
    apagar_hilos(estado);
}
static void al_exit(int estado, void* a) {
    (void)a;
    gos_host_call(al_exit_host, &estado); /* (en la pila del host aunque exit venga de la corrutina del juego) */
}
void app_salir(int codigo) {
    if (J.render_tid && sceKernelGetThreadId() == J.render_tid) {
        J.salir = codigo + 1; /* el hilo del juego apaga en su próximo gancho */
        return;
    }
    apagar(codigo);
}
static void salir_host(void* a) { apagar(*(int*)a); }

/* ---------------------------------------------------------------- el juego: la copia al XFB, la c1, el frame lógico, el mando */
typedef struct Copia { const uint8_t* p; uint32_t n; } Copia;
/* RKO (11/12/26 06:42) — T9.18b (A): el visor en la copia k (hilo del juego, pila del host, antes de meterla en gxcola): espera a que el render haya pintado
 * la imagen k − 1 (si no, su instantánea sería ya la de la k: cajas un frame por delante), y vs_cierre con la cámara de gxgl */
static void visor_copia(void) {
    const uint64_t t0 = plat_us();
    GxMemView mem;
    if (J.k > 0 && J.vis_pintada < (int32_t)J.k - 1 && !J.sin_dibujo && J.vis_con_espera) {
        J.vis_esperas++;
        while (J.vis_pintada < (int32_t)J.k - 1 && !J.fin && !J.pausa) {
            if (plat_us() - t0 >= VIS_ESPERA_US) {
                J.vis_esperas_vencidas++;
                break;
            }
            sceKernelDelayThread(300);
        }
    }
    const uint64_t t1 = plat_us();
    mem.base = (const uint8_t*)GMEM_HOST_BASE, mem.size = J_MEM1;
    sceKernelLockMutex(J.mtx_vis, 1, NULL);
    memcpy(g_tr.es.persp, J.cam.persp, sizeof J.cam.persp);
    g_tr.es.n_persp = J.cam.n_persp, g_tr.es.persp_ult = J.cam.persp_ult;
    g_tr.es.ancho = J.cam.ancho, g_tr.es.ancho_k = J.cam.ancho_k;
    if (J.cam.n_persp == 0) J.vis_sin_persp++;
    vvv_cierre(&g_tr, &mem);
    J.vis_logico_img = rd32(J_LOGICO), J.vis_escena_img = (int32_t)rd32(J_ESCENA);
    J.vis_cierres = J.k + 1;
    if (!J.vis_con_espera) vs_anillo_guardar(J.k % VIS_ANILLO); /* T9.19 (A): lo que pinta la imagen k, a su hueco (lo pinta el render con ella) */
    J.vis_anillo_n[J.k % VIS_ANILLO] = J.vis_con_espera ? 0u : J.k + 1u;
    J.us_vis_espera += t1 - t0, J.us_vis_cierre += plat_us() - t1, J.n_vis_cierre++;
    sceKernelUnlockMutex(J.mtx_vis, 1);
}
/* RKO (11/12/26 11:20) — T9.19 (A): O1 EN EL 4.º NÚCLEO (J.x_*; contrato en port/src/gfx/gxmtx_exp.h). La cola es un anillo de X_N órdenes; el juego
 * las mete en __wrap_gxmtx_emitir (con gx_fifo en búfer) y el expansor las ejecuta en orden. El frame se cierra en la copia (copia_host): esperar
 * a que el expansor acabe las del frame, juntar y empezar el siguiente (x_base, x_primera). Cualquier vaciado de la FIFO (gxfifo_modo) pasa antes
 * por x_cerrar_frame(0).
 * RKO (11/12/26 11:49) — T9.19 (A): ARREGLO. gxmtx_exp_juntar (y el comprobar) leen las entradas del frame ENTERO en la copia, pero la cola solo
 * esperaba al expansor (x_done): un frame con más de X_N órdenes (4096; la vuelta 3 vio 4746-4770 en un especial de Ino) pisaba las primeras con
 * las últimas → matrices en otro sitio, polígonos estirados (c480_3) y «DISTINTOS» en todos los frames comprobados. Ahora X_N = 16384 (≈ 2,9 MiB;
 * 3,4 veces lo visto) y un frame que aun así no quepa (x_pub − x_base ≥ X_N) se marca (x_desborde): las órdenes siguen al expansor (sus
 * registros siguen exactos para el frame siguiente) pero el frame NO se pinta (se cuenta en x_desbordes). X_N, arriba (junto a J_VENTANA). */
static GxmtxExpEnt* x_anillo; /* (x_sal, arriba) */

void __real_gxmtx_emitir(GxmtxOrden* o);
static void x_llena_host(void* a) {
    (void)a;
    while (J.x_pub - __atomic_load_n(&J.x_done, __ATOMIC_ACQUIRE) >= X_N) sceKernelDelayThread(50);
}
/* la simulación (pobj3.c / displayfunc2.c, en la corrutina del juego): a la cola si el expansor va y la FIFO guarda; si no, lo de siempre */
void __wrap_gxmtx_emitir(GxmtxOrden* o);
void __wrap_gxmtx_emitir(GxmtxOrden* o) {
    uint32_t p, k, n;
    GxmtxExpEnt* e;
    if (!J.x_on || gx_fifo.modo != GXFIFO_BUFER) {
        __real_gxmtx_emitir(o);
        return;
    }
    p = J.x_pub;
    if (p - J.x_base >= X_N) J.x_desborde = 1; /* T9.19 (A) 11:49: esta entrada pisa una del mismo frame: el frame no se pinta */
    if (p - __atomic_load_n(&J.x_done, __ATOMIC_ACQUIRE) >= X_N) J.x_llena++, gos_host_call(x_llena_host, NULL);
    e = &x_anillo[p & (X_N - 1u)];
    o->ni = (u8)PPC_GET_NI();
    if (J.x_primera && ((fpscr_leer() ^ J.x_fpscr) & 0x07C00000u) != 0) J.x_fp_otro++; /* RKO (11/12/26 12:53) — T9.19 (A), R-2: una vez por frame */
    e->off = gx_fifo.len, e->primera = (uint32_t)J.x_primera, J.x_primera = 0;
    k = gxmtx_matrices(o) & 7u; /* solo lo que lee el ejecutor (como la pseudo-orden de gxfifo.c) */
    memcpy(&e->o, o, offsetof(GxmtxOrden, m));
    for (n = 0; n < 3; n++)
        if (k >> n & 1u) memcpy(e->o.m[n], o->m[n], sizeof o->m[n]);
    __atomic_store_n(&J.x_pub, p + 1u, __ATOMIC_RELEASE);
}
/* el hilo expansor (núcleo 3): ejecuta lo que haya; sin nada, duerme 50 µs */
static int x_hilo(void* a) {
    const int gen = (int)(intptr_t)a;
    uint32_t d = 0;
    fpscr_poner(J.x_fpscr);
    if (J.x_gen != gen) return 0; /* llegó tarde: ya hay otro */
    __atomic_store_n(&J.x_vivo, gen, __ATOMIC_RELEASE);
    for (;;) {
        const uint32_t pub = __atomic_load_n(&J.x_pub, __ATOMIC_ACQUIRE);
        if (d == pub) {
            if (J.x_salir || J.x_gen != gen) break;
            sceKernelDelayThread(50);
            continue;
        }
        while (d != pub) {
            gxmtx_exp_ejecutar(&x_sal, &x_anillo[d & (X_N - 1u)]);
            if ((++d & 15u) == 0) __atomic_store_n(&J.x_done, d, __ATOMIC_RELEASE);
        }
        __atomic_store_n(&J.x_done, d, __ATOMIC_RELEASE);
    }
    return 0;
}
/* (host) espera a que el expansor acabe todo lo metido; devuelve los µs */
static uint32_t x_esperar(void) {
    const uint64_t t0 = plat_us();
    if (!J.x_on) return 0;
    while (__atomic_load_n(&J.x_done, __ATOMIC_ACQUIRE) != J.x_pub) sceKernelDelayThread(20);
    return (uint32_t)(plat_us() - t0);
}
/* (host) cierra el frame de la cola: metido = sus órdenes fueron a la FIFO copiada; si no, se tiran */
static void x_cerrar_frame(int metido) {
    if (!J.x_on) return;
    if (!metido) J.x_tiradas += J.x_pub - J.x_base;
    J.x_base = J.x_pub, J.x_primera = 1, J.x_desborde = 0;
}
/* RKO (11/12/26 11:24) — T9.19 (A): pruebas/app_o1_comprobar.txt: (host, tras x_esperar) las órdenes del frame otra vez con el ejecutor de gxmtx.c (sus
 * registros: las secuencias escriben antes de leer, como en test_gxmtx_diferido) sobre una gx_fifo prestada y con el FPSCR del expansor; sus bytes,
 * orden a orden, frente a los del expansor */
static void x_comprobar_frame(void) {
    static uint8_t* tb;
    static uint32_t tcap;
    const GxFifo guarda = gx_fifo;
    const uint32_t fp = fpscr_leer(), k = J.x_pub - J.x_base;
    uint32_t j, x = 0, malas = 0;
    fpscr_poner(J.x_fpscr);
    gx_fifo.buf = tb, gx_fifo.cap = tcap, gx_fifo.len = 0, gx_fifo.modo = GXFIFO_BUFER, gx_fifo.gancho = NULL;
    for (j = 0; j < k; j++) {
        const GxmtxExpEnt* e = &x_anillo[(J.x_base + j) & (X_N - 1u)];
        const uint32_t l0 = gx_fifo.len;
        gxmtx_ejecutar(&e->o);
        if (gx_fifo.len - l0 != e->fin - x || memcmp(gx_fifo.buf + l0, x_sal.p + x, e->fin - x) != 0) malas++;
        x = e->fin;
    }
    tb = gx_fifo.buf, tcap = gx_fifo.cap;
    gx_fifo = guarda;
    fpscr_poner(fp);
    J.x_cmp_frames++, J.x_cmp_ordenes += k;
    if (malas) {
        if (J.x_cmp_malos++ == 0) J.x_cmp_primera = J.k;
    }
}
static void copia_host(void* a) {
    const Copia* c = (const Copia*)a;
    uint8_t* b;
    const uint32_t i = J.k & 1u;
    GxColaFrame cf;
    const uint64_t tz = plat_us();
    uint32_t need = c->n, xesp = 0;
    if (J.x_on) { /* T9.19 (A): las órdenes del frame, todas ejecutadas (lo que falte del expansor) */
        xesp = x_esperar();
        need += x_sal.len;
    }
    if (!J.cola_viva || c->n == 0 || J.sin_dibujo || J.fifo_descartar_puesto) {
        x_cerrar_frame(0);
        return;
    }
    if (J.saltar_copia) { /* T9.19 (A): la 1.ª copia tras volver de «descartar» lleva la FIFO a medias (desde el frame_host): fuera */
        J.saltar_copia = 0;
        x_cerrar_frame(0);
        return;
    }
    if (J.x_on && J.x_desborde) { /* T9.19 (A) 11:49: más de X_N órdenes en el frame (la cola pisó entradas suyas): no se pinta */
        J.x_desbordes++;
        x_cerrar_frame(0);
        return;
    }
    if (J.fifo_cap[i] < need) { /* el búfer i no lo lee nadie: el frame k − 2 ya se juntó al meter el k − 1 */
        const uint32_t cap = need + need / 4u + 4096u;
        uint8_t* nb = (uint8_t*)realloc(J.fifo[i], cap);
        if (nb == NULL) { /* T9.18b (A), A4: se cuenta (y se dice la primera vez) */
            if (J.err_realloc++ == 0) app_reg("realloc de la FIFO (%u bytes) FALLA en la copia %u: el frame no se pinta\n", cap, J.k);
            x_cerrar_frame(0);
            return;
        }
        J.fifo[i] = nb, J.fifo_cap[i] = cap;
    }
    b = J.fifo[i];
    if (J.vis_on) { /* T9.18b (A), R-A2: la zona «copia de la FIFO» sin el visor (su espera y su vs_cierre van en la línea del visor) */
        const uint64_t tv = plat_us();
        visor_copia();
        J.us_copia -= plat_us() - tv;
    }
    if (J.x_on) { /* T9.19 (A): la FIFO cruda + las expansiones, cada una en su sitio (= la de O1 inmediato, byte a byte) */
        const uint32_t k = J.x_pub - J.x_base;
        if (J.x_comprobar && k > 0) x_comprobar_frame();
        cf.len = gxmtx_exp_juntar(b, c->p, c->n, &x_sal, x_anillo, X_N - 1u, J.x_base, k);
        sceKernelLockMutex(J.mtx_med, 1, NULL);
        med_poner(J.xo, &J.n_xo, k * 1000u); /* ×1000: pcts da miles */
        med_poner(J.xe, &J.n_xe, xesp);
        sceKernelUnlockMutex(J.mtx_med, 1);
        x_cerrar_frame(1);
    } else {
        memcpy(b, c->p, c->n); /* contrato 3: el juego escribe la FIFO siguiente mientras el trabajador lee esta */
        cf.len = c->n;
    }
    cf.n = J.k, cf.fifo = b, cf.extra = NULL;
    J.us_copia += plat_us() - tz;
    {
        const uint64_t te = plat_us();
        gxcola_meter(&J.cola, &cf);
        J.us_espera += plat_us() - te;
    }
    J.k++, J.metidos++;
}
static void diag(uint32_t frame, int inicio, const uint8_t* p, uint32_t n, char* extra, size_t cap) {
    static Copia c; /* estática: diag corre en la corrutina del juego */
    (void)frame, (void)inicio, (void)extra, (void)cap;
    c.p = p, c.n = n;
    gos_host_call(copia_host, &c);
}

/* la barrera c1: al salir del dibujo (fn_80011884), antes de la lógica (gxcola.h, M1) */
void __real_fn_80011884(void);
void __wrap_fn_80011884(void);
/* RKO (11/12/26 10:52) — T9.19 (A): las fases (J.fd…): a la entrada del dibujo, la lógica anterior (desde la salida de la c1); a la salida, el dibujo y la
 * espera de la c1 */
static void d_entrada_host(void* a) {
    (void)a;
    J.d_t0 = plat_us(), J.d_c0 = cpu_hilo(0);
    if (J.post_t && !J.pausa) {
        sceKernelLockMutex(J.mtx_med, 1, NULL);
        med_poner(J.fl, &J.n_fl, (uint32_t)(J.d_c0 - J.post_c));
        med_poner(J.flw, &J.n_flw, (uint32_t)(J.d_t0 - J.post_t - J.us_pausa_fase));
        sceKernelUnlockMutex(J.mtx_med, 1);
    }
    J.us_pausa_fase = 0;
}
static void juntar_host(void* a) {
    const uint64_t t = plat_us(), c = cpu_hilo(0);
    uint64_t te = t;
    (void)a;
    if (J.cola_viva && !J.c1_relajada) { /* T9.19 (A) 11:31: con app_c1_relajada.txt no se junta aquí (lo hace el meter siguiente) */
        gxcola_juntar(&J.cola);
        te = plat_us();
        J.us_espera += te - t;
    }
    if (J.d_t0) {
        sceKernelLockMutex(J.mtx_med, 1, NULL);
        med_poner(J.fd, &J.n_fd, (uint32_t)(c - J.d_c0));
        med_poner(J.fdw, &J.n_fdw, (uint32_t)(t - J.d_t0));
        med_poner(J.fc1, &J.n_fc1, (uint32_t)(te - t));
        sceKernelUnlockMutex(J.mtx_med, 1);
    }
    J.post_t = plat_us(), J.post_c = cpu_hilo(0);
}
void __wrap_fn_80011884(void) {
    gos_host_call(d_entrada_host, NULL); /* T9.19 (A) */
    __real_fn_80011884();
    gos_host_call(juntar_host, NULL);
}

/* el frame lógico, antes de consumir la fila del mando: la barrera de reserva (contrato 1) y el tiempo de simulación */
static void frame_host(void* a) {
    uint64_t t;
    (void)a;
    const uint64_t te = plat_us();
    /* RKO (11/12/26 11:51) — T9.19 (A): con app_c1_relajada.txt tampoco la reserva (la vuelta 3 lo enseñó: la espera solo se movía de la c1 a aquí,
     * al principio de la misma lógica); queda la junta implícita del meter siguiente (cola de uno). Solo diagnóstico, como la c1 relajada */
    if (J.cola_viva && !J.c1_relajada) {
        if (gxcola_pendiente(&J.cola)) J.reservas_pend++;
        gxcola_reserva(&J.cola);
    }
    t = plat_us();
    J.us_espera += t - te;
    const uint64_t cj = cpu_hilo(0);
    if (J.t_sim_ant) {
        const uint64_t pared = t - J.t_sim_ant - J.us_pausa;
        sceKernelLockMutex(J.mtx_med, 1, NULL);
        med_poner(J.par, &J.n_par, (uint32_t)pared);
        med_poner(J.sim, &J.n_sim, (uint32_t)(pared > J.us_espera ? pared - J.us_espera : 0u));
        med_poner(J.cpuj, &J.n_cpuj, (uint32_t)(cj - J.cpu_ant));
        med_poner(J.zpad, &J.n_zpad, (uint32_t)J.us_pad);
        med_poner(J.zcop, &J.n_zcop, (uint32_t)J.us_copia);
        med_poner(J.zesp, &J.n_zesp, (uint32_t)J.us_espera);
        med_poner(J.ztic, &J.n_ztic, J.us_tic_f); /* T9.19 (A) 11:29: los tics de MusyX del frame */
        med_poner(J.ztc, &J.n_ztc, J.cpu_tic_f);
        sceKernelUnlockMutex(J.mtx_med, 1);
    }
    J.us_tic_f = J.cpu_tic_f = 0;
    J.t_sim_ant = t, J.us_pausa = 0, J.us_espera = 0, J.us_pad = 0, J.us_copia = 0, J.cpu_ant = cj;
    if (J.fifo_descartar != J.fifo_descartar_puesto) { /* RKO (11/12/26 10:52) — T9.19 (A): el diagnóstico app_fifo_descartar.txt, aquí (hilo del juego, entre frames) */
        J.fifo_descartar_puesto = J.fifo_descartar;
        x_esperar(), x_cerrar_frame(0); /* T9.19 (A) 11:20: gxfifo_modo vacía la FIFO: la cola del expansor, también */
        gxfifo_modo(J.fifo_descartar_puesto ? GXFIFO_DESCARTAR : GXFIFO_BUFER, NULL);
        if (!J.fifo_descartar_puesto) J.saltar_copia = 1;
        app_reg("DIAGNÓSTICO: la FIFO pasa a «%s» en el frame lógico %u\n", J.fifo_descartar_puesto ? "descartar" : "búfer", J.logicos);
    }
    { /* RKO (11/12/26 11:09) — T9.19 (A): O1 diferido solo mientras la FIFO descarta (al volver al búfer, inmediato en el mismo límite de frame) */
        const int o1 = J.fifo_descartar_puesto && J.o1_diferido;
        if (o1 != J.o1_puesto) {
            J.o1_puesto = o1;
            gxmtx_fijar_modo(o1 ? GXMTX_MODO_DIFERIDO : GXMTX_MODO_INMEDIATO);
            app_reg("DIAGNÓSTICO: O1 pasa a «%s» en el frame lógico %u\n", o1 ? "diferido" : "inmediato", J.logicos);
        }
    }
    if (++J.logicos % 60u == 0) sceKernelPowerTick(SCE_KERNEL_POWER_TICK_DEFAULT);
    if (J.salir) apagar(J.salir - 1);
}
static void hook_frame(void) { gos_host_call(frame_host, NULL); }
/* RKO (11/12/26 11:29) — T9.19 (A): el tic de MusyX (os/sonido.h: solo mide; en el hilo del juego) */
static void tic_gancho(int fin) {
    if (!fin) {
        J.tic_t0 = plat_us(), J.tic_c0 = cpu_hilo(0);
    } else if (J.tic_t0) {
        J.us_tic_f += (uint32_t)(plat_us() - J.tic_t0), J.cpu_tic_f += (uint32_t)(cpu_hilo(0) - J.tic_c0);
        J.tic_t0 = 0;
    }
}

/* tras consumir la fila: el menú de B deja el juego quieto aquí (el render en pausa) */
static void despues_host(void* a) {
    (void)a;
    if (appb_menu_abierto() && !J.salir) {
        const uint64_t t0 = plat_us();
        J.pausa = 1;
        while (appb_menu_abierto() && !J.salir) {
            sceKernelPowerTick(SCE_KERNEL_POWER_TICK_DEFAULT);
            sceKernelDelayThread(16000);
        }
        J.pausa = 0;
        J.us_pausa += plat_us() - t0, J.t_pausa_total += plat_us() - t0;
        J.us_pausa_fase += plat_us() - t0; /* T9.19 (A) */
    }
    /* RKO (11/12/26 06:42) — T9.18b (A): el visor sigue a la opción (pestaña Visor: la capa de cajas) y, encendido, avanza su panel (vp_logico: la ventaja) */
    J.vis_on = (eo_opciones()->capas & VISOR_CAPA_CAJAS) != 0;
    if (J.vis_on) {
        const uint64_t tv = plat_us();
        sceKernelLockMutex(J.mtx_vis, 1, NULL);
        vvv_logico();
        J.us_vis_logico += plat_us() - tv, J.n_vis_logico++;
        sceKernelUnlockMutex(J.mtx_vis, 1);
    }
    if (J.salir) apagar(J.salir - 1);
}
static void hook_despues(void) { gos_host_call(despues_host, NULL); }

/* el lector de la fuente «vivo» (vita_mandos.h): sceCtrl (Ext2 según vm_ext2) | el táctil trasero → appb_mando → vm_pad (lo hace vita_mandos) */
static void leer_host(void* a) {
    SceCtrlData c;
    const uint64_t ahora = plat_us();
    uint32_t b;
    (void)a;
    memset(&c, 0, sizeof c);
    if (vm_ext2()) sceCtrlPeekBufferPositiveExt2(0, &c, 1);
    else sceCtrlPeekBufferPositive(0, &c, 1);
    b = c.buttons | vm_trasero_leer() | __atomic_exchange_n(&J.pulsados, 0u, __ATOMIC_SEQ_CST); /* e2: + lo pulsado entre filas */
    J.lx = c.lx, J.ly = c.ly, J.rx = c.rx, J.ry = c.ry;
    if (!J.lx && !J.ly && !J.rx && !J.ry) J.lx = J.ly = J.rx = J.ry = 128; /* sin modo analógico: centro (vm_estado_de_ctrl) */
    J.al_juego = appb_mando(b, J.lx, J.ly, ahora);
    /* Select+Start mantenidos 2 s: salir (con el menú de B no llegan juntos) */
    if ((J.al_juego & (SCE_CTRL_SELECT | SCE_CTRL_START)) == (SCE_CTRL_SELECT | SCE_CTRL_START)) {
        if (!J.t_ss) J.t_ss = ahora;
        else if (ahora - J.t_ss >= J_SALIR_US) {
            static int cero = 0;
            app_reg("Select+Start mantenidos 2 s en el frame lógico %u: salir\n", J.logicos);
            salir_host(&cero);
        }
    } else {
        J.t_ss = 0;
    }
}
static void lector(uint32_t* botones, uint8_t* lx, uint8_t* ly, uint8_t* rx, uint8_t* ry) {
    const uint64_t tz = plat_us();
    gos_host_call(leer_host, NULL);
    J.us_pad += plat_us() - tz;
    *botones = J.al_juego, *lx = J.lx, *ly = J.ly, *rx = J.rx, *ry = J.ry;
}

/* gxgl en el hilo del juego, tras appb_preparar (B: appb_imagen_tam con las opciones del .ini) y antes del render: EFB 960×544 16:9 (el aspecto de la
 * pantalla), ss = 1, copias del EFB y XFB, caché GXP en ux0:data/scon4/gxp (como el banco) */
static void gxgl_preparar(void) {
    static char gxp[64];
    GxGlCfg cfg;
    VoImagen im;
    int rc, de_b;
    const uint64_t t1 = plat_us();
    snprintf(gxp, sizeof gxp, "%s/gxp", plat_dir());
    plat_mkdir(gxp);
    gxgl_vita_gxp_dir = gxp;
    memset(&gxgl_vita, 0, sizeof gxgl_vita);
    gxgl_vita_modo = 1, gxgl_vita_bc1 = 2;
    gxgl_aparte = existe_prueba("app_gpu_aparte.txt"); /* RKO (11/12/26 12:40) — T9.19 (B2): las pasadas aparte (gxgl.h); 13:34: de serie NO (no ganan) */
    gxgl_vbo_frame = existe_prueba("app_gpu_vbo_frame.txt"); /* RKO (11/12/26 13:34) — T9.19 (B2): el VBO por frame (gxgl.h) */
    { /* RKO (11/12/26 11:01) — T9.19 (B): DIAGNÓSTICO pruebas/app_gpu_shark.txt «OPT FASTMATH FASTPRECISION FASTINT» (p. ej. «3 1 1 1»): los sombreadores de gxgl
       * con esas opciones del compilador de vitaGL (otra clave de la caché GXP: la 1.ª vez se compilan todos, con tirones; la 2.ª, de la caché) */
        char rs[96];
        FILE* f;
        int o[4];
        snprintf(rs, sizeof rs, "%s/pruebas/app_gpu_shark.txt", plat_dir());
        if ((f = fopen(rs, "r")) != NULL) {
            if (fscanf(f, "%d %d %d %d", &o[0], &o[1], &o[2], &o[3]) == 4 && o[0] >= 0 && o[0] <= 4) {
                memcpy(gxgl_vita_shark, o, sizeof o);
                vglSetupRuntimeShaderCompiler((shark_opt)o[0], o[1], o[2], o[3]);
                app_reg("DIAGNÓSTICO (B): pruebas/app_gpu_shark.txt → compilador de vitaGL opt %d fastmath %d fastprecision %d fastint %d\n", o[0], o[1], o[2], o[3]);
            } else {
                app_reg("DIAGNÓSTICO (B): pruebas/app_gpu_shark.txt sin 4 números válidos: se ignora\n");
            }
            fclose(f);
        }
        /* RKO (11/12/26 11:21) — T9.19 (B): DIAGNÓSTICO pruebas/app_gpu_bc1.txt «N»: gxgl_vita_bc1 = N (gxgl.h; p. ej. 10 = las BC1 de lado ≥ 64 comprimidas con sus mips) */
        snprintf(rs, sizeof rs, "%s/pruebas/app_gpu_bc1.txt", plat_dir());
        if ((f = fopen(rs, "r")) != NULL) {
            if (fscanf(f, "%d", &o[0]) == 1 && o[0] >= 0 && o[0] <= 15) {
                gxgl_vita_bc1 = (unsigned)o[0];
                app_reg("DIAGNÓSTICO (B): pruebas/app_gpu_bc1.txt → gxgl_vita_bc1 = %d\n", o[0]);
            }
            fclose(f);
        }
        /* RKO (11/12/26 11:21) — T9.19 (B): DIAGNÓSTICO pruebas/app_gpu_sin_descarte.txt: sin el discard de los sombreadores cuya comparación de alfa pasa siempre
         * (gxsomb_descarte_trivial = 0; otro texto → otra caché GXP: la 1.ª vez compila) */
        if (existe_prueba("app_gpu_sin_descarte.txt")) {
            gxsomb_descarte_trivial = 0, J.b_sindesc = 1; /* T9.19 (B): J.b_sindesc, para que linea no lo apague antes de mirar el fichero */
            app_reg("DIAGNÓSTICO (B): pruebas/app_gpu_sin_descarte.txt → gxsomb_descarte_trivial = 0\n");
        }
        /* RKO (11/12/26 11:21) — T9.19 (B): DIAGNÓSTICO pruebas/app_gpu_somb_rapido.txt: sombreadores aproximados (gxsomb_rapido = 1; sin los redondeos de 8 bits;
         * otra caché GXP: la 1.ª vez compila) */
        if (existe_prueba("app_gpu_somb_rapido.txt")) {
            gxsomb_rapido = 1, J.b_rap = 1; /* T9.19 (B): J.b_rap, ídem */
            app_reg("DIAGNÓSTICO (B): pruebas/app_gpu_somb_rapido.txt → gxsomb_rapido = 1 (sombreadores aproximados)\n");
        }
        /* RKO (11/12/26 11:37) — T9.19 (B): DIAGNÓSTICO pruebas/app_gpu_z16.txt: la Z del EFB de 16 bits (gxgl_vita_z16; al crear el EFB, también al cambiar de resolución) */
        if (existe_prueba("app_gpu_z16.txt")) {
            gxgl_vita_z16 = 1;
            app_reg("DIAGNÓSTICO (B): pruebas/app_gpu_z16.txt → gxgl_vita_z16 = 1 (Z del EFB de 16 bits)\n");
        }
    }
    memset(&im, 0, sizeof im);
    de_b = appb_imagen_tam(&im) == 1;
    if (!de_b) {
        gxgl_tam(544.0f / 480.0f, 960.0f / 544.0f, &im.ancho, &im.alto);
        im.esc_x = (float)im.ancho / (float)GXGL_LOG_ANCHO, im.esc_y = (float)im.alto / (float)GXGL_LOG_ALTO;
        im.ancho169 = 1, im.ss = 1, im.marcador = 0;
        im.k169 = (float)((640.0 / 480.0) * (double)im.alto / (double)im.ancho);
    }
    J.efb_w = im.ancho, J.efb_h = im.alto, J.k169 = im.k169;
    memset(&cfg, 0, sizeof cfg);
    cfg.ancho = im.ancho, cfg.alto = im.alto, cfg.esc_x = im.esc_x, cfg.esc_y = im.esc_y;
    cfg.ancho169 = (uint8_t)im.ancho169, cfg.ss = (uint8_t)im.ss, cfg.copias = 1, cfg.xfb = 1;
    cfg.pal_peq = GXGL_PALETA_PEQ, cfg.memo = 2, cfg.volcar_lote = -1;
    gxestado_iniciar(&J.es);
    gxestado_ancho(&J.es, im.ancho169, im.ancho169 ? im.k169 : 0.0f);
    gxestado_marcador(&J.es, im.marcador);
    rc = gxgl_iniciar(&J.g, &cfg, &J.es);
    if (rc != 0) {
        app_reg("gxgl_iniciar: %d %s\n", rc, J.g.error_txt);
        reg_volcar();
        plat_salir(1);
    }
    rc = gxgl_vita_preparar_copias(&J.g, 0);
    app_reg("gxgl: EFB %ux%u %s ss %d (%s), copias y XFB; preparar_copias %d; %.1f ms\n", im.ancho, im.alto, im.ancho169 ? "16:9" : "4:3", (int)J.g.cfg.ss,
            de_b ? "de las opciones de B" : "lo de A", rc, (double)(plat_us() - t1) / 1000.0);
}

/* ---------------------------------------------------------------- el hilo del juego (núcleo 0) */
static void run_game(void) { guest_main(); }

static int hilo_juego(int argc, char** argv) {
    char msg[240], ruta[128];
    int r;
    uint32_t fp_juego;
    (void)argc, (void)argv;
    r = sceKernelChangeThreadCpuAffinityMask(sceKernelGetThreadId(), 0x10000); /* núcleo 0 */
    app_reg("hilo del juego: núcleo 0 → 0x%08X; trampolín %d\n", (unsigned)r, plat_pila_hilo_init());
    {
        void *pilas, *zona;
        unsigned zona_n;
        r = plat_pilas_juego(&pilas, &zona, &zona_n, msg, sizeof msg);
        if (r == 0 && pilas) r = gmem_fijar_pilas(pilas);
        if (r == 0 && zona) coro_fijar_zona_host(zona, zona_n);
        app_reg("%s%s\n", msg, r ? " → FALLO" : "");
        if (r == 0) {
            r = gos_host_preparar(msg, sizeof msg);
            app_reg("%s%s\n", msg, r ? " → FALLO" : "");
        }
        if (r != 0) {
            reg_volcar();
            plat_salir(1);
        }
    }
    appb_antes_de_boot();
    {
        FILE* f;
        snprintf(ruta, sizeof ruta, "%s/pruebas/app_sin_dibujo.txt", plat_dir());
        if ((f = fopen(ruta, "r")) != NULL) {
            fclose(f);
            J.sin_dibujo = 1;
            app_reg("DIAGNÓSTICO: existe %s → el juego corre SIN DIBUJAR (no mete frames en gxcola; la pantalla se queda en negro/congelada)\n", ruta);
        }
    }
    /* el entorno (como banco.c, sin env.txt: ux0:data/scon4/env.txt es del banco) */
    setenv("SCON4_UNIMPL", "tolerant", 1);
    setenv("SCON4_UNIMPL_MAX_CALLS", "100000000", 1);
    snprintf(ruta, sizeof ruta, "%s/registros/unimpl.tsv", plat_dir());
    remove(ruta);
    setenv("SCON4_UNIMPL_REPORT", ruta, 1);
    setenv("SCON4_PAD_LIVE", "1", 1);
    unsetenv("SCON4_PAD_REPLAY"), unsetenv("SCON4_PAD_LOG"), unsetenv("SCON4_MAX_FRAMES");
    setenv("SCON4_GXFIFO", "bufer", 1);
    unsetenv("SCON4_GXFIFO_LIMITE");
    if (appl_activo()) { /* T9.18b (A): el lockstep de C (pruebas/app_lockstep.txt): su entorno (la grabación en vez del mando vivo) */
        char r2[96], l[256];
        FILE* f;
        snprintf(r2, sizeof r2, "%s/registros/lockstep_entorno.txt", plat_dir());
        f = fopen(r2, "w+");
        appl_entorno(f);
        if (f) {
            fflush(f);
            rewind(f);
            while (fgets(l, sizeof l, f)) app_reg("%s", l);
            fclose(f);
        }
        app_reg("LOCKSTEP (pruebas/app_lockstep.txt): sin mando vivo, sin menú, sin .ini ni tarjeta\n");
    }
    snprintf(g_ruta10s, sizeof g_ruta10s, "%s/registros/app_10s.txt", plat_dir()); /* T9.18b (A), A2 */
    J.f10s = fopen(g_ruta10s, "w");
    app_reg("las líneas de ~10 s van a %s%s\n", g_ruta10s, J.f10s ? "" : " (NO se pudo abrir: van aquí, hasta el 80 %% del registro)");
    snprintf(ruta, sizeof ruta, "%s/registros/juego.log", plat_dir());
    freopen(ruta, "w", stderr);
    freopen(ruta, "a", stdout);
    setvbuf(stderr, NULL, _IOLBF, 0);
    app_reg("CPU %d MHz (pedidos 444, como el banco)\n", plat_cpu_mhz(444));
    { /* RKO (10/12/26 17:00) — T9.18a (A), e6: DECISIÓN DEL USUARIO (orq 17:25): GPU 222 y XBAR 166 MHz por defecto; pruebas/app_relojes_serie.txt = no tocarlos */
        FILE* f;
        snprintf(ruta, sizeof ruta, "%s/pruebas/app_relojes_serie.txt", plat_dir());
        if ((f = fopen(ruta, "r")) != NULL) {
            fclose(f);
            app_reg("relojes: existe %s → GPU y XBAR los de serie (no los toco)\n", ruta);
        } else {
            const int rg = scePowerSetGpuClockFrequency(222), rx = scePowerSetGpuXbarClockFrequency(166);
            app_reg("relojes: pedidos GPU 222 (0x%08X) y XBAR 166 MHz (0x%08X) (decisión del usuario)\n", (unsigned)rg, (unsigned)rx);
        }
    }
    {
        char rl[96];
        relojes(rl, sizeof rl);
        app_reg("%s (e4: también en cada línea de 10 s)\n", rl);
    }
    /* el FPSCR como el banco (fp_preparar): DN = 0 (la Vita nace con DN = 1); el FZ lo pone PPC_SET_NI(1) */
    fpscr_poner(fpscr_leer() & ~(1u << 25));
    fp_juego = fpscr_leer();
    if (gxfifo_entorno() != 0 || gxfifo_diag_anadir(diag) != 0) {
        app_reg("gxfifo: no se pudo poner el modo búfer o el diagnóstico\n");
        reg_volcar();
        plat_salir(1);
    }
    { /* RKO (11/12/26 08:01) — T9.18b (A), e4: LOS STICKS (Vita de mano, entrega 3: ni el izquierdo ni el derecho llegaban). Se leen con
       * sceCtrlPeekBufferPositiveExt2 (Ext2 siempre, T9.16b) y las funciones Ext tienen SU modo de muestreo (sceCtrlSetSamplingModeExt), aparte del de
       * sceCtrlSetSamplingMode, que es el único que se ponía (ANALOG, en mv_iniciar): con el Ext en digital los ejes salen a 0/centro. Los dos, aquí,
       * en ANALOG_WIDE (el de mv_iniciar lo vuelve a ANALOG para las funciones sin Ext: da igual, se lee con Ext2) */
        const int m1 = sceCtrlSetSamplingMode(SCE_CTRL_MODE_ANALOG_WIDE), m2 = sceCtrlSetSamplingModeExt(SCE_CTRL_MODE_ANALOG_WIDE);
        app_reg("mando: sceCtrlSetSamplingMode(ANALOG_WIDE) → antes 0x%08X; sceCtrlSetSamplingModeExt(ANALOG_WIDE) → antes 0x%08X\n", (unsigned)m1, (unsigned)m2);
    }
    if (!appl_activo()) vm_vivo_registrar(lector); /* T9.18b (A): con el lockstep de C, la grabación */
    gos_visor_frame = hook_frame;
    gos_visor_despues = hook_despues;
    if (gos_musyx_tic_gancho == NULL) gos_musyx_tic_gancho = tic_gancho; /* T9.19 (A) 11:29 */
    if (gmem_init() != 0) {
        app_reg("gmem_init falló\n");
        reg_volcar();
        plat_salir(1);
    }
    {
        BootState bs;
        const uint64_t tb = plat_us();
        if (boot_from_iso(J.iso, &bs) != 0 || gos_dvd_mount(J.iso) != 0) {
            app_reg("no se puede arrancar %s\n", J.iso);
            reg_volcar();
            plat_salir(1);
        }
        app_reg("boot_from_iso + gos_dvd_mount de %s: %.1f ms\n", J.iso, (double)(plat_us() - tb) / 1000.0);
    }
    {
        /* B: el sonido, la tarjeta, las opciones y los mandos; lo que escriba, al registro */
        char r2[96], l[256];
        FILE* f;
        snprintf(r2, sizeof r2, "%s/registros/preparar.txt", plat_dir());
        f = fopen(r2, "w+");
        r = appb_preparar(J.iso, f);
        if (f) {
            fflush(f);
            rewind(f);
            while (fgets(l, sizeof l, f)) app_reg("%s", l);
            fclose(f);
        }
        app_reg("appb_preparar: %d\n", r);
    }
    gxgl_preparar();
    /* la tubería: semáforos, render (núcleo 2) y trabajador (núcleo 1, con el FPSCR del render como el banco hilos=3) */
    J.s_paq = sceKernelCreateSema("scon4-paq", 0, 0, 1, NULL);
    J.s_lib = sceKernelCreateSema("scon4-lib", 0, 1, 1, NULL);
    J.render_h = plat_hilo_crear("scon4-render", render_hilo, NULL, 1u << 20, 1u << 2, 0);
    {
        GxColaCfg cc;
        memset(&cc, 0, sizeof cc);
        cc.trabajo = trabajo, cc.ud = NULL, cc.nucleo = 1, cc.pila = 1u << 20, cc.reloj = plat_us;
        J.serie = existe_prueba("app_gxcola_serie.txt"); /* RKO (11/12/26 10:55) — T9.19 (A): DIAGNÓSTICO: gxcola sin hilo (el trabajo en el hilo del juego, en meter) */
        cc.serie = J.serie;
        if (J.serie) app_reg("DIAGNÓSTICO: existe pruebas/app_gxcola_serie.txt → gxcola EN SERIE (gxgl_frame_cpu en el hilo del juego, en cada copia)\n");
        fpscr_poner(J.fpscr_render);
        J.cola_viva = gxcola_iniciar(&J.cola, &cc) == 0;
        fpscr_poner(fp_juego);
    }
    app_reg("tubería: semáforos 0x%08X 0x%08X, render 0x%08X (núcleo 2), gxcola %s (núcleo 1); FPSCR del juego 0x%08X, del render/gxcola 0x%08X\n",
            (unsigned)J.s_paq, (unsigned)J.s_lib, (unsigned)J.render_h, J.cola_viva ? "en marcha" : "NO", (unsigned)fp_juego, (unsigned)J.fpscr_render);
    { /* RKO (11/12/26 11:20) — T9.19 (A): O1 EN EL 4.º NÚCLEO: el expansor en el núcleo 3 (CapUnlocker); si no arranca en 300 ms, en cualquiera; si
       * tampoco, O1 inmediato como en T9.18b. pruebas/app_o1_inmediato.txt (al arrancar) lo apaga */
        if (existe_prueba("app_o1_inmediato.txt")) {
            app_reg("DIAGNÓSTICO: existe pruebas/app_o1_inmediato.txt → O1 INMEDIATO en el hilo del juego (como en T9.18b; sin expansor)\n");
        } else if ((x_anillo = (GxmtxExpEnt*)memalign(64, X_N * sizeof *x_anillo)) == NULL) {
            app_reg("O1: sin memoria para la cola del expansor (%u KiB): O1 inmediato\n", (unsigned)(X_N * sizeof *x_anillo / 1024u));
        } else {
            static const unsigned nucleos[2] = {1u << 3, 0u};
            int g;
            J.x_fpscr = fp_juego | (1u << 24); /* el FZ del NI = 1 (PPC_SET_NI(1) antes de arrancar el juego) */
            J.x_primera = 1;
            for (g = 1; g <= 2 && !J.x_on; g++) {
                int espera;
                J.x_gen = g;
                J.x_h = plat_hilo_crear(g == 1 ? "scon4-o1" : "scon4-o1-libre", x_hilo, (void*)(intptr_t)g, 64u << 10, nucleos[g - 1], 0);
                for (espera = 0; J.x_h >= 0 && espera < 300 && __atomic_load_n(&J.x_vivo, __ATOMIC_ACQUIRE) != g; espera++) sceKernelDelayThread(1000);
                J.x_on = J.x_h >= 0 && __atomic_load_n(&J.x_vivo, __ATOMIC_ACQUIRE) == g;
                J.x_nucleo = g == 1 ? 3 : -1;
                app_reg("O1 en el 4.º núcleo: hilo %s 0x%08X, %s\n", g == 1 ? "en el núcleo 3" : "en cualquier núcleo", (unsigned)J.x_h,
                        J.x_on ? "en marcha" : "NO arranca");
            }
            if (!J.x_on) J.x_gen = 0;
            app_reg("O1: %s (cola de %u órdenes, %u KiB; FPSCR del expansor 0x%08X)\n", J.x_on ? "EXPANSOR en marcha (O1 fuera del hilo del juego)" : "inmediato",
                    X_N, (unsigned)(X_N * sizeof *x_anillo / 1024u), (unsigned)J.x_fpscr);
        }
    }
    { /* RKO (11/12/26 12:22) — T9.19 (A): EL AYUDANTE del trabajador en el núcleo 3 (con el expansor; un punto más de prioridad: corre ≈ 9 ms por frame
       * mientras el dibujo, que no es el cuello). Si no se puede crear, el barrido va en serie como antes */
        J.s_ay_ir = sceKernelCreateSema("scon4-ay-ir", 0, 0, 1, NULL);
        J.s_ay_hecho = sceKernelCreateSema("scon4-ay-hecho", 0, 0, 1, NULL);
        J.ay_h = J.s_ay_ir >= 0 && J.s_ay_hecho >= 0 ? plat_hilo_crear("scon4-ayudante", ay_hilo, NULL, 32u << 10, 1u << 3, 0x10000100 - 1) : -1;
        J.ay_on = J.ay_h >= 0;
        app_reg("ayudante del trabajador (T9.19): %s (hilo 0x%08X, núcleo 3, prioridad 0x10000100 − 1; semáforos 0x%08X 0x%08X)\n",
                J.ay_on ? "en marcha: el barrido de gxpaq a la vez que la validación de gxtex" : "NO: el barrido en serie", (unsigned)J.ay_h,
                (unsigned)J.s_ay_ir, (unsigned)J.s_ay_hecho);
    }
    on_exit(al_exit, NULL); /* T9.18b (A), e4: un exit() del juego para antes el render y gxcola (arriba, apagar_hilos) */
    app_reg("arranque: el juego empieza a %.2f s de main\n", (double)(plat_us() - J.t0) / 1e6);
    reg_volcar();
    if (J.s_paq < 0 || J.s_lib < 0 || J.render_h < 0 || !J.cola_viva) {
        app_reg("la tubería no se pudo montar: salgo\n");
        apagar(1);
    }
    for (;;) {
        PPC_SET_NI(1); /* OSInit activa el modo no IEEE (ADR 004) */
        gos_init(DV_ADDR_DefaultThread_80244BD0);
        gos_set_busy_ticks(1024);
        gos_run_main(run_game);
        if (!gos_reinicio_pedido()) break;
        app_reg("reinicio del juego (OSResetSystem) en el frame lógico %u\n", J.logicos);
        if (scon4_reinicio(J.iso) != 0) {
            app_reg("scon4_reinicio falló\n");
            break;
        }
    }
    app_reg("el main del juego terminó\n");
    apagar(0);
    return 0;
}

/* ---------------------------------------------------------------- desde app_main.c (hilo principal, con vitaGL ya iniciado) */
void app_juego_arrancar(const char* iso, const AppRegistro* reg, uint64_t t0_us, uint32_t fpscr_render) {
    unsigned pila = 0;
    int rc;
    memset(&J, 0, sizeof J);
    J.iso = iso, J.reg = *reg, J.t0 = t0_us, J.fpscr_render = fpscr_render;
    J.render_h = -1, J.s_paq = J.s_lib = -1;
    J.mtx_reg = sceKernelCreateMutex("scon4-reg", 0, 0, NULL);
    J.mtx_med = sceKernelCreateMutex("scon4-med", 0, 0, NULL);
    J.mtx_vis = sceKernelCreateMutex("scon4-vis", 0, 0, NULL); /* T9.18b (A) */
    J.vis_pintada = -1;
    J.reg_n_volcado = ~0u;
    J.mem.base = (const uint8_t*)GMEM_HOST_BASE, J.mem.size = J_MEM1;
    rc = plat_hilo_juego(hilo_juego, 0, NULL, &pila);
    /* T9.18b (A), A1: si el juego está saliendo (apagar → plat_salir en su hilo), el proceso muere solo: ni registro ni plat_salir(1) desde aquí */
    while (J.apagando) sceKernelDelayThread(1000000);
    app_reg("el hilo del juego no arrancó o volvió: %d (pila %u)\n", rc, pila);
    reg_volcar();
    plat_salir(1);
}
#endif /* __vita__ */
