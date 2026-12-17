/* RKO (08/12/26 15:53) — T9.16a (A): el MENÚ PROPIO DE LA VITA (ADR 008, T9.16; decisiones del usuario del 08/12/26, build/t916a/REGLAS.md): ImGui 1.91.9b (el de
 * aurora) con el backend propio sobre vitaGL (imgui_impl_vgl.h), manejado con el mando por sceCtrl. Solo la Vita; C por fuera (lo llama el banco).
 *
 * ABRIR / CERRAR: Select + Start mantenidos juntos MV_MANTENER_US (por defecto 0,6 s; cfg.mantener_ms). Mientras Select y Start están los dos abajo, ninguno
 * de los dos llega al juego; uno SOLO se retiene 150 ms por si llega el otro (R5: así Start primero tampoco se cuela; si se suelta antes sin combo, llega
 * como una pulsación de 2 frames; mantenido más, llega con 150 ms de retraso: Start/Select no son botones de combate). Con el menú abierto
 * NADA llega al juego, y al cerrarlo tampoco hasta que se sueltan todos los botones (el ✕ o el Select+Start que cierra no se cuela). Cancelar (○ o ✕
 * según la región) sin nada que cancelar también cierra.
 * CONFIRMAR: el botón de la región de la consola (sceAppUtilSystemParamGetInt(SCE_SYSTEM_PARAM_ID_ENTER_BUTTON): ✕ en Europa/América, ○ en Japón), o
 * el que diga cfg.confirmar. L1/R1 cambian de pestaña. Cruceta (y stick izquierdo) para moverse.
 * «Salir del port» arriba del todo, con confirmación («No» elegido por defecto); confirmado, mv_salir_pedido() = 1 y el menú se cierra: quien lo usa sale
 * limpio por su camino (en el banco, banco_menu.c).
 * Se dibuja SOLO en el framebuffer 0 (la pantalla), después de presentar la imagen del juego: nunca en el EFB ni en lo que se lee o compara. */
#ifndef SCON4_VITA_MENU_VITA_H
#define SCON4_VITA_MENU_VITA_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct MvCfg {
    const char* gxp_dir;  /* la caché GXP (el programa de ImGui) o NULL */
    const char* vgl_md5;  /* la versión de vitaGL (clave de la caché) */
    int fuente_px;        /* tamaño de la fuente de serie de ImGui (ProggyClean, 13 px de diseño): 26 por defecto (2×: nítida); 13, 20, 39… */
    int confirmar;        /* 0 = la de la región; 1 = ✕; 2 = ○ */
    int mantener_ms;      /* Select+Start: 600 por defecto */
} MvCfg;

/* las opciones que dibuja el menú (el modelo, la persistencia y lo que se aplica son de B: vita_opciones.h); el menú solo lee y escribe estos valores y
 * marca «cambiado»; quien lo usa aplica y guarda */
typedef struct MvEstado {
    int abierto;
    int salir;                /* «Salir del port» confirmado */
    uint32_t aperturas, cierres;
    /* coste del último frame con el menú abierto (µs de plat_us; ImGui = NewFrame + la ventana + Render; gl = ivgl_render, el envío a vitaGL) */
    uint32_t us_imgui, us_gl, us_entrada;
    uint32_t listas, comandos, vertices, indices;
} MvEstado;
extern MvEstado mv_est;

/* LAS OPCIONES: el modelo de B (vita_opciones.h, vo_*): las pestañas Imagen y Sonido salen de sus filas (vo_fila), con sus valores (vo_valor_txt) y
 * cuándo se aplica cada una (al momento / al cerrar el menú / al volver a lanzar) y la marca «pendiente» (vo_pendiente). Lo VO_AL_MOMENTO lo aplica
 * el menú en el acto (vo_sonido_aplicar); lo VO_AL_CERRAR y guardar (vo_imagen_aplicar, vo_guardar) lo hace quien lo usa al ver mv_cerrado() = 1. */
int mv_cerrado(void);       /* 1 una vez tras cada cierre (y lo pone a 0): aplicar lo de «al cerrar» y guardar */
uint32_t mv_cambios(void);  /* cuántos valores se cambiaron desde la última llamada (y los pone a 0) */

int mv_iniciar(const MvCfg* cfg); /* 0 = bien; si no, mv_error() */
const char* mv_error(void);
const char* mv_version(void); /* IMGUI_VERSION */
void mv_cerrar(void);
/* cada frame, con los botones de sceCtrl (SceCtrlData.buttons) y los sticks (lx, ly: 0-255, 128 en el centro) y la hora (plat_us): devuelve los botones
 * que SÍ llegan al juego (0 con el menú abierto) */
uint32_t mv_entrada(uint32_t botones, uint8_t lx, uint8_t ly, uint64_t ahora_us);
/* si está abierto: la ventana de ImGui y su dibujo en el framebuffer 0 (llamar tras presentar la imagen y antes de vglSwapBuffers) */
void mv_dibujar(float dt_s);
/* RKO (10/12/26 08:05) — T9.16b (A): fn(ud) DENTRO del frame de ImGui de mv_dibujar, antes de la ventana del menú (el visor: cajas y paneles en la lista de
 * fondo); con fn, mv_dibujar hace el frame también con el menú cerrado (mv_est.us_* y los contadores, de ese frame). NULL = como antes. */
void mv_sobre(void (*fn)(void*), void* ud);
int mv_abierto(void);
int mv_salir_pedido(void);
/* RKO (08/12/26 15:53) — T9.16a (A): para el guion de pulsaciones del banco: el texto del elemento con el foco de navegación (o "") y la pestaña elegida */
const char* mv_foco(void);
const char* mv_pestana(void);
/* RKO (10/12/26 16:19) — T9.18a (B): pestañas ocultas. Con MV_APP (solo el objeto de la app scon4: app_b.cmake) Visor (2) y Colores (3) no salen hasta T9.18b (el
 * visor sobre la imagen en vivo); L1/R1 se las saltan. Sin MV_APP (el banco) las macros son las expresiones de antes, token a token: su objeto no cambia.
 * (Al final del fichero a propósito: no mueve ninguna línea de lo de arriba ni de menu_vita.cpp.) */
#ifdef MV_APP
static inline int mv_pest_oculta(int k) { (void)k; return 0; } /* RKO (11/12/26 06:44) — T9.18b (A): Visor y Colores ya salen en la app (antes k == 2 || k == 3) */
static inline int mv_pest_mover(int act, int paso, int n) {
    int k = act;
    for (int i = 0; i < n; i++) {
        k = (k + n + paso) % n;
        if (!mv_pest_oculta(k)) return k;
    }
    return act;
}
#define MV_PEST_OCULTA(k) mv_pest_oculta(k)
#define MV_PEST_ANT(a, n) mv_pest_mover((a), -1, (n))
#define MV_PEST_SIG(a, n) mv_pest_mover((a), 1, (n))
#else
#define MV_PEST_OCULTA(k) 0
#define MV_PEST_ANT(a, n) ((a) + (n) - 1) % (n)
#define MV_PEST_SIG(a, n) ((a) + 1) % (n)
#endif

#ifdef __cplusplus
}
#endif
#endif
