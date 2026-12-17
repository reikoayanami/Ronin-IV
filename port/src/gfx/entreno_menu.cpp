/* RKO (12/11/26 18:48) — T7.21b (A): el menú de entrenamiento del port (entreno.h, em_*): una ventana de ImGui centrada sobre la imagen del
 * juego, dentro de la pausa del port, con pestañas: Visor (capas y lo que se enseña), Colores (P1-P4, cajas, relleno, grosor,
 * tamaño del panel; con «restablecer»), Mandos (el asistente de asignar de B: ea_*) y, solo si eo_formato_disponible(),
 * Pantalla (4:3 / 16:9, T7.22). ADR 006 punto 16b; decisiones del usuario del 12/11/26 en entreno.h.
 *
 * DOS MANERAS DE USARLO A LA VEZ:
 *  - Mando o teclado (em_nav, con los flancos que entrega entrada_sdl en cada vuelta de la pausa): una fila seleccionada por
 *    pestaña (resaltada); arriba/abajo la mueven, izquierda/derecha cambian su valor, A (o Intro) lo cambia o entra en el color,
 *    B (o Esc) vuelve o cierra, LB/RB (o RePág/AvPág) cambian de pestaña, START (o F10, o el toque de Back) cierra.
 *  - Ratón (los widgets de ImGui): casillas, deslizadores, flechas, el selector de color de ImGui y las pestañas.
 * Los cambios van directos a eo_mutables(): quien dibuja los lee en cada frame, así que se ven al momento sobre la imagen de la
 * pausa. Al cerrar el menú, eo_guardar() (solo si algo cambió).
 *
 * REGLAS (entreno.h, sobre.h): nada de aquí lee ni escribe el juego; solo dibuja en ImGui (nunca en el EFB ni en las capturas); en el
 * hilo principal. Mientras el asistente captura (ea_capturando), el menú ni cierra ni cambia de pestaña.
 *
 * RKO (13/11/26 07:29) — T7.22b (C): LA PESTAÑA PANTALLA (eo_formato_disponible() = 1): «Formato de la imagen» 4:3 / 16:9. El menú solo cambia
 * eo_mutables()->formato; el dibujo a lo ancho lo pone gxtrad/aurora (A) al empezar el SIGUIENTE frame del juego: la imagen parada
 * de la pausa sigue en el formato con que se dibujó (y la interfaz con ella, porque el marco sale de lo presentado). Por eso, si lo
 * elegido no es lo que se ve, la fila lo dice («al seguir»). Con la imagen 16:9 no hay franjas laterales: el panel compacto vale
 * (su aviso deshabilitado pasa de «solo en 4:3» a «solo sin franjas»).
 *
 * RKO (13/11/26 20:51) — T7.24a (A): LA PESTAÑA PANTALLA CRECE (decisiones del usuario del 13/11/26, build/t724a/REGLAS.md): «Marcador» centrado / estirado
 * (solo en 16:9: con 4:3 elegido, deshabilitado con «solo en 16:9»; como el formato, lo aplica gxtrad al empezar el siguiente frame
 * del juego, así que si la imagen parada lo tiene distinto la fila dice «al seguir»; en una imagen de MENÚ no se distingue y no lo
 * dice), «Franjas» marco / negras y «Marco» serie / los PNG de la carpeta (eo_marcos_lista; ←/→ los recorre; deshabilitado con
 * franjas negras). Franjas y marco son solo dibujo de la ventana (B): se ven al momento sobre la imagen de la pausa.
 *
 * RKO (15/11/26 08:16) — T8.3 (B): LA PESTAÑA SONIDO (build/t83/REGLAS.md, «Trabajo de B» 2; ADR 007): «Volumen general» y «Volumen de la música»
 * (0-100, de 5 en 5 con el mando; deslizador con el ratón), «Silencio» y «Sin hueco» (la música que se repite, seguida). Cada cambio va
 * al momento a la salida de sonido del host (em_sonido_aplicar → au_volumen, au_silencio, au_sin_hueco; audio/salida.h): con el port en
 * pausa el host está callado (au_pausa), así que el volumen se oye al seguir. Nada de esto toca la simulación.
 *
 * RKO (15/11/26 12:25) — T8.3b (A): EL IDIOMA Y LA PESTAÑA INTERFAZ (build/t83b/REGLAS.md): todas las cadenas visibles pasan por tx() (textos.h;
 * catálogo en textos_a.inc, con su inglés), así que cambian al momento con el idioma. La pestaña «Interfaz» (tras Visor desde la sesión del usuario; antes, la última) tiene
 * «Idioma» (Español / English: tx_idioma al momento) y «Color de las ventanas» (los siete de EntrenoOpciones.tema; lo pinta B, tema.h).
 * Con es (por defecto), todo idéntico a antes. Lo que va a stderr no pasa por aquí (sigue en español).
 *
 * RKO (20/11/26 07:00) — T8.17 (C): (build/t817/REGLAS.md, pieza C 2) EL VOLUMEN DE LOS EFECTOS, «SALIR DEL PORT» Y EL SONIDO APAGADO.
 *  - Sonido: «Volumen de los efectos» (0-100, tras el de la música; [sonido] efectos) va al host como los otros (au_volumen_efectos: los
 *    efectos de MusyX, nunca la simulación ni el WAV) y, la última, «Salida mono» ([sonido] mono; au_salida_mono de B: (L+R)/2 solo en el
 *    dispositivo; el surround no va al menú: es el modo del juego, en su menú サウンド). Con el sonido apagado en esta sesión (au_abierta() = 0: SCON4_SONIDO=0 o sin WAV ni
 *    SDL; se decide al arrancar y no cambia), las filas de la pestaña salen deshabilitadas con «sonido apagado» al lado y el pie lo explica;
 *    el mando no las cambia (pendiente de T8.3: antes la pestaña se veía igual y no hacía nada).
 *  - «Salir del port» (petición del usuario, pendiente «la próxima vez que se toque el menú»; útil en la Steam Deck): la última fila de
 *    Interfaz y un botón «Salir» en la línea del título (lleva a esa fila ya armada). Pide confirmación: A (o Intro, o «Sí, salir» con el
 *    ratón) sale; B (o Esc, o moverse a otra fila o pestaña) no. Al confirmar, el menú se cierra (guarda entreno.ini si cambió) y
 *    em_salir_pedido() pasa a 1: el oyente de la pausa de interfaz.cpp sale con exit(0) en esa misma vuelta, el camino de cerrar la ventana
 *    (atexit: la tarjeta —nunca a medias—, el WAV, la ventana y los informes). Nada de esto toca el juego.
 *
 * RKO (24/11/26 19:30) — T8.27 (A): «SALIR DEL PORT» DESDE EL MANDO (build/t827/REGLAS.md, punto 1; decisión del usuario del 24/11/26: «las dos formas»).
 *  - EL FALLO: con el mando no se llegaba a ningún «Salir» de los que se veían. El botón «Salir» de la línea del título, el único visible en
 *    todas las pestañas, era solo de ratón (la ventana es NoNav y em_nav no lo tenía como destino: arriba desde la primera fila daba la vuelta
 *    a la última de la pestaña), y la fila «Salir del port» estaba al final de Interfaz, la 2.ª pestaña. El camino largo (toque de Back → RB →
 *    abajo, abajo → A → A) sí funcionaba (tests/test_menu_mando.cpp, modo «fila_t826», lo comprueba con un mando virtual y la pausa de verdad).
 *  - (a) UNA FILA FIJA ARRIBA, «Salir del port», entre el título y las pestañas, en todas (sustituye al botón del título y a la fila de Interfaz).
 *    Al abrir con el toque de Back, START o F10, el FOCO está en ella (M.barra): toque de Back → A (arma: «¿Seguro?») → A sale; B (o Esc)
 *    desarma y el menú sigue. Abajo lleva a la primera fila de la pestaña; arriba, a la última; desde la primera fila, arriba vuelve a ella y
 *    desde la última, abajo (las filas ya no dan la vuelta solas). LB/RB cambian de pestaña con el foco en ella. En Mandos, el asistente
 *    se queda las flechas (si no las usa, arriba vuelve a la fila). F8 abre en Mandos con el foco en el asistente, como antes.
 *  - (b) EM_SALIR (Back+Start mantenidos ≈ 2 s, entrada_sdl.c): con el menú cerrado, la PREGUNTA SOLA (M.dialogo: una ventanita «¿Salir del
 *    port?» con A sí / B no, sin las pestañas); con él abierto, la fila de arriba ya armada. B (o Esc, START, F10 o el toque de Back) dice que
 *    no: la pregunta se cierra (y, si la pausa la puso el atajo, el juego sigue: entrada_sdl.c). */
#include "entreno.h"
#include "sobre.h"
#include "textos.h" /* RKO (15/11/26 12:25) — T8.3b (A): tx() */
#include "tema.h"   /* RKO (15/11/26 12:18) — T8.3b (B): el color temático */

#include "audio/salida.h" /* RKO (15/11/26 08:16) — T8.3 (B): au_volumen, au_silencio, au_sin_hueco */

#include <imgui.h>

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>

