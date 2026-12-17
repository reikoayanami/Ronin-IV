/* RKO (12/11/26 18:30) — T7.21b: el menú de entrenamiento del port y sus opciones (ADR 006 punto 16b; docs/f7/visor-imagen.md;
 * docs/manual/entrenamiento.html, «Nuestro entrenamiento»). CONTRATO del orquestador, escrito antes de repartir el tramo: quien
 * necesite cambiarlo lo avisa ANTES en build/t721b/AVISOS.md.
 *
 * DECISIONES DEL USUARIO (12/11/26):
 *  - El menú (y el asistente de asignar botones) se abre DENTRO de la pausa del port (toque de Back o F1): en la pausa, START (o
 *    F10 en el teclado) abre el menú; F8 («asignar») lo abre directamente en el asistente. Se navega con el mando (cruceta/stick,
 *    A acepta, B vuelve, LB/RB cambian de pestaña) o con teclado y ratón. Cerrar el menú deja el port en pausa.
 *  - Contenido: capas y colores, rastro de los frames activos, asistente de mando. NADA de cámara lenta.
 *  - Un sitio preparado para «Formato de pantalla 4:3 / 16:9» que solo aparece cuando exista el 16:9 (se decide en T7.22):
 *    eo_formato_disponible() devuelve 0 hasta entonces y el menú no enseña la entrada.
 *  - Paneles en ventana 4:3 (sin franjas): modo compacto (una línea por jugador bajo las barras de vida; el panel entero, en la pausa).
 *  - Las cajas y esferas se ocultan cuando el JUEGO tiene abierto su menú de pausa; los acompañantes van ocultos por defecto y, si se
 *    enseñan, con la etiqueta «acomp. N · nombre» (no «PN», que parece un jugador).
 *
 * REGLAS (las de sobre.h siguen valiendo): solo lectura del juego; solo en la ventana (nunca en el EFB ni en las capturas); sin
 * activar nada, todo como en T7.21a; todo en el hilo principal y en la pila del host. Mientras el menú está abierto el juego está en
 * la pausa del port: lo que se pulse en el menú NUNCA llega al juego, tampoco al cerrar el menú o al seguir (se traga hasta soltar,
 * como los atajos «en_pausa:» de T7.4).
 *
 * QUIÉN (build/t721b/REGLAS.md):
 *   A  entreno_opciones.cpp  las opciones (struct, valores por defecto, fichero, entorno)        eo_*
 *   A  entreno_menu.cpp      el menú en ImGui, su navegación y su enganche en la pausa          em_*
 *   B  asistente en pantalla (la máquina de estados de `scon4-mando asignar`, compartida con la orden de terminal)   ea_*
 *   C  visor_sobre.cpp / visor_paneles.cpp / interfaz.cpp: rastro de activos, ocultar con los menús del juego, modo compacto,
 *      acompañantes; LEEN eo_opciones() en vez de sus constantes */
#ifndef SCON4_GFX_ENTRENO_H
#define SCON4_GFX_ENTRENO_H

#include <stdint.h>

/* RKO (08/12/26 15:54) — T9.16a (B): la Vita lleva la sección [imagen] (EntrenoOpciones.res_alto/ss/msaa; port/src/vita/vita_opciones.h) */
#if defined(__vita__) && !defined(EO_IMAGEN)
#define EO_IMAGEN 1
#endif

