/* RKO (11/11/26 19:36) — T7.21a: lo que se pinta SOBRE la imagen del juego en la ventana (ImGui de aurora): el visor de entrenamiento
 * (cajas de golpe y esferas de recepción proyectadas con la cámara del combate, panel de frame data y estado, historial de entrada) y
 * las tarjetas con el nombre del mando de cada jugador. ADR 006 puntos 16 y 20; docs/f7/mando.md §4.2, §4.4 y §4.5.
 * CONTRATO del orquestador, escrito antes de repartir el tramo: quien necesite cambiarlo lo avisa ANTES en build/t721/AVISOS.md.
 *
 * REGLAS (no se negocian):
 *  - SOLO LECTURA del juego: nada de aquí escribe en la RAM de consola ni en el tiempo virtual, ni llama a funciones del juego o de
 *    GX del port. SCON4_PAD_LOG (las 8 columnas) sale igual con todo esto encendido, apagado o sin compilar.
 *  - SOLO EN LA VENTANA: todo se dibuja con ImGui (listas de dibujo y ventanas), que aurora pinta en la pasada de la superficie,
 *    después del EFB. Nunca entra en el EFB: las capturas (SCON4_VENTANA_CAPTURAS, la canónica y la nativa), los .dff y las
 *    comparaciones de imagen salen bit a bit iguales con y sin esto.
 *  - NADA CAMBIA SI NO SE ACTIVA: sin las variables de abajo, sin atajos y sin fuente «vivo», no se dibuja nada.
 *  - Todo corre en el hilo principal, en la pila del host (gos_host_call o el gancho del mando), con el juego parado.
 *
 * QUIÉN (build/t721/REGLAS.md):
 *   B  interfaz.cpp      la capa: opciones, el marco de cada frame, quién dibuja y cuándo, la pausa con imagen, los atajos y las
 *                        tarjetas del mando; engancha todo esto en ventana_aurora.cpp, entrada_sdl y scon4_core.c
 *   A  visor_sobre.cpp   cajas y esferas sobre la imagen (cámara y proyección)
 *   C  visor_paneles.cpp panel de frame data y estado + historial de entrada
 *   C  sobre_soft.cpp    lo dibujado por ImGui, por software, encima de una captura (pruebas sin ventana visible)
 *
 * CAPAS: las de visor2d.h (VISOR_CAPA_CAJAS = 1, VISOR_CAPA_PANEL = 2, VISOR_CAPA_HISTORIAL = 4), con los mismos atajos de
 * mandos.ini («visor» F3, «datos» F4, «entrada» F5). */
#ifndef SCON4_GFX_SOBRE_H
#define SCON4_GFX_SOBRE_H

#include <stddef.h>
#include <stdint.h>

#include "gxdec.h"  /* GxMemView */
#include "gxtrad.h" /* GxTrad (el registro de gxdec al cerrar el frame: proyección y viewport de XF) */
#include "os/visor_data.h"

