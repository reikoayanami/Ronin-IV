/* RKO (13/11/26 20:51) — T7.24a (B): los marcos decorativos de las bandas que hoy salen negras (decisión del usuario del 13/11/26:
 * «como muchos ports de juegos retro que eran 4:3»; build/t724a/REGLAS.md, «B — los marcos»). Solo en la ventana: se pintan con el
 * ImGui de aurora en la lista de fondo, ANTES que el visor y los paneles (que van encima), y nunca entran en el EFB ni en las
 * capturas canónicas. Nada de aquí lee ni escribe la RAM de consola ni llama al juego: lo único que se mira del juego es lo que
 * gxtrad ya ha anotado al traducir el frame (solo lectura de GxTrad.st).
 *
 * DÓNDE. En las bandas que hoy son negras: (a) la ventana fuera de la imagen (formato 4:3 en una ventana más ancha, o cualquier
 * imagen en una ventana de otra forma); (b) con el formato 16:9 y un frame de clase MENÚ (gxtrad.c, ancho_clase: título, menús,
 * selección, carteles; todo al 4:3 central), las bandas DENTRO de la imagen a los lados del 4:3 central. En el combate a 16:9 no
 * hay bandas: no se pinta. En la pausa, lo de la imagen parada (el estado no avanza).
 *
 * SIN PARPADEO. Las bandas de (b) siguen un estado con histéresis (mc_estado_paso): se encienden con un frame que pinta una imagen 2D
 * a pantalla entera o que es de MENÚ, se apagan con MC_ESPERA frames de escena seguidos (algo dibujado en perspectiva a lo ancho, que solo hay fuera
 * de los frames de MENÚ), y los frames sin ninguna de las dos cosas (negros de carga, fundidos sin escena) no lo cambian. El paso
 * de encendido a apagado (y al revés) es un fundido corto del alfa del marco (MC_SUBIR / MC_BAJAR frames).
 *
 * FORMATO DE UN MARCO: un PNG (gris, paleta, RGB o RGBA; 8 o 16 bits) pensado para una pantalla 16:9. Se escala a la ventana entera
 * «cubriéndola» (si no tiene la forma de la ventana, se recorta centrado) y solo se pinta lo que cae en las bandas: su centro 4:3 no
 * se ve. Carpeta: eo_marcos_dir() (SCON4_MARCOS_DIR o ~/.config/scon4/marcos/); el nombre, eo_opciones()->marco («serie» = el de
 * serie, generado aquí con código propio: olas seigaiha tenues y oscuras, con un filo fino junto a la imagen). Un marco que no carga
 * = aviso en stderr (una vez por nombre) y negras. */
#ifndef SCON4_GFX_MARCOS_H
#define SCON4_GFX_MARCOS_H

#include <stddef.h>
#include <stdint.h>

#include "sobre.h" /* SobreMarco, GxTrad */