namespace {

/* ------------------------------------------------------------------ medidas (px lógicos de la imagen de 640×480; × m->ui) ---- */
constexpr float ANCHO = 420.f;        /* la ventana (como mucho; y nunca más que la imagen menos el margen) */
constexpr float ALTO = 330.f;
constexpr float MARGEN = 10.f;        /* de la ventana al borde de la imagen */
constexpr float TEXTO = 11.f;         /* el texto normal */
constexpr float TEXTO_TITULO = 14.f;
constexpr float TEXTO_PIE = 8.5f;
constexpr float ANCHO_DIALOGO = 300.f; /* RKO (24/11/26 19:31) — T8.27 (A): la pregunta sola de Back+Start (M.dialogo) */
constexpr float ALTO_DIALOGO = 98.f;
constexpr float COLUMNA = 0.52f;      /* fracción del ancho para las etiquetas */
constexpr float OPACIDAD = 0.90f;      /* deja intuir la imagen parada detrás */
constexpr int PASO_COLOR = 8;         /* un toque de izquierda/derecha en un canal de color */
/* RKO (15/11/26 12:18) — T8.3b (B): los colores salen del tema elegido (tema.h; [interfaz] color), leído en cada uso (sin estado propio: nada que
 * clasificar en estado_host). Con «gris», los valores de antes (las constantes de T7.21b), así que la imagen sale idéntica. Mismos
 * nombres que las constantes de antes para no tocar sus usos. */
static_assert(tema_rgba8(1, 2, 3, 4) == IM_COL32(1, 2, 3, 4), "tema.h empaca los colores como IM_COL32");
static_assert(EO_TEMAS == TEMA_NUM, "EntrenoOpciones.tema es un Tema: los mismos siete"); /* RKO (15/11/26 12:40) — T8.3b (R) */
const TemaColores& tema_actual() { return tema_colores(static_cast<Tema>(eo_opciones()->tema)); }
ImVec4 v4(const TemaColor& c) { return ImVec4(c.r, c.g, c.b, c.a); }
#define COL_FONDO (tema_actual().fondo)
#define COL_BORDE (tema_actual().borde)
#define COL_SEL (tema_actual().sel) /* fondo de la fila seleccionada */
#define COL_SEL_BORDE (tema_actual().sel_borde)
#define COL_TENUE (v4(tema_actual().tenue))
#define COL_ACENTO (v4(tema_actual().acento))
#define COL_PESTANA (v4(tema_actual().pestana))
#define COL_PESTANA_SEL (v4(tema_actual().pestana_sel))
#define COL_CONTROL (v4(tema_actual().control)) /* fondo de casillas y deslizadores (se ve también en la fila seleccionada) */

/* VISOR_CAPA_* de visor2d.h */
constexpr unsigned CAPA_CAJAS = 1, CAPA_PANEL = 2, CAPA_HISTORIAL = 4;

/* ------------------------------------------------------------------ pestañas y filas ---- */
enum Pestana { P_VISOR, P_COLORES, P_MANDOS, P_PANTALLA, P_SONIDO /* T8.3 (B) */, P_INTERFAZ /* T8.3b (A) */, P_RED /* T10.10 */, P_NUM };
/* RKO (15/11/26 12:25) — T8.3b (A): los nombres, por tx() (antes, literales) */
const TextoId NOMBRE_PESTANA[P_NUM] = {TextoId::em_pestana_visor, TextoId::em_pestana_colores, TextoId::em_pestana_mandos,
                                       TextoId::em_pestana_pantalla, TextoId::em_pestana_sonido, TextoId::em_pestana_interfaz,
                                       TextoId::em_pestana_red /* T10.10 */};
constexpr int PASO_VOLUMEN = 5; /* RKO (15/11/26 08:16) — T8.3 (B): un toque de izquierda/derecha en un volumen */

enum Fila {
    /* Visor */
    F_CAJAS, F_PANEL, F_HISTORIAL, F_TARJETAS, F_ESFERAS_APAGADAS, F_RASTRO, F_RASTRO_FRAMES, F_ACOMP, F_OCULTAR_MENUS, F_COMPACTO,
    F_PROYECTILES, /* RKO (13/11/26 19:10) — T7.23 (A) */
    F_AGARRES,     /* RKO (13/11/26 19:24) — T7.23 (B) */
    /* Colores */
    F_P1, F_P2, F_P3, F_P4, F_GOLPEA, F_OCUPADA, F_PROY_GOLPEA, /* T7.23 (A) */
    F_AGARRE_RANGO, F_AGARRE_CONECTA, /* T7.23 (B) */
    F_RELLENO, F_GROSOR, F_ESCALA, F_RESTABLECER,
    /* Pantalla */
    F_FORMATO,
    F_MARCADOR, F_FRANJAS, F_MARCO, /* RKO (13/11/26 20:51) — T7.24a (A) */
    /* Sonido (RKO 15/11/26 08:16 — T8.3, B) */
    F_VOL_GENERAL, F_VOL_MUSICA, F_SILENCIO, F_SIN_HUECO,
    F_VOL_EFECTOS, F_MONO, /* T8.17 (C) */
    /* Interfaz (RKO 15/11/26 12:27 — T8.3b, A) */
    F_IDIOMA, F_TEMA,
    F_SALIR, /* T8.17 (C) */
    /* Red (RKO (12/12/26 12:48) — T10.10) */
    F_RED_ESTE, F_RED_PUERTO, F_RED_RETARDO, F_RED_CREAR, F_RED_IP, F_RED_UNIRSE,
    /* RKO (12/12/26 18:17) — T10.11b: la lista de partidas de la LAN (una fila por partida, como mucho RED_LISTA) */
    F_RED_LISTA, F_RED_P0, F_RED_P1, F_RED_P2, F_RED_P3, F_RED_P4, F_RED_P5,
    F_NUM
};
const Fila FILAS_VISOR[] = {F_CAJAS, F_PANEL, F_HISTORIAL, F_TARJETAS, F_ESFERAS_APAGADAS, F_RASTRO, F_RASTRO_FRAMES, F_ACOMP,
                            F_OCULTAR_MENUS, F_COMPACTO, F_PROYECTILES /* T7.23 (A): las capas nuevas, al final */, F_AGARRES /* T7.23 (B) */};
const Fila FILAS_COLORES[] = {F_P1, F_P2, F_P3, F_P4, F_GOLPEA, F_OCUPADA, F_PROY_GOLPEA /* T7.23 (A) */, F_AGARRE_RANGO, F_AGARRE_CONECTA /* T7.23 (B) */,
                              F_RELLENO, F_GROSOR,
                              F_ESCALA, F_RESTABLECER};
const Fila FILAS_PANTALLA[] = {F_FORMATO, F_MARCADOR, F_FRANJAS, F_MARCO}; /* T7.24a (A): + marcador, franjas y marco */
const Fila FILAS_SONIDO[] = {F_VOL_GENERAL, F_VOL_MUSICA, F_VOL_EFECTOS /* T8.17 (C) */, F_SILENCIO, F_SIN_HUECO, F_MONO /* T8.17 (C) */}; /* T8.3 (B) */
const Fila FILAS_INTERFAZ[] = {F_IDIOMA, F_TEMA};
/* T10.10; RKO (12/12/26 18:17) — T10.11b: la pestaña Red ya no es fija (filas_red: la lista de partidas, entre «Crear» y la IP) */
constexpr int RED_LISTA = F_RED_P5 - F_RED_P0 + 1;
bool es_partida(Fila f) { return f >= F_RED_P0 && f <= F_RED_P5; }
const char* nombre_partida(Fila f); /* más abajo (lee M) */ /* T8.3b (A); RKO (24/11/26 19:30) — T8.27 (A): sin «Salir del port» (T8.17, C): ahora es la fila fija de arriba */

/* RKO (15/11/26 12:25) — T8.3b (A): el texto de cada fila, por tx() (los literales de antes, en textos_a.inc con su inglés) */
TextoId etiqueta_id(Fila f) {
    switch (f) {
    case F_CAJAS: return TextoId::em_f_cajas;
    case F_PANEL: return TextoId::em_f_panel;
    case F_HISTORIAL: return TextoId::em_f_historial;
    case F_TARJETAS: return TextoId::em_f_tarjetas;
    case F_ESFERAS_APAGADAS: return TextoId::em_f_esferas_apagadas;
    case F_RASTRO: return TextoId::em_f_rastro;
    case F_RASTRO_FRAMES: return TextoId::em_f_rastro_frames;
    case F_ACOMP: return TextoId::em_f_acomp;
    case F_OCULTAR_MENUS: return TextoId::em_f_ocultar_menus;
    case F_COMPACTO: return TextoId::em_f_compacto; /* RKO (12/11/26 20:43) — T7.21b (sesión): antes «Panel compacto en 4:3» */
    case F_PROYECTILES: return TextoId::em_f_proyectiles; /* T7.23 (A) */
    case F_PROY_GOLPEA: return TextoId::em_f_proy_golpea;
    case F_AGARRES: return TextoId::em_f_agarres; /* T7.23 (B) */
    case F_AGARRE_RANGO: return TextoId::em_f_agarre_rango;
    case F_AGARRE_CONECTA: return TextoId::em_f_agarre_conecta;
    case F_P1: return TextoId::em_f_p1;
    case F_P2: return TextoId::em_f_p2;
    case F_P3: return TextoId::em_f_p3;
    case F_P4: return TextoId::em_f_p4;
    case F_GOLPEA: return TextoId::em_f_golpea;
    case F_OCUPADA: return TextoId::em_f_ocupada;
    case F_RELLENO: return TextoId::em_f_relleno;
    case F_GROSOR: return TextoId::em_f_grosor;
    case F_ESCALA: return TextoId::em_f_escala;
    case F_RESTABLECER: return TextoId::em_f_restablecer;
    case F_FORMATO: return TextoId::em_f_formato;
    case F_MARCADOR: return TextoId::em_f_marcador; /* T7.24a (A) */
    case F_FRANJAS: return TextoId::em_f_franjas;
    case F_MARCO: return TextoId::em_f_marco;
    case F_VOL_GENERAL: return TextoId::em_f_vol_general; /* T8.3 (B) */
    case F_VOL_MUSICA: return TextoId::em_f_vol_musica;
    case F_VOL_EFECTOS: return TextoId::em_f_vol_efectos; /* T8.17 (C) */
    case F_MONO: return TextoId::em_f_mono;
    case F_SALIR: return TextoId::em_f_salir;
    case F_SILENCIO: return TextoId::em_f_silencio;
    case F_SIN_HUECO: return TextoId::em_f_sin_hueco;
    case F_IDIOMA: return TextoId::em_f_idioma; /* T8.3b (A) */
    case F_TEMA: return TextoId::em_f_tema;
    case F_RED_ESTE: return TextoId::em_f_red_este; /* T10.10 */
    case F_RED_PUERTO: return TextoId::em_f_red_puerto;
    case F_RED_RETARDO: return TextoId::em_f_red_retardo;
    case F_RED_CREAR: return TextoId::em_f_red_crear;
    case F_RED_IP: return TextoId::em_f_red_ip;
    case F_RED_UNIRSE: return TextoId::em_f_red_unirse;
    case F_RED_LISTA: return TextoId::em_f_red_lista; /* T10.11b */
    case F_RED_P0: case F_RED_P1: case F_RED_P2: case F_RED_P3: case F_RED_P4: case F_RED_P5: return TextoId::em_f_red_lista; /* (etiqueta: el nombre) */
    case F_NUM: break;
    }
    return TextoId::N_TEXTOS;
}
const char* etiqueta(Fila f) { return es_partida(f) ? nombre_partida(f) : tx(etiqueta_id(f)); } /* T10.11b: la de una partida, el nombre de su PC */

/* la ayuda de la fila seleccionada (pie) */
TextoId ayuda_id(Fila f) {
    switch (f) {
    case F_CAJAS: return TextoId::em_a_cajas;
    case F_PANEL: return TextoId::em_a_panel;
    case F_HISTORIAL: return TextoId::em_a_historial;
    case F_TARJETAS: return TextoId::em_a_tarjetas;
    case F_ESFERAS_APAGADAS: return TextoId::em_a_esferas_apagadas;
    case F_RASTRO: return TextoId::em_a_rastro;
    case F_RASTRO_FRAMES: return TextoId::em_a_rastro_frames;
    case F_ACOMP: return TextoId::em_a_acomp;
    case F_OCULTAR_MENUS: return TextoId::em_a_ocultar_menus;
    case F_COMPACTO: return TextoId::em_a_compacto;
    case F_PROYECTILES: return TextoId::em_a_proyectiles;
    case F_PROY_GOLPEA: return TextoId::em_a_proy_golpea;
    case F_AGARRES: return TextoId::em_a_agarres; /* T7.23 (B) */
    case F_AGARRE_RANGO: case F_AGARRE_CONECTA: return TextoId::em_a_agarre_color;
    case F_P1: case F_P2: case F_P3: case F_P4: return TextoId::em_a_jugador;
    case F_GOLPEA: case F_OCUPADA: return TextoId::em_a_caja_color;
    case F_RELLENO: return TextoId::em_a_relleno;
    case F_GROSOR: return TextoId::em_a_grosor;
    case F_ESCALA: return TextoId::em_a_escala;
    case F_RESTABLECER: return TextoId::em_a_restablecer;
    case F_FORMATO: return TextoId::em_a_formato; /* RKO (13/11/26 07:29) — T7.22b (C) */
    case F_MARCADOR: return TextoId::em_a_marcador; /* T7.24a (A) */
    case F_FRANJAS: return TextoId::em_a_franjas;
    case F_MARCO: return TextoId::em_a_marco;
    case F_VOL_GENERAL: return TextoId::em_a_vol_general; /* T8.3 (B) */
    case F_VOL_MUSICA: return TextoId::em_a_vol_musica;
    case F_VOL_EFECTOS: return TextoId::em_a_vol_efectos; /* T8.17 (C) */
    case F_MONO: return TextoId::em_a_mono;
    case F_SALIR: return TextoId::em_a_salir;
    case F_SILENCIO: return TextoId::em_a_silencio;
    case F_SIN_HUECO: return TextoId::em_a_sin_hueco;
    case F_IDIOMA: return TextoId::em_a_idioma; /* T8.3b (A) */
    case F_TEMA: return TextoId::em_a_tema;
    case F_RED_ESTE: return TextoId::em_a_red_este; /* T10.10 */
    case F_RED_PUERTO: return TextoId::em_a_red_puerto;
    case F_RED_RETARDO: return TextoId::em_a_red_retardo;
    case F_RED_CREAR: return TextoId::em_a_red_crear;
    case F_RED_IP: return TextoId::em_a_red_ip;
    case F_RED_UNIRSE: return TextoId::em_a_red_unirse;
    case F_RED_LISTA: return TextoId::em_a_red_lista; /* T10.11b (la de una partida que no casa: ayuda()) */
    case F_RED_P0: case F_RED_P1: case F_RED_P2: case F_RED_P3: case F_RED_P4: case F_RED_P5: return TextoId::em_a_red_partida;
    case F_NUM: break;
    }
    return TextoId::N_TEXTOS;
}
unsigned casa_partida(Fila f); /* T10.11b: más abajo (lee M) */
/* RKO (20/11/26 07:00) — T8.17 (C): las filas de Sonido y si el sonido suena en esta sesión (au_abierta: se decide al arrancar) */
bool de_sonido(Fila f) { return f == F_VOL_GENERAL || f == F_VOL_MUSICA || f == F_VOL_EFECTOS || f == F_SILENCIO || f == F_SIN_HUECO || f == F_MONO; }
bool hay_sonido() { return au_abierta() != 0; }
const char* ayuda(Fila f) {
    if (es_partida(f) && casa_partida(f) != 0) return tx(TextoId::em_a_red_partida_no); /* T10.11b */
    return tx(de_sonido(f) && !hay_sonido() ? TextoId::em_a_sin_sonido : ayuda_id(f)); /* T8.17 (C): con el sonido apagado, por qué */
}

struct Menu {
    bool abierto = false;
    int pestana = P_VISOR;          /* Pestana */
    int ultima = P_VISOR;           /* RKO (13/11/26 22:01) — T7.24a (sesión con el usuario): la pestaña al cerrar; F10/START/Back vuelven a ella */
    int sel[P_NUM] = {};            /* la fila seleccionada de cada pestaña */
    bool desplazar = false;         /* llevar la fila seleccionada a la vista (tras moverla con el mando) */
    int editando = -1;              /* la fila de color que se edita con el mando (-1 = ninguna) */
    int canal = 0;                  /* 0-3: R, G, B, A */
    uint32_t cambios = 0;           /* em_cambios: cada navegación atendida */
    bool con_franjas = false;       /* RKO (12/11/26 20:53) — T7.21b (sesión): la ventana tiene franjas laterales (el panel compacto no se usa) */
    int formato_visto = 0;          /* RKO (13/11/26 07:29) — T7.22b (C): el formato de la imagen que se ve (0 = 4:3, 1 = 16:9; del marco) */
    /* RKO (13/11/26 20:51) — T7.24a (A): el marcador de la imagen que se ve (-1 = no se distingue: 4:3 o frame de MENÚ; del marco) y los marcos de la
     * carpeta (se vuelven a leer al abrir el menú, al entrar en Pantalla y al cambiar de marco) */
    int marcador_visto = -1;
    static constexpr int NMARCOS = 64;
    char marcos[NMARCOS][64] = {};
    int n_marcos = 0;
    bool confirmar_salir = false; /* RKO (20/11/26 07:00) — T8.17 (C): «Salir del port» armado, esperando el sí */
    bool salir = false;           /* confirmado: em_salir_pedido() */
    bool barra = false;           /* RKO (24/11/26 19:30) — T8.27 (A): el foco está en la fila fija «Salir del port» (no en las filas de la pestaña) */
    bool dialogo = false;         /* T8.27 (A): abierto solo como la pregunta «¿Salir del port?» (EM_SALIR con el menú cerrado) */
    /* RKO (12/12/26 12:48) — T10.10: la pestaña Red */
    int confirmar_red = 0;        /* F_RED_CREAR o F_RED_UNIRSE armada, esperando el sí (0 = ninguna) */
    int red_pedida = 0;           /* confirmada: 1 = crear, 2 = unirse (em_red_pedida; la atiende el oyente de la pausa: em_red_lanzar) */
    int ip_campo = 0;             /* con M.editando == F_RED_IP: el número de la IP que se cambia (0-3) */
    char ip_local[48] = {};       /* la de este PC («» = sin red), leída al entrar en la pestaña */
    /* RKO (12/12/26 18:17) — T10.11b: la búsqueda de partidas (EmRed.buscar, en cada vuelta con la pestaña a la vista) */
    char nombre_local[32] = {};   /* el del sistema (EmRed.nombre_local), leído al entrar en la pestaña; [red] nombre manda */
    EmPartida partidas[RED_LISTA] = {};
    int n_partidas = 0;           /* -1 = no se puede buscar (sin red) */
    bool buscando = false;
    EmPartida elegida = {};       /* la de la fila armada o confirmada (la lista puede cambiar mientras se pregunta) */
};
Menu M;
const EmRed* g_red = nullptr; /* RKO (12/12/26 12:48) — T10.10: em_red_registrar (scon4-core con la red); sin él, ni pestaña */

/* RKO (12/12/26 18:17) — T10.11b: lo de las filas de partida que necesitan M (declarado arriba) */
const char* nombre_partida(Fila f) {
    const int k = static_cast<int>(f) - F_RED_P0;
    return k >= 0 && k < M.n_partidas ? M.partidas[k].nombre : "";
}
unsigned casa_partida(Fila f) {
    const int k = static_cast<int>(f) - F_RED_P0;
    return k >= 0 && k < M.n_partidas ? M.partidas[k].casa : 0u;
}
bool misma_partida(const EmPartida& a, const EmPartida& b) {
    return a.puerto == b.puerto && std::strncmp(a.ip, b.ip, sizeof a.ip) == 0 && std::strncmp(a.nombre, b.nombre, sizeof a.nombre) == 0;
}

/* T10.11b: las filas de la pestaña Red, con la lista entre «Crear» y la IP */
int filas_red(const Fila** f) {
    static Fila fs[8 + RED_LISTA];
    int n = 0;
    fs[n++] = F_RED_ESTE, fs[n++] = F_RED_PUERTO, fs[n++] = F_RED_RETARDO, fs[n++] = F_RED_CREAR, fs[n++] = F_RED_LISTA;
    for (int k = 0; k < M.n_partidas && k < RED_LISTA; k++) fs[n++] = static_cast<Fila>(F_RED_P0 + k);
    fs[n++] = F_RED_IP, fs[n++] = F_RED_UNIRSE;
    *f = fs;
    return n;
}

/* T10.11b: una vuelta de la búsqueda (con la pestaña Red a la vista); la fila seleccionada sigue en la misma fila aunque la lista cambie */
void red_refrescar() {
    if (g_red == nullptr || g_red->buscar == nullptr) return;
    const Fila* fs = nullptr;
    int n = filas_red(&fs);
    const int sel = std::clamp(M.sel[P_RED], 0, n - 1);
    const Fila antes = fs[sel];
    const EmPartida antes_p = es_partida(antes) ? M.partidas[antes - F_RED_P0] : EmPartida{};
    const int r = g_red->buscar(eo_opciones()->red_puerto, M.partidas, RED_LISTA);
    M.n_partidas = r < 0 ? -1 : std::min(r, RED_LISTA);
    M.buscando = true;
    /* «Unirse» armado en una partida que ya no está en su fila: desarmado */
    if (es_partida(static_cast<Fila>(M.confirmar_red))) {
        const int k = M.confirmar_red - F_RED_P0;
        if (k >= M.n_partidas || !misma_partida(M.partidas[k], M.elegida)) M.confirmar_red = 0;
    }
    n = filas_red(&fs);
    int nueva = -1;
    for (int i = 0; i < n && nueva < 0; i++) /* la misma fila; si era una partida, la misma partida */
        if (fs[i] == antes && (!es_partida(antes) || misma_partida(M.partidas[antes - F_RED_P0], antes_p))) nueva = i;
    for (int i = 0; i < n && nueva < 0 && es_partida(antes); i++)
        if (es_partida(fs[i]) && misma_partida(M.partidas[fs[i] - F_RED_P0], antes_p)) nueva = i;
    if (nueva < 0) nueva = es_partida(antes) ? 4 : std::min(sel, n - 1); /* se ha ido: a «Partidas en tu red» */
    if (nueva != M.sel[P_RED]) M.sel[P_RED] = nueva;
}
void red_parar() {
    if (M.buscando && g_red != nullptr && g_red->buscar_parar != nullptr) g_red->buscar_parar();
    M.buscando = false, M.n_partidas = 0;
}

/* ------------------------------------------------------------------ las pestañas que hay ---- */
int pestanas(int out[P_NUM]) {
    int n = 0;
    /* RKO (15/11/26 12:46) — T8.3b (orq): «Interfaz» entre Visor y Colores (lo pidió el usuario); el enum no cambia (los ids ##p de ImGui siguen) */
    out[n++] = P_VISOR, out[n++] = P_INTERFAZ, out[n++] = P_COLORES, out[n++] = P_MANDOS;
    if (eo_formato_disponible()) out[n++] = P_PANTALLA;
    out[n++] = P_SONIDO; /* T8.3 (B) */
    if (g_red != nullptr) out[n++] = P_RED; /* RKO (12/12/26 12:48) — T10.10: solo en scon4-core con la red (em_red_registrar) */
    return n;
}

int filas(int p, const Fila** f) {
    switch (p) {
    case P_VISOR: *f = FILAS_VISOR; return static_cast<int>(sizeof FILAS_VISOR / sizeof FILAS_VISOR[0]);
    case P_COLORES: *f = FILAS_COLORES; return static_cast<int>(sizeof FILAS_COLORES / sizeof FILAS_COLORES[0]);
    case P_PANTALLA: *f = FILAS_PANTALLA; return static_cast<int>(sizeof FILAS_PANTALLA / sizeof FILAS_PANTALLA[0]); /* T7.24a (A) */
    case P_SONIDO: *f = FILAS_SONIDO; return static_cast<int>(sizeof FILAS_SONIDO / sizeof FILAS_SONIDO[0]); /* T8.3 (B) */
    case P_INTERFAZ: *f = FILAS_INTERFAZ; return static_cast<int>(sizeof FILAS_INTERFAZ / sizeof FILAS_INTERFAZ[0]); /* T8.3b (A) */
    case P_RED: return filas_red(f); /* T10.10; T10.11b: con la lista */
    default: *f = nullptr; return 0;
    }
}

/* RKO (13/11/26 20:51) — T7.24a (A): los marcos de la carpeta */
void leer_marcos() { M.n_marcos = std::min(eo_marcos_lista(M.marcos, Menu::NMARCOS), Menu::NMARCOS); }

/* el marco siguiente (d > 0) o anterior en «serie, ficheros…» (en anillo); desde uno que ya no está en la carpeta, a «serie» */
void marco_vecino(EntrenoOpciones* o, int d) {
    leer_marcos();
    const int n = M.n_marcos + 1; /* 0 = serie */
    int i = -1;
    if (std::strcmp(o->marco, "serie") == 0) i = 0;
    for (int k = 0; k < M.n_marcos && i < 0; k++)
        if (std::strncmp(o->marco, M.marcos[k], sizeof o->marco) == 0) i = k + 1;
    i = i < 0 ? 0 : ((i + (d < 0 ? -1 : 1)) % n + n) % n;
    std::memset(o->marco, 0, sizeof o->marco);
    if (i == 0) std::memcpy(o->marco, "serie", 6);
    else std::memcpy(o->marco, M.marcos[i - 1], strnlen(M.marcos[i - 1], sizeof o->marco - 1));
}

void ir_a_pestana(int p) {
    int ps[P_NUM];
    const int n = pestanas(ps);
    bool hay = false;
    for (int i = 0; i < n; i++) hay |= ps[i] == p;
    M.pestana = hay ? p : P_VISOR;
    M.editando = -1;
    M.confirmar_salir = false; /* T8.17 (C): cambiar de pestaña es «no salir» */
    M.confirmar_red = 0;       /* RKO (12/12/26 12:48) — T10.10 */
    if (M.pestana == P_PANTALLA) leer_marcos(); /* T7.24a (A) */
    if (M.pestana == P_RED && (g_red == nullptr || g_red->ip_local == nullptr || g_red->ip_local(M.ip_local, sizeof M.ip_local) != 0))
        M.ip_local[0] = 0; /* T10.10: la IP de este PC, otra vez (pudo cambiar de red) */
    /* T10.11b: el nombre del sistema, otra vez; fuera de la pestaña, sin buscar */
    if (M.pestana == P_RED && (g_red == nullptr || g_red->nombre_local == nullptr || g_red->nombre_local(M.nombre_local, sizeof M.nombre_local) != 0))
        M.nombre_local[0] = 0;
    if (M.pestana != P_RED) red_parar();
    M.desplazar = true;
}

void pestana_vecina(int d) {
    int ps[P_NUM];
    const int n = pestanas(ps);
    int i = 0;
    while (i < n && ps[i] != M.pestana) i++;
    ir_a_pestana(ps[((i < n ? i : 0) + d + n) % n]);
}

/* ------------------------------------------------------------------ los valores ---- */
EoColor* color_de(EntrenoOpciones* o, Fila f) {
    switch (f) {
    case F_P1: return &o->jugador[0];
    case F_P2: return &o->jugador[1];
    case F_P3: return &o->jugador[2];
    case F_P4: return &o->jugador[3];
    case F_GOLPEA: return &o->caja_golpea;
    case F_OCUPADA: return &o->caja_ocupada;
    case F_PROY_GOLPEA: return &o->proyectil_golpea; /* T7.23 (A) */
    case F_AGARRE_RANGO: return &o->agarre_rango; /* T7.23 (B) */
    case F_AGARRE_CONECTA: return &o->agarre_conecta;
    default: return nullptr;
    }
}

struct Rango {
    float* v;
    float min, max, paso;
    const char* formato;
};

bool rango_de(EntrenoOpciones* o, Fila f, Rango& r) {
    switch (f) {
    case F_RELLENO: r = {&o->relleno_esferas, 0.f, 1.f, 0.05f, "%.2f"}; return true;
    case F_GROSOR: r = {&o->grosor, 0.5f, 3.f, 0.25f, "× %.2f"}; return true;
    case F_ESCALA: r = {&o->escala_panel, 0.6f, 1.5f, 0.05f, "× %.2f"}; return true;
    default: return false;
    }
}

float redondear(float v) { return std::round(v * 100.f) / 100.f; } /* el fichero guarda dos decimales */

void restablecer_colores(EntrenoOpciones* o) {
    EntrenoOpciones d;
    eo_por_defecto(&d);
    for (int k = 0; k < 4; k++) o->jugador[k] = d.jugador[k];
    o->caja_golpea = d.caja_golpea, o->caja_ocupada = d.caja_ocupada;
    o->proyectil_golpea = d.proyectil_golpea; /* T7.23 (A) */
    o->agarre_rango = d.agarre_rango, o->agarre_conecta = d.agarre_conecta; /* T7.23 (B) */
    o->relleno_esferas = d.relleno_esferas, o->grosor = d.grosor, o->escala_panel = d.escala_panel;
}

/* RKO (12/12/26 12:48) — T10.10: ¿hay IP del otro PC? (0.0.0.0 = ninguna) y empezar a editarla: sin ninguna, la red de este PC con el último número a 1 */
bool hay_ip(const EntrenoOpciones* o) { return (o->red_ip[0] | o->red_ip[1] | o->red_ip[2] | o->red_ip[3]) != 0; }
void editar_ip(EntrenoOpciones* o) {
    unsigned a[4];
    if (!hay_ip(o) && std::sscanf(M.ip_local, "%u.%u.%u.%u", &a[0], &a[1], &a[2], &a[3]) == 4)
        o->red_ip[0] = static_cast<int>(a[0] & 255), o->red_ip[1] = static_cast<int>(a[1] & 255), o->red_ip[2] = static_cast<int>(a[2] & 255), o->red_ip[3] = 1;
    M.editando = F_RED_IP, M.ip_campo = hay_ip(o) ? 3 : 0;
}
/* confirmado «Crear» o «Unirse»: cierra el menú (guarda entreno.ini) y lo deja pedido para el oyente de la pausa, como «Salir del port» */
void cerrar(); /* más abajo */
void pedir_red(int modo) {
    /* RKO (12/12/26 18:17) — T10.11b: modo 3 = la partida elegida de la lista: su IP queda como ultima_ip (se guarda al cerrar) */
    unsigned a[4];
    if (modo == 3 && std::sscanf(M.elegida.ip, "%u.%u.%u.%u", &a[0], &a[1], &a[2], &a[3]) == 4) {
        EntrenoOpciones* o = eo_mutables();
        for (int k = 0; k < 4; k++) o->red_ip[k] = static_cast<int>(a[k] & 255);
    }
    cerrar();
    M.red_pedida = modo;
}
/* T10.11b: «Unirse» armado en una partida de la lista (A o el botón) */
void armar_partida(Fila f) {
    const int k = static_cast<int>(f) - F_RED_P0;
    if (k < 0 || k >= M.n_partidas || M.partidas[k].casa != 0) return;
    M.elegida = M.partidas[k];
    M.confirmar_red = f;
}
int modo_red(int fila) { return fila == F_RED_CREAR ? 1 : fila == F_RED_UNIRSE ? 2 : 3; } /* T10.11b: la fila armada → em_red_pedida */

/* izquierda (-1), derecha (+1) o aceptar (0) sobre una fila */
void cambiar(Fila f, int d) {
    EntrenoOpciones* o = eo_mutables();
    switch (f) {
    case F_CAJAS: o->capas ^= CAPA_CAJAS; return;
    case F_PANEL: o->capas ^= CAPA_PANEL; return;
    case F_HISTORIAL: o->capas ^= CAPA_HISTORIAL; return;
    case F_TARJETAS: { /* auto → sí → no → auto */
        static const int ciclo[3] = {-1, 1, 0};
        int i = 0;
        while (i < 3 && ciclo[i] != o->tarjetas) i++;
        o->tarjetas = ciclo[((i < 3 ? i : 0) + (d < 0 ? 2 : 1)) % 3];
        return;
    }
    case F_ESFERAS_APAGADAS: o->esferas_apagadas = !o->esferas_apagadas; return;
    case F_RASTRO: o->rastro = !o->rastro; return;
    case F_RASTRO_FRAMES: o->rastro_frames = std::clamp(o->rastro_frames + d, 1, 30); return;
    case F_ACOMP: o->acompanantes = !o->acompanantes; return;
    case F_OCULTAR_MENUS: o->ocultar_con_menus = !o->ocultar_con_menus; return;
    case F_COMPACTO: if (!M.con_franjas) o->compacto_43 = !o->compacto_43; return; /* RKO (12/11/26 20:53): con franjas, deshabilitada */
    case F_PROYECTILES: o->proyectiles = !o->proyectiles; return; /* T7.23 (A) */
    case F_AGARRES: o->agarres = !o->agarres; return; /* T7.23 (B) */
    case F_P1: case F_P2: case F_P3: case F_P4: case F_GOLPEA: case F_OCUPADA: case F_PROY_GOLPEA: case F_AGARRE_RANGO: case F_AGARRE_CONECTA:
        if (d == 0) M.editando = f, M.canal = 0;
        return;
    case F_RELLENO: case F_GROSOR: case F_ESCALA: {
        Rango r{};
        rango_de(o, f, r);
        *r.v = redondear(std::clamp(*r.v + static_cast<float>(d) * r.paso, r.min, r.max));
        return;
    }
    case F_RESTABLECER:
        if (d == 0) restablecer_colores(o);
        return;
    case F_FORMATO:
        if (eo_formato_disponible()) o->formato = !o->formato;
        return;
    case F_MARCADOR: if (o->formato == 1) o->marcador = !o->marcador; return; /* T7.24a (A): solo en 16:9 */
    case F_FRANJAS: o->franjas = !o->franjas; return;
    case F_MARCO: if (o->franjas == 1) marco_vecino(o, d == 0 ? 1 : d); return; /* con negras, deshabilitada */
    /* T8.3 (B): A no cambia un volumen (para eso, izquierda/derecha); las casillas, con cualquiera */
    /* T8.17 (C): con el sonido apagado no se cambian (deshabilitadas) */
    case F_VOL_GENERAL: if (!hay_sonido()) return; o->vol_general = std::clamp(o->vol_general + d * PASO_VOLUMEN, 0, 100); em_sonido_aplicar(); return;
    case F_VOL_MUSICA: if (!hay_sonido()) return; o->vol_musica = std::clamp(o->vol_musica + d * PASO_VOLUMEN, 0, 100); em_sonido_aplicar(); return;
    case F_VOL_EFECTOS: if (!hay_sonido()) return; o->vol_efectos = std::clamp(o->vol_efectos + d * PASO_VOLUMEN, 0, 100); em_sonido_aplicar(); return; /* T8.17 (C) */
    case F_SILENCIO: if (!hay_sonido()) return; o->silencio = !o->silencio; em_sonido_aplicar(); return;
    case F_SIN_HUECO: if (!hay_sonido()) return; o->sin_hueco = !o->sin_hueco; em_sonido_aplicar(); return;
    case F_MONO: if (!hay_sonido()) return; o->mono = !o->mono; em_sonido_aplicar(); return; /* T8.17 (C) */
    /* RKO (20/11/26 07:00) — T8.17 (C): A arma «salir» (la confirmación la atiende em_nav); izquierda/derecha no hacen nada */
    case F_SALIR: if (d == 0) M.confirmar_salir = true; return;
    /* RKO (15/11/26 12:25) — T8.3b (A): el idioma (dos: cualquier toque cambia) y el color (en anillo; A = siguiente). Al momento */
    case F_IDIOMA:
        o->idioma = !o->idioma;
        tx_idioma(o->idioma ? Idioma::en : Idioma::es);
        return;
    case F_TEMA: o->tema = ((o->tema + (d < 0 ? -1 : 1)) % EO_TEMAS + EO_TEMAS) % EO_TEMAS; return;
    /* RKO (12/12/26 12:48) — T10.10: la pestaña Red. El puerto, de uno en uno (con el ratón y el teclado se escribe); A en Crear/Unirse arma la pregunta */
    case F_RED_ESTE: return;
    case F_RED_PUERTO: o->red_puerto = std::clamp(o->red_puerto + d, 1024, 65535); return;
    case F_RED_RETARDO: o->red_retardo = std::clamp(o->red_retardo + d, 0, 15); return;
    case F_RED_CREAR: if (d == 0) M.confirmar_red = F_RED_CREAR; return;
    case F_RED_IP: if (d == 0) editar_ip(o); return;
    case F_RED_UNIRSE: if (d == 0 && hay_ip(o)) M.confirmar_red = F_RED_UNIRSE; return;
    case F_RED_LISTA: return; /* T10.11b */
    case F_RED_P0: case F_RED_P1: case F_RED_P2: case F_RED_P3: case F_RED_P4: case F_RED_P5: if (d == 0) armar_partida(f); return;
    case F_NUM: return;
    }
}

void cerrar() {
    M.abierto = false;
    M.dialogo = false; /* RKO (24/11/26 19:30) — T8.27 (A) */
    M.ultima = M.pestana; /* T7.24a (sesión): la siguiente apertura con F10/START/Back vuelve aquí */
    M.editando = -1;
    M.confirmar_salir = false; /* T8.17 (C) */
    M.confirmar_red = 0;       /* T10.10 */
    red_parar();               /* RKO (12/12/26 18:17) — T10.11b */
    if (eo_cambiado()) eo_guardar(); /* solo si algo cambió; un fallo se avisa y no aborta */
}

/* RKO (20/11/26 07:00) — T8.17 (C): «Salir del port», confirmado: cierra el menú (guarda) y lo deja pedido para el oyente de la pausa (interfaz.cpp) */
void pedir_salir() {
    cerrar();
    M.salir = true;
}

/* RKO (24/11/26 19:30) — T8.27 (A): la fila fija de arriba, armada (el botón «Salir» con el ratón, EM_SALIR con el menú abierto); antes (T8.17), la fila de Interfaz */
void armar_salir() {
    M.barra = true;
    M.editando = -1;
    M.confirmar_salir = true;
}

/* ------------------------------------------------------------------ dibujo ---- */
const char* tarjetas_txt(int t) { return tx(t < 0 ? TextoId::em_v_auto : t ? TextoId::em_v_si : TextoId::em_v_no); }
const char* si_no(bool v) { return tx(v ? TextoId::em_v_si : TextoId::em_v_no); } /* RKO (15/11/26 12:25) — T8.3b (A) */
/* RKO (15/11/26 12:25) — T8.3b (A): el nombre de un color temático en el idioma vigente (EntrenoOpciones.tema, 0-6) */
const char* tema_txt(int t) {
    static const TextoId N[EO_TEMAS] = {TextoId::em_v_tema_gris, TextoId::em_v_tema_azul, TextoId::em_v_tema_verde, TextoId::em_v_tema_amarillo,
                                        TextoId::em_v_tema_rojo, TextoId::em_v_tema_naranja, TextoId::em_v_tema_rosa};
    return tx(N[t >= 0 && t < EO_TEMAS ? t : 0]);
}

/* RKO (13/11/26 20:51) — T7.24a (A): «<  valor  >» deshabilitado, con el porqué al lado (como la casilla del panel compacto) */
void deshabilitada(Fila f, const char* valor, const char* porque) {
    ImGui::PushID(static_cast<int>(f));
    ImGui::BeginDisabled();
    ImGui::ArrowButton("##iz", ImGuiDir_Left);
    ImGui::SameLine();
    ImGui::TextUnformatted(valor);
    ImGui::SameLine();
    ImGui::ArrowButton("##de", ImGuiDir_Right);
    ImGui::EndDisabled();
    ImGui::SameLine();
    ImGui::TextColored(COL_TENUE, "%s", porque);
    ImGui::PopID();
}

/* «<  valor  >» con flechas (ratón) */
void selector(Fila f, const char* valor) {
    ImGui::PushID(static_cast<int>(f));
    if (ImGui::ArrowButton("##iz", ImGuiDir_Left)) cambiar(f, -1);
    ImGui::SameLine();
    ImGui::TextUnformatted(valor);
    ImGui::SameLine();
    if (ImGui::ArrowButton("##de", ImGuiDir_Right)) cambiar(f, +1);
    ImGui::PopID();
}

void casilla(Fila f, bool v) {
    bool b = v;
    ImGui::PushID(static_cast<int>(f));
    if (ImGui::Checkbox("##c", &b) && b != v) cambiar(f, 0);
    ImGui::SameLine();
    ImGui::TextUnformatted(si_no(v));
    ImGui::PopID();
}

void control(Fila f, float ancho) {
    EntrenoOpciones* o = eo_mutables();
    switch (f) {
    case F_CAJAS: casilla(f, o->capas & CAPA_CAJAS); return;
    case F_PANEL: casilla(f, o->capas & CAPA_PANEL); return;
    case F_HISTORIAL: casilla(f, o->capas & CAPA_HISTORIAL); return;
    case F_TARJETAS: selector(f, tarjetas_txt(o->tarjetas)); return;
    case F_ESFERAS_APAGADAS: selector(f, tx(o->esferas_apagadas ? TextoId::em_v_en_gris : TextoId::em_v_ocultas)); return;
    case F_RASTRO: casilla(f, o->rastro); return;
    case F_RASTRO_FRAMES: {
        ImGui::SetNextItemWidth(ancho);
        int v = o->rastro_frames;
        if (ImGui::SliderInt("##rf", &v, 1, 30, "%d")) o->rastro_frames = std::clamp(v, 1, 30);
        return;
    }
    case F_ACOMP: casilla(f, o->acompanantes); return;
    case F_OCULTAR_MENUS: casilla(f, o->ocultar_con_menus); return;
    case F_COMPACTO: /* RKO (12/11/26 20:53) — T7.21b (sesión con el usuario): con franjas laterales no hace nada: deshabilitada y con el porqué al lado */
        if (!M.con_franjas) {
            casilla(f, o->compacto_43);
        } else {
            bool b = o->compacto_43;
            ImGui::PushID(static_cast<int>(f));
            ImGui::BeginDisabled();
            ImGui::Checkbox("##c", &b);
            ImGui::EndDisabled();
            ImGui::SameLine();
            ImGui::TextColored(COL_TENUE, "%s", tx(TextoId::em_v_solo_sin_franjas)); /* RKO (13/11/26 07:29) — T7.22b (C): antes «solo en 4:3» (la imagen 16:9 tampoco tiene franjas) */
            ImGui::PopID();
        }
        return;
    case F_PROYECTILES: casilla(f, o->proyectiles); return; /* T7.23 (A) */
    case F_AGARRES: casilla(f, o->agarres); return; /* T7.23 (B) */
    case F_P1: case F_P2: case F_P3: case F_P4: case F_GOLPEA: case F_OCUPADA: case F_PROY_GOLPEA: case F_AGARRE_RANGO: case F_AGARRE_CONECTA: {
        EoColor* c = color_de(o, f);
        float v[4] = {c->r / 255.f, c->g / 255.f, c->b / 255.f, c->a / 255.f};
        ImGui::PushID(static_cast<int>(f));
        if (ImGui::ColorEdit4("##col", v, ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_NoLabel | ImGuiColorEditFlags_AlphaBar |
                                              ImGuiColorEditFlags_AlphaPreviewHalf | ImGuiColorEditFlags_Uint8))
            *c = EoColor{static_cast<uint8_t>(std::lround(std::clamp(v[0], 0.f, 1.f) * 255.f)),
                         static_cast<uint8_t>(std::lround(std::clamp(v[1], 0.f, 1.f) * 255.f)),
                         static_cast<uint8_t>(std::lround(std::clamp(v[2], 0.f, 1.f) * 255.f)),
                         static_cast<uint8_t>(std::lround(std::clamp(v[3], 0.f, 1.f) * 255.f))};
        ImGui::PopID();
        const uint8_t canal[4] = {c->r, c->g, c->b, c->a};
        static const char* const NOM[4] = {"R", "G", "B", "A"};
        if (M.editando == f) { /* con el mando: los cuatro canales, el activo resaltado */
            for (int k = 0; k < 4; k++) {
                char t[16];
                std::snprintf(t, sizeof t, k == M.canal ? "[%s %d]" : " %s %d ", NOM[k], canal[k]);
                ImGui::SameLine();
                if (k == M.canal) ImGui::TextColored(COL_ACENTO, "%s", t);
                else ImGui::TextUnformatted(t);
            }
        } else {
            char t[16];
            std::snprintf(t, sizeof t, c->a == 255 ? "%02x%02x%02x" : "%02x%02x%02x%02x", c->r, c->g, c->b, c->a);
            ImGui::SameLine();
            ImGui::TextColored(COL_TENUE, "%s", t);
        }
        return;
    }
    case F_RELLENO: case F_GROSOR: case F_ESCALA: {
        Rango r{};
        rango_de(o, f, r);
        ImGui::PushID(static_cast<int>(f));
        ImGui::SetNextItemWidth(ancho);
        float v = *r.v;
        if (ImGui::SliderFloat("##v", &v, r.min, r.max, r.formato)) *r.v = redondear(std::clamp(v, r.min, r.max));
        ImGui::PopID();
        return;
    }
    case F_RESTABLECER:
        if (ImGui::Button(tx(TextoId::em_v_restablecer))) restablecer_colores(o);
        return;
    case F_FORMATO: /* RKO (13/11/26 07:29) — T7.22b (C): y, si aún no es lo que se ve, cuándo se aplica */
        selector(f, o->formato ? tx(TextoId::em_v_panoramica) : "4:3"); /* RKO (24/11/26 22:19) — T8.27 (orq): «Panorámica» (antes «16:9»; el .ini no cambia) */
        if ((o->formato != 0) != (M.formato_visto != 0)) {
            ImGui::SameLine();
            ImGui::TextColored(COL_TENUE, "%s", tx(TextoId::em_v_al_seguir));
        }
        return;
    /* RKO (13/11/26 20:51) — T7.24a (A) */
    case F_MARCADOR:
        if (o->formato == 1) {
            selector(f, tx(o->marcador ? TextoId::em_v_estirado : TextoId::em_v_centrado));
            if (M.marcador_visto >= 0 && M.formato_visto == 1 && (o->marcador != 0) != (M.marcador_visto != 0)) {
                ImGui::SameLine();
                ImGui::TextColored(COL_TENUE, "%s", tx(TextoId::em_v_al_seguir));
            }
        } else {
            deshabilitada(f, tx(o->marcador ? TextoId::em_v_estirado : TextoId::em_v_centrado), tx(TextoId::em_v_solo_169));
        }
        return;
    case F_FRANJAS: selector(f, tx(o->franjas ? TextoId::em_v_marco : TextoId::em_v_negras)); return;
    case F_MARCO: {
        const bool serie = std::strcmp(o->marco, "serie") == 0;
        char nombre[64];
        std::snprintf(nombre, sizeof nombre, "%s", serie ? tx(TextoId::em_v_de_serie) : o->marco);
        if (std::strlen(nombre) > 22) std::memcpy(nombre + 19, "...", 4); /* un nombre largo no saca la fila de la ventana */
        if (o->franjas != 1) {
            deshabilitada(f, nombre, tx(TextoId::em_v_con_franjas_marco));
            return;
        }
        selector(f, nombre);
        bool esta = serie;
        for (int k = 0; k < M.n_marcos && !esta; k++) esta = std::strncmp(o->marco, M.marcos[k], sizeof o->marco) == 0;
        if (!esta) { /* el del fichero ya no está en la carpeta: quien lo pinta (B) avisa y deja negras */
            ImGui::SameLine();
            ImGui::TextColored(COL_TENUE, "%s", tx(TextoId::em_v_no_esta));
        }
        return;
    }
    /* RKO (15/11/26 08:16) — T8.3 (B) */
    case F_VOL_GENERAL: case F_VOL_MUSICA: case F_VOL_EFECTOS: { /* T8.17 (C): + efectos; con el sonido apagado, deshabilitado y el porqué al lado */
        int* v = f == F_VOL_GENERAL ? &o->vol_general : f == F_VOL_MUSICA ? &o->vol_musica : &o->vol_efectos;
        int x = *v;
        const bool sonido = hay_sonido();
        const char* nota = !sonido ? tx(TextoId::em_v_sin_sonido) : o->silencio ? tx(TextoId::em_v_silencio) : nullptr;
        ImGui::PushID(static_cast<int>(f));
        float w = ancho; /* con el silencio (o sin sonido), deja sitio para decirlo al lado */
        if (nota != nullptr)
            w = std::max(20.f, std::min(ancho, ImGui::GetContentRegionAvail().x - ImGui::CalcTextSize(nota).x - ImGui::GetStyle().ItemSpacing.x));
        ImGui::SetNextItemWidth(w);
        if (!sonido) ImGui::BeginDisabled();
        if (ImGui::SliderInt("##vol", &x, 0, 100, "%d") && sonido && std::clamp(x, 0, 100) != *v) *v = std::clamp(x, 0, 100), em_sonido_aplicar();
        if (!sonido) ImGui::EndDisabled();
        ImGui::PopID();
        if (nota != nullptr) {
            ImGui::SameLine();
            ImGui::TextColored(COL_TENUE, "%s", nota);
        }
        return;
    }
    case F_SILENCIO: case F_SIN_HUECO: case F_MONO: { /* T8.17 (C): + mono; con el sonido apagado, deshabilitadas y el porqué al lado */
        const bool v = f == F_SILENCIO ? o->silencio : f == F_SIN_HUECO ? o->sin_hueco : o->mono;
        if (hay_sonido()) {
            casilla(f, v);
            return;
        }
        bool b = v;
        ImGui::PushID(static_cast<int>(f));
        ImGui::BeginDisabled();
        ImGui::Checkbox("##c", &b);
        ImGui::EndDisabled();
        ImGui::SameLine();
        ImGui::TextColored(COL_TENUE, "%s", tx(TextoId::em_v_sin_sonido));
        ImGui::PopID();
        return;
    }
    /* RKO (20/11/26 07:00) — T8.17 (C): «Salir»; armado, «¿Seguro?  [Sí, salir]  [No]» */
    case F_SALIR: {
        ImGui::PushID(static_cast<int>(f));
        if (!M.confirmar_salir) {
            if (ImGui::Button(tx(TextoId::em_v_salir))) armar_salir(); /* T8.27 (A): y el foco, a la fila */
            ImGui::SameLine();
            ImGui::TextColored(COL_TENUE, "%s", tx(TextoId::em_v_salir_atajo)); /* RKO (24/11/26 19:37) — T8.27 (A): el atajo, a la vista */
        } else {
            ImGui::AlignTextToFramePadding();
            ImGui::TextColored(COL_ACENTO, "%s", tx(TextoId::em_v_seguro));
            ImGui::SameLine();
            if (ImGui::Button(tx(TextoId::em_v_salir_si))) pedir_salir();
            ImGui::SameLine();
            if (ImGui::Button(tx(TextoId::em_v_salir_no))) M.confirmar_salir = false;
        }
        ImGui::PopID();
        return;
    }
    /* RKO (15/11/26 12:25) — T8.3b (A): los idiomas, cada uno con su nombre; el color, con el suyo en el idioma vigente */
    case F_IDIOMA: selector(f, tx(o->idioma ? TextoId::em_v_idioma_en : TextoId::em_v_idioma_es)); return;
    case F_TEMA: selector(f, tema_txt(o->tema)); return;
    /* RKO (12/12/26 12:48) — T10.10: la pestaña Red */
    case F_RED_ESTE: { /* T10.11b: «nombre · IP» */
        ImGui::AlignTextToFramePadding();
        const char* nombre = o->red_nombre[0] ? o->red_nombre : M.nombre_local;
        if (nombre[0]) {
            ImGui::Text("%.*s", static_cast<int>(sizeof o->red_nombre), nombre);
            ImGui::SameLine();
            ImGui::TextColored(COL_TENUE, "·");
            ImGui::SameLine();
        }
        if (M.ip_local[0]) ImGui::TextColored(COL_ACENTO, "%s", M.ip_local);
        else ImGui::TextColored(COL_TENUE, "%s", tx(TextoId::em_v_red_sin_red));
        return;
    }
    /* RKO (12/12/26 18:17) — T10.11b: la lista de partidas de la LAN */
    case F_RED_LISTA:
        ImGui::AlignTextToFramePadding();
        ImGui::TextColored(COL_TENUE, "%s", tx(M.n_partidas < 0 ? TextoId::em_v_red_sin_red : TextoId::em_v_red_buscando));
        return;
    case F_RED_P0: case F_RED_P1: case F_RED_P2: case F_RED_P3: case F_RED_P4: case F_RED_P5: {
        const int k = static_cast<int>(f) - F_RED_P0;
        if (k >= M.n_partidas) return;
        const EmPartida& p = M.partidas[k];
        char dir[64];
        std::snprintf(dir, sizeof dir, "%s:%d · %s %d", p.ip, p.puerto, tx(TextoId::em_v_red_retardo), p.retardo);
        ImGui::PushID(static_cast<int>(f));
        if (p.casa != 0) {
            ImGui::BeginDisabled();
            ImGui::Button(tx(TextoId::em_v_red_unirse));
            ImGui::EndDisabled();
            ImGui::SameLine();
            const TextoId por = p.casa & 8u ? TextoId::em_v_red_otro_protocolo : p.casa & 1u ? TextoId::em_v_red_otra_version
                              : p.casa & 2u ? TextoId::em_v_red_otra_iso : TextoId::em_v_red_otras_opciones;
            ImGui::TextColored(COL_TENUE, "%s", tx(por));
        } else if (M.confirmar_red == f) {
            ImGui::AlignTextToFramePadding();
            ImGui::TextColored(COL_ACENTO, "%s", tx(TextoId::em_v_seguro));
            ImGui::SameLine();
            if (ImGui::Button(tx(TextoId::em_v_red_unirse))) pedir_red(3);
            ImGui::SameLine();
            if (ImGui::Button(tx(TextoId::em_v_salir_no))) M.confirmar_red = 0;
        } else {
            if (ImGui::Button(tx(TextoId::em_v_red_unirse))) armar_partida(f);
            ImGui::SameLine();
            ImGui::AlignTextToFramePadding();
            ImGui::TextColored(COL_TENUE, "%s", dir);
        }
        ImGui::PopID();
        return;
    }
    case F_RED_PUERTO: {
        ImGui::PushID(static_cast<int>(f));
        ImGui::SetNextItemWidth(ancho);
        int v = o->red_puerto;
        if (ImGui::InputInt("##puerto", &v, 1, 100)) o->red_puerto = std::clamp(v, 1024, 65535);
        ImGui::PopID();
        return;
    }
    case F_RED_RETARDO: {
        ImGui::PushID(static_cast<int>(f));
        ImGui::SetNextItemWidth(ancho);
        int v = o->red_retardo;
        if (ImGui::SliderInt("##retardo", &v, 0, 15, "%d")) o->red_retardo = std::clamp(v, 0, 15);
        ImGui::PopID();
        return;
    }
    case F_RED_CREAR: case F_RED_UNIRSE: {
        const bool crear = f == F_RED_CREAR;
        ImGui::PushID(static_cast<int>(f));
        if (M.confirmar_red == f) {
            ImGui::AlignTextToFramePadding();
            ImGui::TextColored(COL_ACENTO, "%s", tx(TextoId::em_v_seguro));
            ImGui::SameLine();
            if (ImGui::Button(tx(crear ? TextoId::em_v_red_crear : TextoId::em_v_red_unirse))) pedir_red(modo_red(f));
            ImGui::SameLine();
            if (ImGui::Button(tx(TextoId::em_v_salir_no))) M.confirmar_red = 0;
        } else if (!crear && !hay_ip(o)) {
            ImGui::BeginDisabled();
            ImGui::Button(tx(TextoId::em_v_red_unirse));
            ImGui::EndDisabled();
            ImGui::SameLine();
            ImGui::TextColored(COL_TENUE, "%s", tx(TextoId::em_v_red_sin_ip));
        } else if (ImGui::Button(tx(crear ? TextoId::em_v_red_crear : TextoId::em_v_red_unirse))) {
            M.confirmar_red = f;
        }
        ImGui::PopID();
        return;
    }
    case F_RED_IP: {
        ImGui::PushID(static_cast<int>(f));
        if (M.editando == f) { /* con el mando: los cuatro números, el activo resaltado */
            ImGui::AlignTextToFramePadding();
            for (int k = 0; k < 4; k++) {
                char t[16];
                std::snprintf(t, sizeof t, k == M.ip_campo ? "[%d]" : " %d ", o->red_ip[k]);
                if (k > 0) ImGui::SameLine(0.f, 0.f), ImGui::TextUnformatted("."), ImGui::SameLine(0.f, 0.f);
                if (k == M.ip_campo) ImGui::TextColored(COL_ACENTO, "%s", t);
                else ImGui::TextUnformatted(t);
            }
        } else {
            ImGui::SetNextItemWidth(std::max(ancho, 1.6f * ancho));
            int v[4] = {o->red_ip[0], o->red_ip[1], o->red_ip[2], o->red_ip[3]};
            if (ImGui::InputInt4("##ip", v))
                for (int k = 0; k < 4; k++) o->red_ip[k] = std::clamp(v[k], 0, 255);
        }
        ImGui::PopID();
        return;
    }
    case F_NUM: return;
    }
}

void tabla_de_filas(const Fila* fs, int n, int& sel, float ui) {
    const float ancho = ImGui::GetContentRegionAvail().x;
    if (!ImGui::BeginTable("##filas", 2, ImGuiTableFlags_SizingFixedFit)) return;
    ImGui::TableSetupColumn("##etiqueta", ImGuiTableColumnFlags_WidthFixed, ancho * COLUMNA);
    ImGui::TableSetupColumn("##valor", ImGuiTableColumnFlags_WidthStretch);
    for (int i = 0; i < n; i++) {
        ImGui::TableNextRow(0, ImGui::GetFrameHeight());
        const bool es = i == sel && !M.barra; /* T8.27 (A): con el foco en «Salir del port», ninguna */
        if (es) ImGui::TableSetBgColor(ImGuiTableBgTarget_RowBg0, COL_SEL);
        ImGui::TableSetColumnIndex(0);
        const ImVec2 fila0 = ImGui::GetCursorScreenPos(); /* el borde de la fila seleccionada empieza aquí */
        ImGui::AlignTextToFramePadding();
        if (es) ImGui::TextColored(COL_ACENTO, "%s", etiqueta(fs[i]));
        else ImGui::TextUnformatted(etiqueta(fs[i]));
        if (ImGui::IsItemClicked()) sel = i, M.editando = -1, M.barra = false, M.confirmar_salir = false; /* el ratón también selecciona (T8.27, A: y deja la fila de arriba) */
        if (es && M.desplazar) ImGui::SetScrollHereY(0.5f), M.desplazar = false;
        ImGui::TableSetColumnIndex(1);
        control(fs[i], std::min(150.f * ui, ImGui::GetContentRegionAvail().x - 4.f * ui));
        if (es) { /* el borde de la fila seleccionada, dentro del área visible */
            const float x1 = ImGui::GetWindowPos().x + ImGui::GetWindowContentRegionMax().x;
            const float g = std::max(1.f, ui);
            ImGui::GetWindowDrawList()->AddRect(ImVec2(fila0.x + 0.5f * g, fila0.y + 0.5f * g),
                                                ImVec2(x1 - 0.5f * g, fila0.y + ImGui::GetFrameHeight() - 0.5f * g), COL_SEL_BORDE,
                                                3.f * ui, 0, g);
        }
    }
    ImGui::EndTable();
}

/* RKO (24/11/26 19:31) — T8.27 (A): la fila fija de arriba, «Salir del port», como una fila más (etiqueta y control de F_SALIR), resaltada con el foco */
void barra_salir(float ui) {
    const float ancho = ImGui::GetContentRegionAvail().x;
    if (!ImGui::BeginTable("##salir", 2, ImGuiTableFlags_SizingFixedFit)) return;
    ImGui::TableSetupColumn("##etiqueta", ImGuiTableColumnFlags_WidthFixed, ancho * COLUMNA);
    ImGui::TableSetupColumn("##valor", ImGuiTableColumnFlags_WidthStretch);
    ImGui::TableNextRow(0, ImGui::GetFrameHeight());
    const bool es = M.barra;
    if (es) ImGui::TableSetBgColor(ImGuiTableBgTarget_RowBg0, COL_SEL);
    ImGui::TableSetColumnIndex(0);
    const ImVec2 fila0 = ImGui::GetCursorScreenPos();
    ImGui::AlignTextToFramePadding();
    if (es) ImGui::TextColored(COL_ACENTO, "%s", etiqueta(F_SALIR));
    else ImGui::TextUnformatted(etiqueta(F_SALIR));
    if (ImGui::IsItemClicked() && !ea_capturando()) M.barra = true, M.editando = -1;
    ImGui::TableSetColumnIndex(1);
    control(F_SALIR, std::min(150.f * ui, ImGui::GetContentRegionAvail().x - 4.f * ui));
    if (es) {
        const float x1 = ImGui::GetWindowPos().x + ImGui::GetWindowContentRegionMax().x;
        const float g = std::max(1.f, ui);
        ImGui::GetWindowDrawList()->AddRect(ImVec2(fila0.x + 0.5f * g, fila0.y + 0.5f * g),
                                            ImVec2(x1 - 0.5f * g, fila0.y + ImGui::GetFrameHeight() - 0.5f * g), COL_SEL_BORDE, 3.f * ui, 0, g);
    }
    ImGui::EndTable();
}

} // namespace

