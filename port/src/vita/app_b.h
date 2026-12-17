/* RKO (10/12/26 16:16) — T9.18a (B): LOS GANCHOS DE B EN LA APP DE LA VITA (scon4, SCON40000): el sonido de T9.14, la tarjeta de producción de T9.15 y el menú
 * Select+Start de T9.16a/b (Imagen, Sonido, Mandos y «Salir del port»; Visor y Colores ocultos hasta T9.18b) en el juego vivo. Interfaz acordada en
 * build/t918a/AVISOS.md (A 16:13, B 16:14). A (app_juego.c) los define DÉBILES (sin B: nada / identidad) y los llama; B (app_b.c) los define fuertes.
 * Solo la Vita.
 *
 * HILOS (los de A): «scon4-juego» (núcleo 0; las llamadas del juego van por la pila del host), «scon4-render» (núcleo 2, dueño del contexto de vitaGL) y
 * el trabajador de gxcola (núcleo 1). El sonido: el hilo de audio («scon4-audio», el mezclador) y el del dispositivo («scon4-disp», sceAudioOut) en el
 * núcleo 1 con más prioridad que gxcola (0x10000100 − 4 y − 8).
 * IMGUI no es de hilos: mv_entrada (juego o render) y mv_dibujar (render) van bajo un cerrojo de app_b.c. */
#ifndef SCON4_VITA_APP_B_H
#define SCON4_VITA_APP_B_H
#include <stdint.h>
#include <stdio.h>
#ifdef __cplusplus
extern "C" {
#endif

/* (0) hilo del juego, tras gos_host_preparar y antes del entorno, fp_preparar, gmem_init y boot_from_iso (A 16:16): el interruptor del sonido
 * (gos_sonido_fijar(1), como el banco lo pone antes de arrancar) */
void appb_antes_de_boot(void);
/* (1) hilo del juego, tras boot_from_iso/gos_dvd_mount y ANTES de gos_init, con el FPSCR ya puesto como el banco (se copia a los hilos de audio):
 * vo_cargar (entreno.ini de producción), vm_modo_ext2(1) + vm_cargar (mandos.ini), la tarjeta (gos_tarjeta_arranque(1): ux0:data/scon4/tarjeta/A)
 * y el sonido (gos_sonido_fijar(1) + au_abrir con el dispositivo de la Vita + «sonido reducido» del .ini). reg = el registro app.txt (o NULL).
 * 0 = todo bien; ≠ 0 = algo no (se sigue sin eso; el registro dice qué). */
int appb_preparar(const char* iso, FILE* reg);
/* (2) hilo del juego (pila del host), una vez por frame lógico: los botones de sceCtrl (…Ext2) | vm_trasero_leer y el stick izquierdo; devuelve lo
 * que llega al juego (mv_entrada: Select+Start 0,6 s abre el menú; con él abierto, 0) */
uint32_t appb_mando(uint32_t botones, uint8_t lx, uint8_t ly, uint64_t ahora_us);
/* (3) tras appb_mando: 1 = el menú está abierto (o se está aplicando/guardando su cierre): el juego se queda quieto y el render en pausa */
int appb_menu_abierto(void);
/* (4) hilo de render, tras presentar la imagen del juego y antes del swap, SIEMPRE (pausa = 0 jugando, 1 con el juego quieto por el menú): el menú
 * encima; en pausa, también el mando del menú y, al cerrarlo, aplicar (vo_imagen_aplicar sobre app_gxgl/app_gxestado), guardar (vo_guardar,
 * vm_guardar) y «Salir del port» (app_salir(0)). Repone FBO, viewport y scissor del GxGl al acabar (R1 de T9.16a) */
void appb_encima(int pausa);
/* (5) al salir, UNA vez, con los hilos del juego parados (no desde un atexit): guarda lo que falte, cierra el audio (au_cerrar), la tarjeta ya
 * está escrita (se vuelca tras cada operación del CARD; lo pendiente, en su atexit) y lo apunta en el registro */
void appb_cerrar(void);
/* (6) en la línea de ~10 s del registro de A: lo de B (audio: faltas, recortes, latencia; menú; tarjeta). buf siempre terminado en 0 */
void appb_linea(char* buf, unsigned n);

/* (7) hilo del juego, tras appb_preparar y ANTES de gxgl_iniciar: el tamaño del EFB de las opciones del .ini (vo_imagen_tam: resolución, aspecto, ss,
 * marcador; vita_opciones.h). 1 = im lleno (úsalo para GxGlCfg y gxestado_ancho/_marcador); 0 (débil) = lo de A (960×544 16:9 ss=1). Tras un cierre del
 * menú que cambie la imagen, vo_imagen_aplicar ya deja hechos el EFB y gxestado_ancho/_marcador: si A vuelve a poner gxestado_ancho en cada frame,
 * que lo saque de g->cfg.ancho169 y de appb_imagen_tam (no de lo guardado al arrancar). */
struct VoImagen;
int appb_imagen_tam(struct VoImagen* im);

/* RKO (11/12/26 10:59) — T9.19 (C): (8) cualquier hilo: fn se ejecuta en el hilo de E/S de C («scon4-es», núcleo 2, prioridad baja; el que vuelca la tarjeta
 * diferida). Un encargo sin hacer se sustituye por el nuevo (uno basta: para la E/S del registro de 10 s). Sin hilo (lockstep, antes de
 * appb_preparar, al cerrar), fn se ejecuta en el sitio. RKO (11/12/26 12:55) — T9.19 (C2): desde ahora en «scon4-reg» (núcleo 2, prioridad aún más baja),
 * aparte de la tarjeta, que sigue en «scon4-es» (un encargo largo ya no retrasa el volcado de un guardado). */
void appb_es_encargar(void (*fn)(void));

/* lo de A (app_juego.c) que usa B */
struct GxGl;
struct GxEstado;
struct GxGl* app_gxgl(void);
struct GxEstado* app_gxestado(void);
void app_salir(int codigo);
void app_reg(const char* fmt, ...);
/* RKO (11/12/26 06:44) — T9.18b (A): el visor sobre el juego vivo. app_visor_activo: 1 = la capa de cajas encendida (appb_encima hace el frame de ImGui aunque
 * el menú esté cerrado); app_visor_dibujar: para mv_sobre (dentro del frame de ImGui de mv_dibujar, en el hilo de render). appb_encima va dentro de
 * la presentación de A, con ImGui pintando en el FBO de la presentación de gxgl (antes de ivgl_blit). */
int app_visor_activo(void);
void app_visor_dibujar(void* ud);

#ifdef __cplusplus
}
#endif
#endif