#ifdef __cplusplus
extern "C" {
#endif

/* El marco de un frame de ImGui: dónde cae la imagen del juego dentro de la ventana. Coordenadas de ImGui (io.DisplaySize), origen
 * arriba a la izquierda. La imagen 4:3 del juego (640×480 lógicos, el EFB entero) ocupa el rectángulo img_*; fuera de él están las
 * franjas negras (a los lados si la ventana es más ancha que 4:3). Un píxel lógico (px, py) del EFB cae en
 * (img_x + px · img_w / 640, img_y + py · img_h / 480). Lo rellena B (con el mismo cálculo que aurora al presentar) y lo reciben
 * todos los que dibujan. */
typedef struct SobreMarco {
    float win_w, win_h;                 /* io.DisplaySize */
    float img_x, img_y, img_w, img_h;   /* la imagen del juego */
    float ui;                           /* escala de la interfaz: 1 = imagen de 640×480; texto y trazos se multiplican por esto */
    int pausado;                        /* el port está en pausa (se repinta la última imagen) */
    uint32_t logico;                    /* frame lógico de la imagen que se ve (VaFrame.logico) */
    int32_t escena;                     /* escena de esa imagen (6 = combate, 7 = misión) */
    /* RKO (13/11/26 20:50) — T7.24a (A): de gxtrad, para la imagen que se ve (iz_frame los pone con cada imagen; en la pausa se conservan). 0 = lo de
     * T7.22b. hud_estirado: el HUD del juego ocupa la imagen entera (marcador estirado en un frame de escena a 16:9: GxTradStats
     * .ancho_hud_estirado; sm_hud). frame_menu: la imagen es de un frame de MENÚ de gxtrad (en 16:9, el 4:3 central con negro a los lados
     * DENTRO de la imagen: GxTradStats.ancho_frames_menu). */
    int hud_estirado;
    int frame_menu;
} SobreMarco;

/* RKO (13/11/26 07:29) — T7.22b (C): la imagen panorámica (entreno.ini [pantalla] formato = 16:9). El marco sigue a lo PRESENTADO (calcular_marco:
 * el EFB que presenta aurora): con 16:9, img_* es el rectángulo 16:9 entero (sin franjas laterales si la ventana es 16:9) y el HUD del
 * juego (barras, retratos, textos 2D) queda en su 4:3 central. sm_ancha: 1 si la imagen que se ve es más ancha que 4:3 (con un 5 % de
 * holgura: el redondeo de calculate_present_viewport). sm_hud: el 4:3 central de la imagen, donde cae el HUD (en 4:3, la imagen
 * entera). Sin cambiar la struct: se deduce de img_w / img_h. */
static inline int sm_ancha(const SobreMarco* m) {
    return m != NULL && m->img_h > 0.f && m->img_w > m->img_h * (4.f / 3.f) * 1.05f;
}
/* RKO (13/11/26 20:50) — T7.24a (A): con hud_estirado, el HUD ocupa la imagen entera (como en 4:3) */
static inline void sm_hud(const SobreMarco* m, float* x, float* w) {
    const float w43 = m->img_h * (4.f / 3.f);
    if (sm_ancha(m) && !m->hud_estirado) *x = m->img_x + (m->img_w - w43) * 0.5f, *w = w43;
    else *x = m->img_x, *w = m->img_w;
}

/* ------------------------------------------------------------------ A: visor_sobre.cpp (cajas y esferas) ---- */
/* Al cerrar cada copia al XFB, después de gxtrad_frame y antes de dibujar (va_frame): la instantánea de la geometría (visor_leer) y
 * la cámara con la que se dibujaron los luchadores de ESA imagen (vista del CObj del combate leída de la RAM de consola; proyección
 * y viewport, los que vio el traductor: tr->dec.r, para que una futura opción 16:9 hecha en gxtrad no descoloque las cajas). Solo
 * lee. `mem` es MEM1 desde GMEM_BASE. Barato (decenas de µs como mucho): se llama en cada copia aunque la capa esté apagada solo si
 * vs_activo() dice 1. */
/* RKO (11/11/26 20:19) — T7.21a (A): medido: el juego dibuja ANTES de la lógica de cada vuelta, así que la RAM al cerrar la copia k es
 * el estado de la imagen k + 1. vs_cierre lo absorbe (enseña con cada imagen la instantánea que leyó en el cierre anterior): hay
 * que llamarla en CADA copia mientras vs_activo() sea 1 (si se salta alguna, la imagen siguiente sale sin cajas) y NO en los
 * frames de pausa. */
void vs_cierre(const GxTrad* tr, const GxMemView* mem);
/* ¿Hace falta vs_cierre? (la capa de cajas está encendida o pedida para una captura) */
int vs_activo(unsigned capas);
/* Dibuja las cajas y las esferas de la última instantánea en ImGui::GetBackgroundDrawList(), recortadas al rectángulo de la imagen.
 * Entre el NewFrame y el fin del frame de ImGui. Con m->pausado, la misma instantánea (la imagen no cambia). */
void vs_dibujar(const SobreMarco* m);
/* Para las pruebas: proyecta un punto de mundo con la cámara de la última instantánea a píxeles lógicos del EFB (640×480).
 * Devuelve 0 si no hay cámara o el punto queda detrás de ella. */
int vs_proyectar(const float mundo[3], float* px, float* py);
/* RKO (11/11/26 19:47) — T7.21a (A): para las pruebas, la instantánea y la cámara de la IMAGEN de la última vs_cierre, que son las que
 * pinta vs_dibujar (los punteros valen hasta la siguiente). Ojo: la geometría de la imagen k es la que se leyó al cerrar la copia
 * k − 1 (el juego dibuja antes de la lógica: la RAM al cerrar va un frame por delante de la imagen; visor_sobre.cpp, cabecera).
 * La cámara: punto de mundo p → v = vista · (p, 1); w = −v.z; píxel lógico del EFB (640×480):
 * px = vp[3] − 342 + vp[0] · (proy[0]·v.x + proy[1]·v.z) / w; py = vp[4] − 342 + vp[1] · (proy[2]·v.y + proy[3]·v.z) / w. */
typedef struct VsCamara {
    int valida;      /* hay cámara de combate en la imagen de la última vs_cierre */
    int origen;      /* la proyección: 1 = la del traductor que casa con el CObj; 2 = la del traductor con más vértices (ninguna
                        casaba); 3 = calculada del CObj (el traductor no vio ninguna perspectiva) */
    uint32_t cobj;   /* el CObj de la escena en la consola (0 = no hay) */
    float vista[12]; /* su matriz de vista 3×4 por filas (mundo → cámara; la cámara mira a −z) */
    float proy[6];   /* p0-p5 de GXSetProjection (XF 0x1020-0x1025), en perspectiva */
    float vp[6];     /* viewport de XF 0x101A-0x101F: escala x, y, z y origen x, y, z (con los 342 del hardware) */
} VsCamara;
const VisorFrame* vs_instantanea(const VsCamara** cam);
/* RKO (12/11/26 18:52) — T7.21b (C): el menú de pausa del JUEGO (entreno.h, ocultar_con_menus; visor_sobre.cpp, cabecera: SlibPause 0x80222FB0, paso > 0
 * y cuenta = 0, leído dos cierres antes de la imagen). vs_cierre lo sigue en cada copia; con la capa de cajas apagada, quien llama a
 * vs_cierre llama en su lugar a vs_menu_cierre (solo eso: unos ns). vs_menu_juego: 1 si la imagen que se ve lleva el menú del juego
 * (la pausa del port no lo cambia). Con él se quitan cajas y esferas (vs_dibujar) y los paneles que van sobre la imagen (vp_dibujar). */
void vs_menu_cierre(const GxMemView* mem);
int vs_menu_juego(void);

/* ------------------------------------------------------------------ C: visor_paneles.cpp (panel e historial) ---- */
/* Una vez por frame lógico, en el gancho del mando (como visor2d_frame), con el VisorFrame recién leído por B (visor_leer): avanza
 * la frame data en vivo (visor_fd_paso) y el historial de entrada (visor_hist_paso). Se llama siempre que la capa de interfaz esté
 * activa, aunque los paneles estén apagados (para que al encenderlos haya datos).
 * RKO (12/11/26 07:31) — T7.21a (R): B no la llama junto a visor2d_frame sino en el SEGUNDO gancho del mando, gos_visor_despues (os/pad.c:
 * después de consumir la fila y de la pausa del port; ventana_sobre_logico → iz_logico): en la pausa, el panel enseña el estado
 * de la imagen que se ve (la de la copia anterior), no el del frame siguiente. */
void vp_logico(const VisorFrame* f);
/* Dibuja el panel de estado y frame data (VISOR_CAPA_PANEL) y el historial de entrada (VISOR_CAPA_HISTORIAL) según `capas`.
 * P1 a la izquierda y P2 a la derecha; si hay franjas negras a los lados, dentro de ellas; si no, encima de la imagen con fondo
 * semitransparente. No tapa las tarjetas del mando (B deja libre la zona que diga sm_tarjetas_alto()). */
void vp_dibujar(const SobreMarco* m, unsigned capas);
/* RKO (11/11/26 19:53) — T7.21a (C): para las pruebas (avisado en build/t721/AVISOS.md): lo que el panel ENSEÑA del luchador de un hueco (0-11) tras el
 * último vp_logico, ya con el texto que se pinta («-» donde no hay cifra): vp_dibujar sale de esta misma estructura. Los datos son
 * los del visor 2D (VisorFrame y visor_fd_ultimo), sin otra lógica. Devuelve 0 si no hay luchador en ese hueco. */
typedef struct VpCifras {
    int hueco, cpu;
    char nombre[9];
    int32_t vida, vmax, guardia, gmax;
    int chakra_pct;
    int libre;
    int32_t hitstun, blockstun;
    char estado[24];       /* el rótulo: «LIBRE» o «NO LIBRE» (hitstun y blockstun son los del último golpe recibido: no dicen el estado) */
    int mov, en_curso;     /* hay último movimiento medido; aún no ha terminado */
    int32_t accion;
    char nota[8];          /* notación numérica («5A», «j.B»…; «?» si no se sabe; «-» sin movimiento) */
    char arranque[12], activos[12], recuperacion[12], ventaja[12], dano[12];
    int signo;             /* de la ventaja: +1 verde, −1 rojo, 0 (cero o sin cifra) */
    char resultado[12];    /* «golpe», «bloqueo» o «» */
} VpCifras;
int vp_cifras(int hueco, VpCifras* c);
/* La fila k del historial de entrada del hueco (0 = la más reciente): la notación y los frames que dura. 0 si no hay tal fila. */
int vp_historial(int hueco, int k, char* nota, size_t n, uint32_t* frames);
/* RKO (15/11/26 12:22) — T8.3b (B): para las pruebas: las líneas secundarias que enseña el panel entero del hueco (las de visor2d_panel que no van
 * ya arriba: acción, caja, daño, posición), en el idioma de la interfaz (textos.h; en español, idénticas a las de visor2d_panel). Devuelve
 * cuántas (0 si no hay luchador en ese hueco). */
int vp_secundarias(int hueco, char lineas[][128], int max);
/* Opciones de depuración de visor_paneles.cpp (entorno, se leen en el primer vp_logico):
 *   SCON4_VENTANA_PANEL_TSV=RUTA   una fila por frame lógico y luchador con lo que enseña el panel (las columnas, en su cabecera):
 *                                  para comparar con SCON4_FRAMEDATA y con el visor 2D en los mismos frames
 *   SCON4_VENTANA_PANEL_COSTE=1    al salir, el coste por llamada de vp_logico y de vp_dibujar (µs) en stderr */

/* ------------------------------------------------------------------ C: sobre_soft.cpp (pruebas sin ventana visible) ---- */
/* Compone por software lo que ImGui ha dibujado en este frame (ImGui::GetDrawData(), después del fin del frame de ImGui: triángulos
 * con la textura del atlas de fuentes, recorte y mezcla alfa) sobre una imagen de fondo y lo escribe en un PNG de win_w × win_h.
 * `fondo` es la captura canónica RGBA8 de 640×480 de ESA imagen (o NULL: fondo gris), que se escala al rectángulo img_* del marco;
 * el resto, negro. NUNCA toca la captura canónica ni su fichero. 0 = bien. */
int ss_componer(const SobreMarco* m, const uint8_t* fondo_rgba_640x480, const char* ruta_png);
/* RKO (11/11/26 19:45) — T7.21a (C): ayudas de sobre_soft.cpp (avisadas en build/t721/AVISOS.md). El fondo, aquí y en ss_componer, es RGBA
 * LINEAL: 640 × 480 × 4 bytes, filas de arriba abajo (la A se ignora); ss_gx_a_rgba lo saca de la captura canónica tal como llega
 * del readback de aurora (RGBA8 de GX en teselas de 4×4: lo que recibe ac::escribir_png), sin tocarla.
 * Los dibujos de un frame se pueden GUARDAR para componerlos cuando llegue su captura (unos frames después): ss_guardar copia lo
 * que hay en ImGui::GetDrawData() (válido desde ImGui::Render() —aurora lo llama dentro de aurora_end_frame, también con la
 * oculta— hasta el siguiente NewFrame) y el atlas de fuentes de ese momento; la copia no depende ya de ImGui. NULL si no hay
 * contexto de ImGui o memoria. ss_liberar(NULL) no hace nada. En ss_componer_guardado y ss_rasterizar, d = NULL son los dibujos de
 * ahora (como ss_componer). ss_rasterizar no escribe fichero: deja el lienzo RGBA (A = 255) en `rgba`, de ss_tam() píxeles
 * (win_w × win_h redondeados; -1 si el marco no vale). Todas devuelven 0 = bien. */
typedef struct SsDibujos SsDibujos;
SsDibujos* ss_guardar(void);
void ss_liberar(SsDibujos* d);
int ss_componer_guardado(const SsDibujos* d, const SobreMarco* m, const uint8_t* fondo_rgba_640x480, const char* ruta_png);
int ss_tam(const SobreMarco* m, int* w, int* h);
int ss_rasterizar(const SsDibujos* d, const SobreMarco* m, const uint8_t* fondo_rgba_640x480, uint8_t* rgba);
void ss_gx_a_rgba(const uint8_t* gx_640x480, uint8_t* rgba_640x480);
/* RKO (13/11/26 07:34) — T7.22b (C): lo mismo con el fondo de fw × fh (la captura canónica 16:9 es de 853×480: ac::Captura trae ancho y alto);
 * ss_gx_a_rgba_tam lee teselas de 4×4 completas ((w + 3) / 4 por fila, como ac::escribir_png). Las de arriba = estas con 640×480. */
int ss_rasterizar_tam(const SsDibujos* d, const SobreMarco* m, const uint8_t* fondo_rgba, int fw, int fh, uint8_t* rgba);
int ss_componer_guardado_tam(const SsDibujos* d, const SobreMarco* m, const uint8_t* fondo_rgba, int fw, int fh, const char* ruta_png);
void ss_gx_a_rgba_tam(const uint8_t* gx, int w, int h, uint8_t* rgba);
/* RKO (13/11/26 20:55) — T7.24a (B): texturas de ImGui que no son el atlas de fuentes (los marcos de marcos.cpp, ImDrawList::AddImage): quien crea
 * una textura le da aquí sus píxeles (RGBA8, w × h, filas de arriba abajo; se copian) con su ImTextureID, y ss_guardar/ss_rasterizar la
 * muestrean como el atlas (bilineal, pinzada al borde: el muestreador de imgui_impl_wgpu). Sin registrar, una orden con otra
 * textura se pinta con su color liso (como antes). rgba = NULL la olvida. Solo hace falta para las composiciones de prueba. */
void ss_textura(uint64_t id, int w, int h, const uint8_t* rgba);

/* ------------------------------------------------------------------ B: interfaz.cpp (la capa) ---- */
/* Opciones (las lee iz_iniciar del entorno; todas opcionales):
 *   SCON4_VENTANA_VISOR=LISTA      capas encendidas al arrancar: «cajas», «panel», «historial» separadas por comas, o «todo».
 *                                  Sin la variable, ninguna (se encienden con los atajos F3/F4/F5 si hay fuente «vivo»).
 *   SCON4_VENTANA_TARJETAS=0|1     las tarjetas con el nombre del mando. Por defecto 1 con fuente «vivo» (--mando) y 0 sin ella.
 *   SCON4_VENTANA_SOBRE_CAPTURAS=1 con SCON4_VENTANA_CAPTURAS/LOTE: además de cada captura, DIR/<base>_fNNN_sobre.png, la
 *                                  composición por software (ss_componer) de lo que ImGui dibujó sobre esa imagen. Para las
 *                                  pruebas con la ventana oculta, donde aurora no pinta ImGui (no hay superficie).
 *   SCON4_VENTANA_SOBRE_TAM=WxH    con la ventana oculta, el tamaño de ventana que se finge para ImGui (por defecto 1280x720:
 *                                  imagen de 960×720 con franjas de 160 px a los lados). */
typedef struct IzOpciones {
    int oculta; /* la ventana no se ve (SCON4_VENTANA_OCULTA) */
    int vivo;   /* hay fuente «vivo» (entrada_sdl): pausa, avance, atajos y mandos con nombre */
} IzOpciones;
/* Desde va_iniciar (con aurora ya iniciada). 0 = bien; -1 con el mensaje en stderr si una variable está mal escrita.
 * Devuelve en *activa si hay algo que hacer (alguna capa pedida, tarjetas, o fuente «vivo» con atajos): si no, nadie llama a lo
 * demás y la ventana va exactamente como antes de T7.21a. */
int iz_iniciar(const IzOpciones* o, int* activa);
/* En va_frame, con el frame de aurora empezado y gxtrad_frame hecho, antes de la captura y del limitador: vs_cierre si toca, el
 * marco y los dibujos de ImGui de este frame (vs_dibujar, vp_dibujar, tarjetas). `presentado` = hay superficie (R_PRESENTADO). */
void iz_frame(const GxTrad* tr, const GxMemView* mem, uint32_t logico, int32_t escena, int presentado);
/* Capas encendidas ahora (VISOR_CAPA_*) y alto en píxeles de ImGui que ocupan las tarjetas abajo (0 si no hay). */
unsigned iz_capas(void);
float sm_tarjetas_alto(const SobreMarco* m);
void iz_terminar(void);
/* RKO (11/11/26 19:49) — T7.21a (B): la fuente de la interfaz (avisada en build/t721/AVISOS.md): una TTF del sistema (Liberation Sans, DejaVu
 * Sans o Noto Sans, la primera que exista; SCON4_VENTANA_FUENTE=RUTA elige otra) cargada en iz_iniciar como fuente AÑADIDA del
 * atlas de ImGui, rasterizada a iz_fuente_px() píxeles (Latin-1: tildes y eñes). NULL si no hay ninguna: entonces, la de serie
 * de ImGui (ProggyClean de 13 px, que sigue siendo ImGui::GetFont() en cualquier caso). Para dibujar con ella a otro tamaño:
 * ImDrawList::AddText(iz_fuente(), px, …) o ImGui::PushFont(iz_fuente()) + ImGui::SetWindowFontScale(px / iz_fuente_px()). */
struct ImFont;
struct ImFont* iz_fuente(void);
float iz_fuente_px(void);

#ifdef __cplusplus
}
#endif
#endif