/* ------------------------------------------------------------------ API (entreno.h) ---- */
extern "C" int em_abierto(void) { return M.abierto ? 1 : 0; }

extern "C" int em_salir_pedido(void) { return M.salir ? 1 : 0; } /* RKO (20/11/26 07:00) — T8.17 (C) */

/* RKO (12/12/26 12:48) — T10.10: la pestaña Red (entreno.h) */
extern "C" void em_red_registrar(const EmRed* r) { g_red = r; }
extern "C" int em_red_pedida(void) { return M.red_pedida; }
extern "C" void em_red_lanzar(void) {
    if (M.red_pedida == 0 || g_red == nullptr || g_red->lanzar == nullptr) return;
    const EntrenoOpciones* o = eo_opciones();
    char ip[20];
    std::snprintf(ip, sizeof ip, "%d.%d.%d.%d", o->red_ip[0], o->red_ip[1], o->red_ip[2], o->red_ip[3]);
    const int modo = M.red_pedida;
    M.red_pedida = 0; /* si no se puede relanzar, lanzar vuelve y el port sigue en la pausa */
    if (modo == 3) { /* RKO (12/12/26 18:17) — T10.11b: la partida de la lista, con su puerto (el de la pestaña puede ser otro) */
        g_red->lanzar(0, M.elegida.ip, M.elegida.puerto, o->red_retardo);
        return;
    }
    g_red->lanzar(modo == 1, modo == 2 ? ip : nullptr, o->red_puerto, o->red_retardo);
}
extern "C" void em_red_prueba(int crear, const char* ip) {
    if (g_red == nullptr || g_red->lanzar == nullptr) return;
    const EntrenoOpciones* o = eo_opciones();
    g_red->lanzar(crear, crear ? nullptr : ip, o->red_puerto, o->red_retardo);
}

