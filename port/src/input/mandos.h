/* RKO (22/10/26 20:15) — T7.3: mandos.ini (controles reasignables, ADR 006 puntos 11-14) sin SDL: el fichero, los
 * perfiles por dispositivo, la evaluación de un perfil sobre el estado de un dispositivo (→ GcPad) y los atajos del port.
 * C puro (Linux, Windows, Vita). El formato está en docs/f7/mando-uso.md; ejemplo comentado en port/tests/mandos_ejemplo.ini.
 *
 * Un perfil traduce un dispositivo del PC al mando de GameCube: DESTINO = ENTRADA | ENTRADA … Los destinos son los
 * botones de GameCube, la cruceta de GameCube, el stick y el stick C (enteros o sus cuatro direcciones digitales) y los
 * gatillos analógicos. Las entradas son de gamepad (por posición: sur, este…), de joystick en crudo (b3, h0.arriba,
 * a1-) o de teclado (tecla:J). Los números de botón y eje de gamepad son los de SDL3 (SDL_GamepadButton/Axis):
 * entrada_sdl.c lo comprueba al compilar. */
#ifndef SCON4_INPUT_MANDOS_H
#define SCON4_INPUT_MANDOS_H

#include <stddef.h>
#include <stdint.h>

#include "gcpad.h"