#ifdef __cplusplus
extern "C" {
#endif

/* ------------------------------------------------------------------ los patrones (código propio) ---- */
enum { MC_SEIGAIHA = 0, /* olas: escamas de anillos concéntricos (el de serie) */
       MC_ASANOHA = 1   /* hoja de cáñamo: estrellas sobre la red de triángulos (el de ejemplo de la sesión) */ };
/* El patrón a w × h en rgba (w·h·4 bytes, A = 255), en función de la ALTURA (el mismo aspecto a cualquier resolución). Determinista:
 * los mismos bytes en cualquier máquina (solo aritmética de coma flotante simple, sin aleatorios). 0 = bien; -1 si no vale. */
int mc_generar(int patron, int w, int h, uint8_t* rgba);

/* PNG: mc_leer_png → RGBA8 (malloc; se libera con free). 0 = bien; -1 con el porqué en err. mc_escribir_png: RGBA → PNG RGB. */
int mc_leer_png(const char* ruta, int* w, int* h, uint8_t** rgba, char* err, size_t nerr);
int mc_escribir_png(const char* ruta, const uint8_t* rgba, int w, int h);

/* ------------------------------------------------------------------ la geometría ---- */
typedef struct McRect {
    float x0, y0, x1, y1;
} McRect;
typedef struct McBandas {
    McRect imagen;       /* la imagen del juego en la ventana (img_* del marco) */
    McRect centro;       /* su 4:3 central si es ancha (lo que se ve en un frame de MENÚ); si no, la imagen */
    int ancha;           /* la imagen es más ancha que 4:3 (sm_ancha): hay bandas interiores en los frames de MENÚ */
    int n_fuera;         /* (a): la ventana fuera de la imagen (izquierda, derecha, arriba, abajo; solo las que tienen área) */
    McRect fuera[4];
    int n_dentro;        /* (b): dentro de la imagen ancha, a los lados del 4:3 central */
    McRect dentro[2];
} McBandas;
void mc_bandas(const SobreMarco* m, McBandas* b);
/* La coordenada de textura de un punto (x, y) de la ventana para un marco de tw × th escalado a la ventana entera «cubriéndola». */
void mc_uv(float win_w, float win_h, int tw, int th, float x, float y, float* u, float* v);

/* ------------------------------------------------------------------ el estado de las bandas interiores ---- */
enum { MC_VISTO_IMAGEN = 1, /* el frame pintó una imagen 2D a pantalla entera (GxTradStats.ancho_imagen) */
       MC_VISTO_MENU = 2,   /* el frame fue de MENÚ (GxTradStats.ancho_frames_menu) */
       MC_VISTO_ESCENA = 4  /* el frame dibujó escena en perspectiva a lo ancho (ancho_dib[GXTRAD_CLASE_ESCENA] > 0) */ };
enum { MC_SUBIR = 6, MC_BAJAR = 8 }; /* frames del fundido del marco interior al encenderse y al apagarse */
/* RKO (13/11/26 21:05) — T7.24a (B): y se apaga solo con MC_ESPERA frames de escena SEGUIDOS (medido en «ver»: al salir de los logotipos hay 2 frames
 * sueltos con escena antes de la primera imagen 2D, que hacían bajar el alfa a 0,75 y volver) */
enum { MC_ESPERA = 3 };
typedef struct McEstado {
    int menu;    /* 1: la imagen que se ve tiene las bandas interiores (4:3 central) */
    float alfa;  /* 0-1: opacidad del marco en esas bandas (sigue a `menu` con el fundido) */
    int escenas; /* frames de escena seguidos (sin imagen ni menú) */
} McEstado;
/* Un frame del juego (no de la pausa) con lo que se vio en él (MC_VISTO_*). Función pura: la prueban los tests. */
void mc_estado_paso(McEstado* e, unsigned visto);
unsigned mc_visto(const GxTrad* tr); /* MC_VISTO_* de lo que anotó gxtrad en su último frame (0 en 4:3) */

/* ------------------------------------------------------------------ el enganche (interfaz.cpp) ---- */
/* Crea una textura de ImGui con los píxeles RGBA8 y devuelve su ImTextureID (ImU64 en el ImGui de aurora): en el port,
 * aurora_imgui_add_texture; en las pruebas, una de pega. 0 = no se pudo. */
typedef uint64_t (*McCrearTextura)(uint32_t w, uint32_t h, const void* rgba8);
/* Variables (las valida iz_leer_entorno, antes de cualquier efecto):
 *   SCON4_VENTANA_MARCOS_LOG=RUTA   una fila por frame del juego: copia lógica, lo visto (imagen, menú, escena), el estado y el alfa
 *                                   (para estudiar las transiciones; solo pruebas). 0 = valen; -1 con el mensaje. */
int mc_leer_entorno(void);
/* Desde iz_iniciar. serie_w × serie_h: el tamaño al que se genera el de serie (el escritorio, o 1920×1080). soft = 1: además,
 * cada textura se da al rasterizador de pruebas (ss_textura) para las composiciones _sobre.png. */
void mc_iniciar(McCrearTextura crear, int serie_w, int serie_h, int soft);
int mc_activo(void);                  /* las franjas son «marco» (eo_opciones()->franjas == 1) */
void mc_frame(const GxTrad* tr, uint32_t logico); /* en cada frame del juego que se dibuja (iz_frame), nunca en la pausa */
void mc_dibujar(const SobreMarco* m); /* entre el NewFrame y el fin del frame de ImGui, lo primero de la lista de fondo */
const McEstado* mc_estado(void);
const char* mc_vigente(void);         /* el nombre del marco que se pinta ahora («serie», un fichero) o NULL si ninguno (negras) */
void mc_terminar(void);

#ifdef __cplusplus
}
#endif
#endif