extern "C" uint32_t em_cambios(void) { return M.cambios + ea_cambios(); }

/* RKO (15/11/26 08:16) — T8.3 (B): los valores de la pestaña Sonido, a la salida del host (idempotente; au_* no tocan el juego) */
extern "C" void em_sonido_aplicar(void) {
    const EntrenoOpciones* o = eo_opciones();
    au_volumen(o->vol_general, o->vol_musica);
    au_salida_mono(o->mono);            /* T8.17 (C): la opción de salida de B */
    au_volumen_efectos(o->vol_efectos); /* RKO (20/11/26 07:00) — T8.17 (C) */
    au_silencio(o->silencio);
    au_sin_hueco(o->sin_hueco);
} /* y los pasos del asistente (B), que avanzan solos */

extern "C" int em_nav(uint32_t nav) {
    if (!M.abierto) {
        if (nav & EM_SALIR) { /* RKO (24/11/26 19:31) — T8.27 (A): Back+Start mantenidos: la pregunta sola */
            M.abierto = true, M.dialogo = true, M.editando = -1;
            M.confirmar_salir = true;
        } else if (nav & EM_ASIGNAR) {
            M.abierto = true, M.editando = -1;
            M.barra = false; /* T8.27 (A): F8, con el foco en el asistente */
            ir_a_pestana(P_MANDOS);
        } else if (nav & EM_ABRIR) {
            M.abierto = true, M.editando = -1;
            leer_marcos(); /* T7.24a (A) */
            ir_a_pestana(M.ultima); /* RKO (13/11/26 22:01) — T7.24a (sesión con el usuario): F10/START/Back abren en la pestaña en que se cerró (Visor la
                                     * primera vez; ir_a_pestana cae en Visor si ya no está); F8, siempre en Mandos. Antes (T7.21b), siempre en Visor */
            M.barra = true; /* RKO (24/11/26 19:31) — T8.27 (A): con el foco en «Salir del port», la fila fija de arriba */
        } else {
            return 0;
        }
        M.cambios++;
        return 1;
    }
    /* RKO (24/11/26 19:31) — T8.27 (A): la pregunta sola (EM_SALIR con el menú cerrado): A sale; B, Esc, START, F10 o el toque de Back, no; lo demás, nada */
    if (M.dialogo) {
        if (nav == 0) return 1;
        M.cambios++;
        if (nav & EM_ACEPTAR) pedir_salir();
        else if (nav & (EM_VOLVER | EM_ABRIR)) cerrar();
        return 1;
    }
    /* T8.27 (A): Back+Start mantenidos con el menú abierto: la fila de arriba, armada (no mientras el asistente captura: ahí todo es suyo) */
    if ((nav & EM_SALIR) && !ea_capturando()) {
        M.cambios++;
        armar_salir();
        return 1;
    }
    nav &= ~static_cast<uint32_t>(EM_SALIR);
    /* la pestaña Mandos es de B: en cada vuelta (con nav 0 también: avanza con el reloj). T8.27 (A): con el foco en la fila de arriba, el asistente
     * avanza (nav 0) pero las flechas y A son de la fila */
    if ((M.pestana == P_MANDOS && !M.barra) || ea_capturando()) {
        if (ea_nav(nav)) {
            if (nav) M.cambios++;
            return 1;
        }
        if (ea_capturando()) return 1; /* ni cerrar ni cambiar de pestaña mientras captura */
    } else if (M.pestana == P_MANDOS) {
        (void)ea_nav(0);
    }
    if (nav == 0) return 1;
    M.cambios++;
    if (nav & EM_ASIGNAR) {
        /* RKO (12/11/26 20:16) — T7.21b (sesión con el usuario): F8 es un interruptor, como F10: en la pestaña Mandos, cierra (y el juego sigue) */
        M.confirmar_salir = false; /* T8.27 (A) */
        if (M.pestana == P_MANDOS) cerrar();
        else ir_a_pestana(P_MANDOS), M.barra = false;
        return 1;
    }
    if (nav & EM_ABRIR) { /* START, F10 o el toque de Back: cerrar (con «menu» o «asignar» el juego también sigue: entrada_sdl.c, RKO 12/11/26 20:27) */
        cerrar();
        return 1;
    }
    /* RKO (20/11/26 07:00) — T8.17 (C): «Salir del port» armado: A sale; B no (el menú sigue abierto); cualquier otra cosa lo desarma y sigue.
     * T8.27 (A): armado solo con el foco en la fila de arriba */
    if (M.confirmar_salir) {
        if ((nav & EM_ACEPTAR) && M.barra) {
            pedir_salir();
            return 1;
        }
        M.confirmar_salir = false;
        if (nav & EM_VOLVER) return 1;
    }
    /* RKO (12/12/26 12:48) — T10.10: «Crear» / «Unirse» armada: A confirma (relanza); B no (el menú sigue abierto); lo demás la desarma y sigue */
    if (M.confirmar_red != 0) {
        if (nav & EM_ACEPTAR) {
            pedir_red(modo_red(M.confirmar_red)); /* T10.11b: + la partida de la lista */
            return 1;
        }
        M.confirmar_red = 0;
        if (nav & EM_VOLVER) return 1;
    }
    /* T10.10: la IP con el mando: izquierda/derecha el número, arriba/abajo su valor (en anillo), A o B terminan */
    if (M.editando == F_RED_IP) {
        EntrenoOpciones* o = eo_mutables();
        if (nav & (EM_ACEPTAR | EM_VOLVER)) {
            M.editando = -1;
            return 1;
        }
        if (nav & EM_IZQ) M.ip_campo = (M.ip_campo + 3) % 4;
        if (nav & EM_DER) M.ip_campo = (M.ip_campo + 1) % 4;
        const int d = (nav & EM_ARRIBA ? 1 : 0) - (nav & EM_ABAJO ? 1 : 0);
        if (d != 0) o->red_ip[M.ip_campo] = (o->red_ip[M.ip_campo] + d + 256) % 256;
        if (nav & (EM_PESTANA_ANT | EM_PESTANA_SIG)) M.editando = -1; /* y sigue: cambia de pestaña */
        else return 1;
    }
    if (M.editando >= 0) { /* un color con el mando: arriba/abajo el canal, izquierda/derecha el valor, A o B terminan */
        EoColor* c = color_de(eo_mutables(), static_cast<Fila>(M.editando));
        if (nav & (EM_ACEPTAR | EM_VOLVER)) {
            M.editando = -1;
            return 1;
        }
        if (nav & EM_ARRIBA) M.canal = (M.canal + 3) % 4;
        if (nav & EM_ABAJO) M.canal = (M.canal + 1) % 4;
        const int d = (nav & EM_DER ? PASO_COLOR : 0) - (nav & EM_IZQ ? PASO_COLOR : 0);
        if (d != 0 && c != nullptr) {
            uint8_t* v = M.canal == 0 ? &c->r : M.canal == 1 ? &c->g : M.canal == 2 ? &c->b : &c->a;
            *v = static_cast<uint8_t>(std::clamp(static_cast<int>(*v) + d, 0, 255));
        }
        if (nav & (EM_PESTANA_ANT | EM_PESTANA_SIG)) M.editando = -1; /* y sigue: cambia de pestaña */
        else return 1;
    }
    if (nav & EM_VOLVER) {
        cerrar();
        return 1;
    }
    if (nav & EM_PESTANA_ANT) pestana_vecina(-1);
    if (nav & EM_PESTANA_SIG) pestana_vecina(+1);
    if (nav & (EM_PESTANA_ANT | EM_PESTANA_SIG)) return 1;
    const Fila* fs = nullptr;
    const int n = filas(M.pestana, &fs);
    /* RKO (24/11/26 19:31) — T8.27 (A): la fila fija de arriba: A la arma; abajo, a la primera fila de la pestaña; arriba, a la última (en Mandos, al asistente) */
    if (M.barra) {
        if (nav & EM_ACEPTAR) {
            M.confirmar_salir = true;
        } else if (nav & (EM_ARRIBA | EM_ABAJO)) {
            M.barra = false, M.desplazar = true;
            if (n > 0) M.sel[M.pestana] = nav & EM_ABAJO ? 0 : n - 1;
        }
        return 1;
    }
    if (n == 0) { /* Mandos, con flechas que el asistente no usa: arriba vuelve a la fila de arriba */
        if (nav & EM_ARRIBA) M.barra = true;
        return 1;
    }
    int& sel = M.sel[M.pestana];
    sel = std::clamp(sel, 0, n - 1);
    /* T8.27 (A): de la primera fila, arriba va a «Salir del port»; de la última, abajo también (antes daban la vuelta) */
    if (nav & EM_ARRIBA) {
        if (sel == 0) M.barra = true;
        else sel--, M.desplazar = true;
    } else if (nav & EM_ABAJO) {
        if (sel == n - 1) M.barra = true;
        else sel++, M.desplazar = true;
    }
    if (M.barra) return 1;
    if (nav & EM_IZQ) cambiar(fs[sel], -1);
    if (nav & EM_DER) cambiar(fs[sel], +1);
    if (nav & EM_ACEPTAR) cambiar(fs[sel], 0);
    return 1;
}