#ifdef __cplusplus
extern "C" {
#endif

/* botones y ejes de gamepad (= SDL_GamepadButton / SDL_GamepadAxis de SDL3) */
enum {
    GPB_SUR, GPB_ESTE, GPB_OESTE, GPB_NORTE, GPB_BACK, GPB_GUIDE, GPB_START, GPB_L3, GPB_R3, GPB_LB, GPB_RB,
    GPB_CRUCETA_ARRIBA, GPB_CRUCETA_ABAJO, GPB_CRUCETA_IZQUIERDA, GPB_CRUCETA_DERECHA, GPB_MISC1,
    GPB_PALA1, GPB_PALA2, GPB_PALA3, GPB_PALA4, GPB_TOUCHPAD, GPB_MISC2, GPB_MISC3, GPB_MISC4, GPB_MISC5, GPB_MISC6,
    GPB_NUM
};
enum { GPE_IZQ_X, GPE_IZQ_Y, GPE_DER_X, GPE_DER_Y, GPE_LT, GPE_RT, GPE_NUM };

/* destinos (el mando de GameCube) */
enum {
    D_A, D_B, D_X, D_Y, D_Z, D_L, D_R, D_START,
    D_CRUCETA_ARRIBA, D_CRUCETA_ABAJO, D_CRUCETA_IZQUIERDA, D_CRUCETA_DERECHA, /* cruceta de GameCube */
    D_STICK_ARRIBA, D_STICK_ABAJO, D_STICK_IZQUIERDA, D_STICK_DERECHA,
    D_C_ARRIBA, D_C_ABAJO, D_C_IZQUIERDA, D_C_DERECHA,
    D_STICK, D_C, D_L_ANALOGICO, D_R_ANALOGICO,
    D_NUM
};
extern const char* const mandos_destino_nombre[D_NUM];

/* atajos del port (no van al juego ni se graban)
 * RKO (12/11/26 18:42) — T7.21b (A): + A_MENU («menu», de serie «tecla:F10 | en_pausa:start»): en la pausa del port abre (o cierra) el menú de
 * entrenamiento de la ventana; fuera de la pausa (F10), pausa y lo abre. Al final: los números de los demás no cambian. */
/* RKO (24/11/26 19:28) — T8.27 (A): + A_SALIR («salir», de serie «back+start»): MANTENIDO ≈ 2 s (entrada_sdl.c, SALIR_MS; un toque no hace nada) abre
 * «¿Salir del port?» (A sí / B no) sin pasar por el menú. Al final, como A_MENU. */
enum { A_PAUSA, A_AVANCE, A_VISOR, A_DATOS, A_ENTRADA, A_GRABAR, A_VOLCADO, A_ASIGNAR, A_PANTALLA, A_MENU, A_SALIR, A_NUM };
extern const char* const mandos_atajo_nombre[A_NUM];

enum {
    E_NADA,
    E_GP_BOTON,   /* idx = GPB_* */
    E_GP_EJE,     /* medio eje de un stick de gamepad: idx = GPE_*, signo ±1 */
    E_GP_GATILLO, /* lt/rt (idx GPE_LT/GPE_RT): digital pasado gatillo.click; analógico 0-255 */
    E_GP_STICK,   /* stick entero: idx 0 = izq, 1 = der */
    E_JS_BOTON,   /* bN */
    E_JS_HAT,     /* hN.dir: idx = hat, idx2 = máscara (1 arriba, 2 derecha, 4 abajo, 8 izquierda: SDL_HAT_*) */
    E_JS_EJE,     /* aN+ / aN-: medio eje respecto al reposo; como analógico, 0-255 */
    E_JS_EJE_ENTERO, /* aN (solo para gatillos analógicos): del reposo al máximo */
    E_JS_STICK,   /* aX,aY (con ~ = invertido): stick entero en crudo */
    E_TECLA       /* tecla:NOMBRE (nombres de SDL_GetScancodeName, «_» = espacio) */
};

typedef struct Entrada {
    uint8_t tipo, idx, idx2;
    int8_t signo;       /* E_GP_EJE/E_JS_EJE: ±1; E_JS_STICK: bit 0 invierte X, bit 1 invierte Y */
    int16_t tecla;      /* E_TECLA: código (scancode) resuelto por el backend; -1 = sin resolver */
    char nombre[22];    /* E_TECLA: nombre tal cual del fichero */
} Entrada;

#define MANDOS_MAX_ALT 4 /* entradas por destino (con «|») */

enum { TIPO_CUALQUIERA, TIPO_GAMEPAD, TIPO_JOYSTICK, TIPO_TECLADO };

/* identidad de un dispositivo (la que da SDL) y la que pide un perfil o un [jugador.N] */
typedef struct Identidad {
    uint16_t vid, pid;
    char guid[33];
    char nombre[96];
    char serie[48];
    int tipo;           /* TIPO_GAMEPAD si SDL lo abre como gamepad; TIPO_JOYSTICK si no; TIPO_TECLADO */
} Identidad;

typedef struct Filtro {
    int tiene_vidpid;
    uint16_t vid, pid;
    char guid[33];      /* "" = no */
    char nombre[64];    /* subcadena, sin mayúsculas; "" = no */
    char serie[48];     /* "" = no */
    int teclado;        /* «dispositivo = teclado» */
} Filtro;

typedef struct Perfil {
    char nombre[64];
    int linea;
    Filtro filtro;
    int jugador;        /* 0 = cualquiera; 1-4: solo para ese puerto */
    int tipo;           /* TIPO_*: gamepad = API de gamepad; joystick = en crudo aunque SDL crea que es gamepad */
    Entrada asig[D_NUM][MANDOS_MAX_ALT];
    uint8_t nasig[D_NUM];
    double zona_muerta, saturacion, c_zona_muerta, c_saturacion, gatillo_click, umbral;
    int socd;           /* -1 = el de [general]; 0 neutro; 1 la última */
    int octogono;       /* -1 = el de [general] */
} Perfil;

typedef struct Atajo {
    Entrada mod;        /* modificador (back en «back+start»); tipo E_NADA = sin él */
    Entrada e;
    uint8_t toque;      /* T7.4: «toque:back»: al soltar e sin haberla combinado con nada (mandos_toques) */
    uint8_t en_pausa;   /* T7.4: «en_pausa:rb»: e sola, solo con el port en pausa (mandos_atajos_en_pausa) */
} Atajo;

#define MANDOS_MAX_PERFILES 32

typedef struct Jugador {
    int fijo;           /* [jugador.N] dispositivo = … */
    Filtro filtro;
    char perfil[64];    /* [jugador.N] perfil = "…" ("" = el que toque) */
} Jugador;

typedef struct Mandos {
    char ruta[1024];
    int existe;         /* se leyó un fichero */
    int socd_ultimo;    /* [general] socd = neutro | ultimo */
    int octogono;       /* [general] puerta = octogono | circulo */
    int vibracion;
    int en_segundo_plano;
    int pausa_al_desconectar;
    int acorde;         /* RKO (23/10/26 15:55) — T7.4: [general] acorde = N: un START nuevo espera hasta N frames a que
                         * llegue el modificador de un atajo (Back+Start pulsado «a la vez»); 0 = sin espera */
    char carpeta_grabaciones[512];
    Atajo atajos[A_NUM][MANDOS_MAX_ALT];
    uint8_t natajos[A_NUM];
    Perfil perfiles[MANDOS_MAX_PERFILES];
    int nperfiles;
    Jugador jugador[4];
    int nerrores;
} Mandos;

/* Valores por defecto (sin fichero): [general], atajos y ningún perfil (los de serie están en mandos_perfil_defecto). */
void mandos_defecto(Mandos* m);
/* Lee el fichero. 0 = leído; 1 = no existe (se queda con los valores por defecto); -1 = no se puede leer. Cada línea
 * que no se entiende se cuenta en nerrores y se escribe en `err` (stderr si NULL) como «RUTA:LÍNEA: …»; se ignora y
 * lo demás sigue valiendo. */
int mandos_leer(Mandos* m, const char* ruta, void* err /* FILE* */);
/* Igual, desde texto (pruebas). */
int mandos_leer_texto(Mandos* m, const char* nombre, const char* texto, void* err);

/* La ruta por defecto: $SCON4_MANDOS; si no, $XDG_CONFIG_HOME/scon4/mandos.ini o ~/.config/scon4/mandos.ini (Linux),
 * %APPDATA%\scon4\mandos.ini (Windows), ux0:data/scon4/mandos.ini (Vita). No crea nada. */
const char* mandos_ruta(char* buf, size_t n);

/* El perfil de un dispositivo: [jugador.N] perfil > guid > dispositivo+jugador > dispositivo > nombre > tipo > de
 * serie. puerto: 1-4 o 0 si aún no tiene. NULL = ninguno (un joystick en crudo sin perfil). */
const Perfil* mandos_perfil_de(const Mandos* m, const Identidad* id, int puerto);
/* Los perfiles de serie: gamepad (el del GCPadNew.ini del usuario: A = sur, B = oeste, X = este, Y = norte, Z = RB,
 * L = LT | LB, R = RT, START; stick = izquierdo | cruceta; C = derecho) y teclado. */
const Perfil* mandos_perfil_defecto(int tipo);
/* RKO (24/11/26 19:29) — T8.27 (C): el mando de la Steam Deck (28de:1205 el real, 28de:11ff el «Steam Virtual Gamepad» de Steam Input, o el nombre
 * con «Steam Deck» / «Steam Virtual Gamepad») y su perfil de serie: el de gamepad con el nombre «Steam Deck (de serie)» (botones traseros
 * y panel táctil sin asignar). mandos_perfil_de lo da cuando ningún perfil de mandos.ini casa con el mando. */
int mandos_es_deck(const Identidad* id);
const Perfil* mandos_perfil_deck(void);
/* Perfil sin asignaciones, con los ajustes por defecto (zona muerta 5 %, saturación 95 %, gatillo.click 85 %, umbral 50 %) */
void mandos_perfil_vacio(Perfil* p, const char* nombre, int tipo);
int mandos_filtro_casa(const Filtro* f, const Identidad* id);

/* Estado de un dispositivo en un instante (lo rellena el backend; las pruebas, a mano). */
typedef struct EstadoDisp {
    int gamepad;                 /* hay API de gamepad (gp_*) */
    uint8_t gp_boton[GPB_NUM];
    int16_t gp_eje[GPE_NUM];     /* sticks −32768…32767 (y hacia abajo); gatillos 0…32767 */
    int nbotones, nejes, nhats;
    uint8_t js_boton[64];
    uint8_t js_hat[8];
    int16_t js_eje[16];
    int16_t js_reposo[16];       /* SDL_GetJoystickAxisInitialState (gatillos que reposan en −32768) */
    const uint8_t* teclas;       /* estado del teclado por código (NULL = sin teclado) */
    int nteclas;
} EstadoDisp;

/* Estado que el perfil arrastra de un frame a otro (SOCD «gana la última»). */
typedef struct EstadoPerfil {
    GcSocd stick_h, stick_v, c_h, c_v, cru_h, cru_v;
} EstadoPerfil;

/* ¿está activa la entrada? (umbral: medio eje como botón; click: gatillo como botón) */
int mandos_entrada_activa(const Entrada* e, const EstadoDisp* s, double umbral, double click);
/* Atajos activos (máscara de 1 << A_*) y las entradas que no deben llegar al juego en este frame (mientras se mantiene
 * un modificador, sus compañeros de combinación: con Back pulsado, START no va al juego). */
uint32_t mandos_atajos(const Mandos* m, const EstadoDisp* s, Entrada* suprimidas, int* nsuprimidas, int max);
/* RKO (23/10/26 16:21) — T7.4: atajos «toque:X» (de serie, pausa = toque:back). Se disparan un frame, AL SOLTAR X, si
 * mientras estuvo pulsada no se activó otro atajo con X de modificador (Back+RB = avance, no pausa) ni se pulsó otro botón.
 * Así la pausa no usa START: con Back+Start, un Start adelantado 100-200 ms llegaba al juego. `act` = mandos_atajos del
 * mismo frame; `t` va por dispositivo y empieza a cero. */
typedef struct EstadoToques {
    uint8_t abajo[A_NUM][MANDOS_MAX_ALT], roto[A_NUM][MANDOS_MAX_ALT];
} EstadoToques;
uint32_t mandos_toques(const Mandos* m, const EstadoDisp* s, uint32_t act, EstadoToques* t);
/* RKO (23/10/26 16:23) — T7.4: atajos «en_pausa:X» (de serie, avance = en_pausa:rb y grabar = en_pausa:lb): X sola, solo
 * con el port en pausa (en pausa nada llega al juego). Para los mandos que no pueden mantener Back con otro botón (el
 * Obsidian del usuario: su RP2040 usa Back+botón para sus atajos). Máscara de los activos y, en `pulsadas`, sus entradas
 * (el backend las traga hasta soltarlas: el RB del avance no es Z en el frame que avanza). */
uint32_t mandos_atajos_en_pausa(const Mandos* m, const EstadoDisp* s, Entrada* pulsadas, int* npulsadas, int max);
/* T7.4: ¿algún atajo con modificador tiene de compañera una entrada del START de p (back+start)? Solo entonces START
 * espera [general] acorde frames por si llega el modificador. */
int mandos_start_en_atajo(const Mandos* m, const Perfil* p);
/* El perfil sobre el estado → mando de GameCube (err = 0). */
void mandos_evaluar(const Mandos* m, const Perfil* p, const EstadoDisp* s, EstadoPerfil* ep, const Entrada* suprimidas,
                    int nsuprimidas, GcPad* out);
/* START del perfil (para «el primero que pulse START») */
int mandos_start(const Perfil* p, const EstadoDisp* s);
/* Hay algo pulsado o movido (más del umbral, respecto al reposo): el asistente espera a que no lo haya. */
int mandos_algo_activo(const EstadoDisp* s, double umbral);

/* Resuelve los nombres de tecla (tecla:F1) de m, de sus atajos y de los perfiles de serie con `codigo` (el backend:
 * SDL_GetScancodeFromName; «_» ya cambiado por espacio). Devuelve cuántos nombres no se conocen (y los dice en stderr). */
int mandos_resolver_teclas(Mandos* m, int (*codigo)(const char* nombre));

/* Texto de una entrada («sur», «b3», «h0.arriba», «a1-», «tecla:J»…) y de un perfil entero como sección de mandos.ini. */
const char* mandos_entrada_txt(const Entrada* e, char* buf, size_t n);
int mandos_entrada_de_txt(const char* txt, Entrada* e);
size_t mandos_perfil_txt(const Perfil* p, char* buf, size_t n);

/* Reescribe en el fichero la sección `cabecera` («[perfil "X"]», «[jugador.1]») con `cuerpo` (las líneas que van debajo
 * de la cabecera), conservando el resto del fichero, sus comentarios y los comentarios y líneas en blanco que cierran la
 * sección vieja. Si no estaba, la añade al final; si el fichero no existe, lo crea con una cabecera de comentario. Escribe
 * a RUTA.tmp y renombra. 0 = bien. */
int mandos_reescribir_seccion(const char* ruta, const char* cabecera, const char* cuerpo);

#ifdef __cplusplus
}
#endif
#endif