#ifdef __cplusplus
extern "C" {
#endif

/* ------------------------------------------------------------------ A: entreno_opciones.cpp ---- */
/* Las opciones del entrenamiento. Fichero: SCON4_ENTRENO_INI=RUTA o, por defecto, ~/.config/scon4/entreno.ini (INI propio, legible,
 * con comentarios; se reescribe al cerrar el menú SOLO si algo cambió, conservando los comentarios). Precedencia: valores por
 * defecto < fichero < entorno (SCON4_VENTANA_VISOR y SCON4_VENTANA_TARJETAS de T7.21a mandan sobre el fichero al arrancar).
 * Las PRUEBAS nunca usan el fichero del usuario: siempre SCON4_ENTRENO_INI con una ruta propia. Sin fichero ni entorno, los
 * valores por defecto dan exactamente lo de T7.21a (salvo lo que el usuario cambió a propósito: acompañantes ocultos, compacto en
 * 4:3 y ocultar con los menús del juego). */
typedef struct EoColor { uint8_t r, g, b, a; } EoColor;

typedef struct EntrenoOpciones {
    unsigned capas;            /* VISOR_CAPA_* (cajas 1, panel 2, historial 4) */
    int tarjetas;              /* tarjetas del mando: -1 = automático (con fuente «vivo»), 0, 1 */
    EoColor jugador[4];        /* P1-P4: esferas, tarjetas, cabecera del panel (por defecto, los de visor2d) */
    EoColor caja_golpea;       /* caja que golpea (rojo) */
    EoColor caja_ocupada;      /* caja ocupada (naranja) */
    float relleno_esferas;     /* 0-1: opacidad del relleno de las esferas (0 = solo trazo) */
    float grosor;              /* multiplicador del trazo de cajas y esferas (0,5-3) */
    float escala_panel;        /* multiplicador del tamaño del panel y del historial (0,6-1,5) */
    int esferas_apagadas;      /* 1 = pintar en gris las esferas desactivadas; 0 = no pintarlas */
    int rastro;                /* rastro de los frames activos del último golpe: 0 apagado, 1 encendido */
    int rastro_frames;         /* cuántos frames activos se dibujan como mucho (1-30) */
    int acompanantes;          /* 0 = ocultos (por defecto); 1 = visibles, con la etiqueta «acomp.» */
    int ocultar_con_menus;     /* 1 (por defecto) = cajas y esferas ocultas mientras el juego tiene su menú de pausa abierto */
    int compacto_43;           /* 1 (por defecto) = sin franjas, panel compacto de una línea; 0 = el panel entero de T7.21a */
    int formato;               /* 0 = 4:3, 1 = 16:9 (RKO 13/11/26 07:31 — T7.22b (C): [pantalla] formato y, por encima, SCON4_VENTANA_FORMATO; lo
                                  aplican gxtrad y aurora al empezar el siguiente frame del juego; pestaña Pantalla del menú) */
    /* RKO (13/11/26 19:10) — T7.23 (A): las capas nuevas del visor (build/t723/AVISOS.md, 11:14), opciones y no bits de `capas` (no cambian «todo»,
     * F3-F5 ni iz_capas): se pintan con la capa de cajas encendida. Por defecto apagadas (todo como antes). */
    int proyectiles;           /* [visor] proyectiles: las cajas de los proyectiles (kunais, shuriken, técnicas a distancia) */
    EoColor proyectil_golpea;  /* [colores] proyectil_golpea: su caja cuando puede golpear (a = opacidad del relleno); si no, la del dueño */
    /* RKO (13/11/26 19:24) — T7.23 (B): el rango de agarre (visor_data.h, VisorAgarre), con la capa de cajas; por defecto apagado */
    int agarres;               /* [visor] agarres: el sector del rango de agarre de cada luchador y si su agarre conectaría ahora */
    EoColor agarre_rango;      /* [colores] agarre_rango: el sector cuando el agarre NO conectaría (a = opacidad del relleno) */
    EoColor agarre_conecta;    /* [colores] agarre_conecta: el sector cuando conectaría si lo pide ahora (a = opacidad del relleno) */
    /* RKO (13/11/26 20:47) — T7.24a (A): la pestaña Pantalla, decisiones del usuario del 13/11/26 (build/t724a/REGLAS.md, «Contrato»). Las escribe A
     * (fichero, entorno y menú); B y gxtrad/aurora solo las leen con eo_opciones(). */
    int marcador;              /* [pantalla] marcador = centrado | estirado (SCON4_VENTANA_MARCADOR). 0 = centrado (por defecto): el HUD del
                                  juego en el 4:3 central; 1 = estirado: en el combate a 16:9 el HUD se estira con la imagen hasta los
                                  bordes (el truco panorámico de Dolphin). Solo en 16:9 y solo fuera de los frames de MENÚ. Se aplica
                                  al empezar el siguiente frame del juego, como el formato */
    int franjas;               /* [pantalla] franjas = marco | negras (SCON4_VENTANA_FRANJAS). 0 = negras, 1 = marco decorativo en las
                                  bandas. Por defecto: marco con la ventana visible y negras con la oculta (eo_franjas_defecto). Solo
                                  dibujo de la ventana: se aplica al momento */
    char marco[64];            /* [pantalla] marco = serie | <fichero>: «serie» (el de serie, generado por el port; por defecto) o el
                                  nombre de un PNG de la carpeta eo_marcos_dir(). Se aplica al momento */
    /* RKO (15/11/26 08:14) — T8.3 (B): la pestaña Sonido, sección [sonido] del entreno.ini (build/t83/REGLAS.md, «Trabajo de B» 2; ADR 007).
     * Solo cambian lo que suena en el host (port/include/audio/salida.h: au_volumen, au_silencio, au_sin_hueco), nunca la simulación;
     * el menú las aplica al momento (em_sonido_aplicar). Sin fichero, 100 / 100 / no / no. */
    int vol_general;           /* [sonido] volumen = 0-100 (por defecto 100): el volumen general del port */
    int vol_musica;            /* [sonido] musica = 0-100 (por defecto 100): la música (el DVD-stream); multiplica al general */
    int silencio;              /* [sonido] silencio = si | no (por defecto no): todo callado, sin perder los volúmenes */
    int sin_hueco;             /* [sonido] sin_hueco = si | no (por defecto no = fiel: el hueco de 1-2 s de la consola al repetir una pista).
                                  «si»: la pista que vuelve a empezar suena seguida (lo absorbe el host; la simulación no cambia) */
    /* RKO (20/11/26 06:59) — T8.17 (C): el volumen de los efectos de MusyX (golpes, especiales, voces), junto al de la música; solo en el host
     * (audio/salida.h: au_volumen_efectos), nunca en la simulación ni en el WAV. Sin fichero, 100. */
    int vol_efectos;           /* [sonido] efectos = 0-100 (por defecto 100): los efectos; multiplica al general */
    int mono;                  /* [sonido] mono = si | no (por defecto no = estéreo, lo de la consola): «si», (L+R)/2 solo en el dispositivo
                                  (au_salida_mono de B: para un altavoz o un oído); el WAV sigue en estéreo */
    /* RKO (06/12/26 17:47) — T9.14 (A): «sonido reducido» (audio/salida.h: au_sonido_reducido; lo leerá el menú de T9.16). Sin fichero, no. */
    int reducido;              /* [sonido] reducido = si | no (por defecto no = completo): «si», sin la reverb ni el eco del host y con los
                                  remuestreos lineales (menos CPU: para la Vita); solo lo que suena, nunca la simulación */
    /* RKO (15/11/26 12:25) — T8.3b (A): la pestaña Interfaz, sección [interfaz] del entreno.ini (build/t83b/REGLAS.md). Solo la ventana del port;
     * se aplican al momento. Por encima del fichero, SCON4_VENTANA_IDIOMA=es|en y SCON4_VENTANA_TEMA=<color> (como las demás). */
    int idioma;                /* [interfaz] idioma = es | en (por defecto es): 0 = Español, 1 = English (textos.h: Idioma; tx_idioma lo
                                  fijan eo_cargar y el menú). Toda la interfaz del port; no el texto del juego ni la terminal */
    int tema;                  /* [interfaz] color = gris | azul | verde | amarillo | rojo | naranja | rosa (por defecto gris = el aspecto
                                  de hoy): 0-6 en ese orden (tema.h de B: Tema). El menú F10 y el asistente de mandos */
    /* RKO (12/12/26 12:46) — T10.10 (F10, red local; ADR 009): la pestaña Red, sección [red] del entreno.ini. Solo la recuerdan: la partida en red la arranca el
     * menú relanzando el port (em_red_*). */
    int red_puerto;            /* [red] puerto = 1024-65535 (por defecto 7654, RED_PUERTO_DEFECTO): el UDP del que crea, y al que se une el otro */
    int red_retardo;           /* [red] retardo = 0-15 (por defecto 2): los frames de retardo; manda el del que crea */
    int red_ip[4];             /* [red] ultima_ip = A.B.C.D | ninguna (por defecto ninguna = 0.0.0.0): la IP a la que se unió la última vez */
    char red_nombre[32];       /* RKO (12/12/26 18:17) — T10.11b: [red] nombre = auto | texto (por defecto auto = «» = el del sistema): el de este PC
                                  para el otro jugador (lista de partidas y saludo); UTF-8, menos de 32 bytes, sin «#», «;» ni «=» */
#ifdef EO_IMAGEN
    /* RKO (08/12/26 15:54) — T9.16a (B): la sección [imagen] de la Vita (port/src/vita/vita_opciones.h). SOLO con EO_IMAGEN (la Vita la define sola, arriba;
     * en el PC solo la prueba test_vita_opciones): el PC no tiene estos campos ni las claves, así que su objeto y su entreno.ini no cambian. */
    int res_alto;              /* [imagen] resolucion = 544 | 480 | 272 (por defecto 544): el alto del EFB físico; el ancho, del aspecto */
    int ss;                    /* [imagen] ss = 1 | 2 (por defecto 1): el supermuestreo de una muestra (cfg.ss de gxgl) */
    int msaa;                  /* [imagen] msaa = no | 2x | 4x (por defecto no): 0, 2 o 4; vitaGL lo fija al arrancar */
#endif
} EntrenoOpciones;

/* Lee entorno y fichero (desde iz_iniciar, antes de cualquier efecto). 0 = bien; -1 con mensaje si un valor está mal escrito
 * (un fichero que no existe NO es un error: valores por defecto). */
int eo_cargar(void);
/* Las opciones vigentes (nunca NULL). Quien dibuja las lee cada frame; solo el menú las cambia (eo_mutables). */
const EntrenoOpciones* eo_opciones(void);
EntrenoOpciones* eo_mutables(void);
/* Guarda si algo cambió desde la última carga o guardado. 0 = bien o nada que guardar; -1 con mensaje (no aborta). */
int eo_guardar(void);
/* Valores por defecto (para el botón «restablecer» del menú y las pruebas). */
void eo_por_defecto(EntrenoOpciones* o);
/* 0 hasta T7.22; 1 desde T7.22b (RKO 13/11/26 07:31, C): el menú enseña la pestaña Pantalla y entreno.ini acepta «16:9». */
int eo_formato_disponible(void);
/* RKO (13/11/26 10:52) — T7.22b (sesión): el formato si entreno.ini y el entorno no lo dicen (16:9 con la ventana visible, 4:3 oculta; interfaz.cpp) */
void eo_formato_defecto(int f);
#ifdef EO_IMAGEN
/* RKO (08/12/26 17:51) — T9.16a (A): la Vita, .ini con errores: todo por defecto, como si el fichero estuviera vacío (vita_opciones.c vo_cargar) */
void eo_olvidar_fichero(void);
#endif
#if defined(EO_IMAGEN) && defined(MV_APP)
/* RKO (11/12/26 06:41) — T9.18b (B): (B1 de R en T9.18a) la resolución interna por defecto de la app: 480 en la Vita de mano, 544 en la PSTV
 * (272 también vale); la fija app_b.c antes de vo_cargar; una línea «resolucion» del entreno.ini manda (entreno_opciones.cpp). */
void eo_res_defecto(int alto);
#endif
/* RKO (12/11/26 18:38) — T7.21b (A): (avisado en build/t721b/AVISOS.md) la ruta del fichero (SCON4_ENTRENO_INI o la de serie; para el pie
 * del menú y los mensajes) y si hay algo que eo_guardar escribiría (el menú enseña «sin guardar»). */
const char* eo_ruta(void);
int eo_cambiado(void);
/* RKO (13/11/26 20:47) — T7.24a (A): las franjas por defecto si entreno.ini y el entorno no lo dicen (1 = marco con la ventana visible, 0 = negras con la
 * oculta; lo pide interfaz.cpp como eo_formato_defecto). */
void eo_franjas_defecto(int f);
/* RKO (13/11/26 20:47) — T7.24a (A): la carpeta de los marcos, con «/» al final: SCON4_MARCOS_DIR o ~/.config/scon4/marcos/ (nunca NULL; la crea nadie:
 * si no existe, solo está el de serie). eo_marcos_lista: los ficheros *.png de la carpeta, por orden alfabético, en «nombres»
 * (n entradas de 64 bytes); devuelve cuántos hay (puede ser más que n: solo se copian n). Los usa el menú («Marco», ←/→) y B. */
const char* eo_marcos_dir(void);
int eo_marcos_lista(char (*nombres)[64], int n);
/* RKO (15/11/26 12:25) — T8.3b (A): cuántos colores temáticos hay (EntrenoOpciones.tema: 0 … EO_TEMAS-1) y el nombre del INI de cada uno («gris»…) */
#define EO_TEMAS 7
const char* eo_tema_nombre(int tema);

/* ------------------------------------------------------------------ A: entreno_menu.cpp ---- */
/* Navegación que entrega la entrada durante la pausa (flancos de este frame de pausa, de cualquier mando conectado o del teclado). */
enum {
    EM_ARRIBA = 1, EM_ABAJO = 2, EM_IZQ = 4, EM_DER = 8,
    EM_ACEPTAR = 16, EM_VOLVER = 32, EM_PESTANA_ANT = 64, EM_PESTANA_SIG = 128,
    EM_ABRIR = 256,      /* START en la pausa o F10 */
    EM_ASIGNAR = 512,    /* F8 («asignar»): abrir directamente en el asistente */
    EM_SALIR = 1024      /* RKO (24/11/26 19:28) — T8.27 (A): Back+Start mantenidos ≈ 2 s («salir»): con el menú cerrado, «¿Salir del port?» solo (A sí / B no);
                          * con él abierto, la fila «Salir del port» de arriba, armada */
};
/* ¿Está abierto? Mientras lo esté, la pausa del port no sigue ni avanza con sus atajos (toque de Back, RB/F2): los consume el menú. */
int em_abierto(void);
/* Una vuelta de la pausa: abre/cierra y navega con `nav` (EM_*). Devuelve 1 si el menú consumió la entrada. */
int em_nav(uint32_t nav);
/* Dibuja el menú (ventana de ImGui centrada sobre la imagen) entre el NewFrame y el fin del frame de ImGui. */
struct SobreMarco;
void em_dibujar(const struct SobreMarco* m);
/* RKO (12/11/26 18:48) — T7.21b (A): (avisado en AVISOS.md) cuántas navegaciones ha atendido el menú (abrir, cerrar, mover, cambiar): la capa
 * de interfaz compone otra _pausa_sobre.png de la misma imagen parada cuando cambia (pruebas: una composición por paso). */
uint32_t em_cambios(void);
/* RKO (15/11/26 08:14) — T8.3 (B): manda a la salida de sonido del host (audio/salida.h) los valores vigentes de la pestaña Sonido: volúmenes,
 * silencio y «sin hueco». El menú lo hace solo al cambiarlos; scon4-core lo llama una vez al arrancar, tras eo_cargar (ventana_abrir)
 * y au_abrir. Las au_* aceptan llamadas en cualquier momento (con el sonido apagado no hacen nada). */
void em_sonido_aplicar(void);
/* RKO (20/11/26 06:59) — T8.17 (C): «Salir del port» (pestaña Interfaz y botón del título; petición del usuario): 1 desde que el usuario lo confirma en el
 * menú (que ya se ha cerrado y guardado entreno.ini). Quien lleva la pausa (interfaz.cpp, oyente de entrada_sdl) lo mira en cada vuelta y sale
 * con exit(0), el mismo camino que cerrar la ventana: atexit vuelca la tarjeta (os/tarjeta.c; nunca una escritura a medias), cierra el WAV y
 * el dispositivo de audio, la ventana y los informes. */
int em_salir_pedido(void);
/* RKO (24/11/26 19:28) — T8.27 (A): «Salir del port» desde el mando (petición del usuario al jugar en T8.26). El fallo: con el mando no se llegaba a ningún
 * «Salir» visible (el botón del título era solo de ratón, NoNav; la fila estaba al final de la 2.ª pestaña). Ahora: (a) una FILA FIJA ARRIBA,
 * en todas las pestañas, con el foco al abrir con el toque de Back / START / F10 (toque de Back → A → A sale); arriba/abajo pasan de ella a las
 * filas de la pestaña y vuelven; (b) EM_SALIR (Back+Start mantenidos) abre la pregunta sola. Confirmar = A (o Intro); no = B (o Esc). */
/* RKO (12/12/26 12:48) — T10.10 (F10, red local; ADR 009): la pestaña Red. Solo existe si scon4-core la registra (con la red compilada y sin
 * estar ya en red: en red no hay pausa ni menú). Crear / Unirse, confirmados, cierran el menú (guardan entreno.ini: [red]) y quedan pedidos,
 * como «Salir del port»: el oyente de la pausa (interfaz.cpp) llama entonces a em_red_lanzar, que llama a `lanzar` con lo de [red]. `lanzar`
 * relanza el port (core/red_menu.c) y no vuelve; si vuelve (no se pudo), el port sigue en la pausa. em_red_prueba: lo mismo, sin menú
 * (SCON4_RED_MENU_PRUEBA, pruebas). */
/* RKO (12/12/26 18:17) — T10.11b (buzón 20261212-1814): con la pestaña Red a la vista, el menú llama a `buscar` en cada vuelta (la primera abre
 * la búsqueda de partidas en la LAN: red.h, red_buscar) y lista lo que devuelve; al salir de la pestaña o cerrar el menú, `buscar_parar`.
 * Elegir una partida de la lista es «Unirse» a su IP y su puerto (y queda como ultima_ip). */
typedef struct EmPartida {
    char nombre[32];  /* el del PC que la crea (UTF-8) */
    char ip[16];      /* «192.0.2.11» */
    int puerto, retardo;
    unsigned casa;    /* 0 = se puede jugar; si no: 1 otra versión del port, 2 otra ISO, 4 otras opciones (sonido…), 8 otro protocolo (red.h: RED_CASA_*) */
} EmPartida;
typedef struct EmRed {
    int (*ip_local)(char* ip, int cap); /* red_udp_ip_local: la IP de este PC en la LAN (0) o -1 (sin red) */
    void (*lanzar)(int crear, const char* ip, int puerto, int retardo); /* ip: NULL al crear */
    int (*nombre_local)(char* nombre, int cap); /* T10.11b: red_udp_nombre (el del sistema); 0 o -1 */
    int (*buscar)(int puerto, EmPartida* out, int cap); /* T10.11b: cuántas hay (en out, hasta cap); -1 = no se puede buscar (sin red) */
    void (*buscar_parar)(void);                          /* T10.11b */
} EmRed;
void em_red_registrar(const EmRed* r);
int em_red_pedida(void); /* 0, 1 = crear, 2 = unirse */
void em_red_lanzar(void);
void em_red_prueba(int crear, const char* ip);

/* ------------------------------------------------------------------ B: el asistente en pantalla ---- */
/* La pestaña «Mandos» del menú: elegir un mando conectado y asignar sus botones paso a paso («pulsa A…»), con la MISMA máquina de
 * estados que `scon4-mando asignar` (neutro → armado → primera entrada → siguiente; saltar con tiempo agotado o con «saltar»),
 * escribiendo el perfil en el mandos.ini que esté usando el port (SCON4_MANDOS / --mandos o ~/.config/scon4/mandos.ini) sin tocar
 * el resto del fichero, y recargando ese perfil en caliente al terminar (el mando sigue en su puerto). */
void ea_dibujar(const struct SobreMarco* m); /* dentro de la pestaña; el menú le pasa el foco */
int ea_nav(uint32_t nav);                      /* 1 si consumió la entrada (durante la captura de un botón, todo es del asistente) */
int ea_capturando(void);                       /* 1 mientras espera una pulsación: el menú no navega */
/* RKO (12/11/26 18:56) — T7.21b (B): cuántas veces ha cambiado lo que enseña la pestaña (vista, paso o fase del asistente); sube también sin nav
 * (los pasos avanzan con el reloj): para volver a componer la imagen de la pausa en las pruebas (em_cambios / iz_pausa_releer). */
uint32_t ea_cambios(void);

#ifdef __cplusplus
}
#endif
#endif