extern "C" void em_dibujar(const SobreMarco* m) {
    if (!M.abierto || m == nullptr || ImGui::GetCurrentContext() == nullptr) return;
    if (M.pestana == P_RED && !M.dialogo) red_refrescar(); /* RKO (12/12/26 18:17) — T10.11b: una vuelta de la búsqueda por frame dibujado */
    const float ui = m->ui;
    /* RKO (12/11/26 20:53) — T7.21b (sesión): ¿franjas laterales donde cabe el panel? (el umbral de visor_paneles.cpp: 80 px lógicos) */
    M.con_franjas = m->img_x >= 80.f * ui && m->win_w - (m->img_x + m->img_w) >= 80.f * ui;
    M.formato_visto = sm_ancha(m); /* RKO (13/11/26 07:29) — T7.22b (C) */
    M.marcador_visto = sm_ancha(m) && !m->frame_menu ? (m->hud_estirado ? 1 : 0) : -1; /* RKO (13/11/26 20:51) — T7.24a (A) */
    ImFont* fuente = iz_fuente();
    const float escala_texto = TEXTO * ui / iz_fuente_px();
    /* RKO (24/11/26 19:31) — T8.27 (A): la pregunta sola (M.dialogo), una ventanita (ANCHO_DIALOGO × ALTO_DIALOGO) en el mismo sitio */
    const float w = std::min((M.dialogo ? ANCHO_DIALOGO : ANCHO) * ui, m->img_w - 2.f * MARGEN * ui),
                h = std::min((M.dialogo ? ALTO_DIALOGO : ALTO) * ui, m->img_h - 2.f * MARGEN * ui);
    ImGui::SetNextWindowPos(ImVec2(std::floor(m->img_x + m->img_w * 0.5f), std::floor(m->img_y + m->img_h * 0.5f)), ImGuiCond_Always,
                            ImVec2(0.5f, 0.5f));
    ImGui::SetNextWindowSize(ImVec2(std::floor(w), std::floor(h)), ImGuiCond_Always);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(10.f * ui, 8.f * ui));
    ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(4.f * ui, 2.f * ui));
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(5.f * ui, 3.f * ui));
    ImGui::PushStyleVar(ImGuiStyleVar_ItemInnerSpacing, ImVec2(4.f * ui, 3.f * ui));
    ImGui::PushStyleVar(ImGuiStyleVar_CellPadding, ImVec2(4.f * ui, 1.5f * ui));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 6.f * ui);
    ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 3.f * ui);
    ImGui::PushStyleVar(ImGuiStyleVar_GrabMinSize, 8.f * ui);
    ImGui::PushStyleVar(ImGuiStyleVar_GrabRounding, 2.f * ui);
    ImGui::PushStyleVar(ImGuiStyleVar_ScrollbarSize, 8.f * ui);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, std::max(1.f, ui));
    constexpr int N_ESTILOS = 11;
    const TemaColores& tema = tema_actual(); /* RKO (15/11/26 12:18) — T8.3b (B) */
    ImGui::PushStyleColor(ImGuiCol_WindowBg, ImGui::ColorConvertU32ToFloat4(COL_FONDO));
    ImGui::PushStyleColor(ImGuiCol_Border, ImGui::ColorConvertU32ToFloat4(COL_BORDE));
    ImGui::PushStyleColor(ImGuiCol_FrameBg, COL_CONTROL);
    /* RKO (15/11/26 12:18) — T8.3b (B): lo que antes salía del estilo de serie de ImGui (con «gris», esos mismos valores: tema.cpp) */
    const struct {
        ImGuiCol id;
        const TemaColor& c;
    } de_imgui[] = {{ImGuiCol_FrameBgHovered, tema.control_encima}, {ImGuiCol_FrameBgActive, tema.control_activo},
                    {ImGuiCol_CheckMark, tema.marca},               {ImGuiCol_SliderGrab, tema.agarre},
                    {ImGuiCol_SliderGrabActive, tema.agarre_activo}, {ImGuiCol_Button, tema.boton},
                    {ImGuiCol_ButtonHovered, tema.boton_encima},    {ImGuiCol_ButtonActive, tema.boton_activo},
                    {ImGuiCol_Header, tema.cabecera},               {ImGuiCol_HeaderHovered, tema.cabecera_encima},
                    {ImGuiCol_HeaderActive, tema.cabecera_activa},  {ImGuiCol_Separator, tema.separador}};
    for (const auto& c : de_imgui) ImGui::PushStyleColor(c.id, v4(c.c));
    constexpr int N_COLORES = 3 + 12;
    ImGui::SetNextWindowBgAlpha(OPACIDAD);
    if (fuente != nullptr) ImGui::PushFont(fuente);
    const ImGuiWindowFlags banderas = ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove |
                                      ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoScrollbar |
                                      ImGuiWindowFlags_NoNav;
    /* RKO (15/11/26 12:25) — T8.3b (A): sin el «Menú de entrenamiento» de antes de «###» (no se ve: NoTitleBar; el id de ImGui es el mismo) */
    if (ImGui::Begin("###scon4_entreno", nullptr, banderas)) {
        ImGui::SetWindowFontScale(TEXTO_TITULO * ui / iz_fuente_px());
        ImGui::TextUnformatted(tx(M.dialogo ? TextoId::em_d_salir : TextoId::em_titulo)); /* (sin número de frame: el del rótulo de la pausa es otro, el de la fila parada) */
        ImGui::SetWindowFontScale(escala_texto);
        if (M.dialogo) { /* RKO (24/11/26 19:31) — T8.27 (A): «¿Salir del port?», qué hace, [Sí, salir] [No] (ratón o pantalla táctil) y A / B en el pie */
            ImGui::Separator();
            ImGui::PushTextWrapPos(0.f);
            ImGui::TextUnformatted(tx(TextoId::em_a_salir));
            ImGui::PopTextWrapPos();
            ImGui::Spacing();
            if (ImGui::Button(tx(TextoId::em_v_salir_si))) pedir_salir();
            ImGui::SameLine();
            if (ImGui::Button(tx(TextoId::em_v_salir_no))) cerrar();
            ImGui::Separator();
            ImGui::SetWindowFontScale(TEXTO_PIE * ui / iz_fuente_px());
            ImGui::TextColored(COL_ACENTO, "%s", tx(TextoId::em_pie_salir));
        } else {
            barra_salir(ui); /* RKO (24/11/26 19:31) — T8.27 (A): «Salir del port», la fila fija de arriba (antes, T8.17: un botón de ratón a la derecha del título) */
            /* las pestañas: botones (el clic cambia al momento, igual que LB/RB) */
            int ps[P_NUM];
            const int np = pestanas(ps);
            for (int i = 0; i < np; i++) {
                const bool es = ps[i] == M.pestana;
                ImGui::PushStyleColor(ImGuiCol_Button, es ? COL_PESTANA_SEL : COL_PESTANA);
                if (i > 0) ImGui::SameLine(0.f, 3.f * ui);
                /* T8.3b (A): «nombre##pN»: el id del botón no cambia con el idioma */
                char et[64];
                std::snprintf(et, sizeof et, "%s##p%d", tx(NOMBRE_PESTANA[ps[i]]), ps[i]);
                if (ImGui::Button(et, ImVec2(0.f, 0.f)) && !ea_capturando()) {
                    if (ps[i] != M.pestana) ir_a_pestana(ps[i]);
                }
                ImGui::PopStyleColor();
            }
            ImGui::Separator();
            /* el contenido, con barra si no cabe; el pie, abajo */
            const float pie = 2.f * (TEXTO_PIE * ui + 3.f * ui) + 6.f * ui;
            if (ImGui::BeginChild("##contenido", ImVec2(0.f, -pie), ImGuiChildFlags_None, ImGuiWindowFlags_NoNav)) {
                /* (la escala del texto la hereda de la ventana: SetWindowFontScale aquí la multiplicaría otra vez) */
                if (M.pestana == P_MANDOS) {
                    ea_dibujar(m);
                } else {
                    const Fila* fs = nullptr;
                    const int n = filas(M.pestana, &fs);
                    M.sel[M.pestana] = std::clamp(M.sel[M.pestana], 0, std::max(0, n - 1));
                    if (n > 0) tabla_de_filas(fs, n, M.sel[M.pestana], ui);
                }
            }
            ImGui::EndChild();
            ImGui::Separator();
            ImGui::SetWindowFontScale(TEXTO_PIE * ui / iz_fuente_px());
            const Fila* fs = nullptr;
            const int n = filas(M.pestana, &fs);
            if (M.editando == F_RED_IP) /* T10.10 */
                ImGui::TextColored(COL_ACENTO, "%s", ayuda(F_RED_IP));
            else if (M.editando >= 0)
                ImGui::TextColored(COL_ACENTO, "%s", tx(TextoId::em_pie_color));
            else if (M.confirmar_salir) /* T8.17 (C) */
                ImGui::TextColored(COL_ACENTO, "%s", tx(TextoId::em_pie_salir));
            else if (M.barra) /* RKO (24/11/26 19:31) — T8.27 (A): el foco en la fila de arriba */
                ImGui::TextColored(COL_TENUE, "%s", ayuda(F_SALIR));
            else if (n > 0)
                ImGui::TextColored(COL_TENUE, "%s", ayuda(fs[std::clamp(M.sel[M.pestana], 0, n - 1)]));
            else /* Mandos: las indicaciones son del asistente */
                ImGui::TextColored(COL_TENUE, "%s", tx(TextoId::em_pie_mandos));
            const char* teclas = tx(TextoId::em_pie_teclas);
            const char* sin = eo_cambiado() ? tx(TextoId::em_pie_sin_guardar) : "";
            /* la ruta del fichero, recortada por la izquierda si no cabe */
            const float cabe = ImGui::GetContentRegionAvail().x - ImGui::CalcTextSize(teclas).x - ImGui::CalcTextSize(sin).x;
            const char* r = eo_ruta();
            const char* ruta = r;
            while (*ruta && ImGui::CalcTextSize(ruta).x + ImGui::CalcTextSize("...").x > cabe) {
                ruta++;
                while ((static_cast<unsigned char>(*ruta) & 0xC0) == 0x80) ruta++; /* sin partir un carácter UTF-8 */
            }
            char pie_txt[1200];
            std::snprintf(pie_txt, sizeof pie_txt, "%s%s%s%s", teclas, ruta != r ? "..." : "", ruta, sin);
            ImGui::TextColored(COL_TENUE, "%s", pie_txt);
        } /* T8.27 (A): !M.dialogo */
    }
    ImGui::End();
    if (fuente != nullptr) ImGui::PopFont();
    ImGui::PopStyleColor(N_COLORES);
    ImGui::PopStyleVar(N_ESTILOS);
}
