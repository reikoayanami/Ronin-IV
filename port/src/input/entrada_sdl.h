/* RKO (22/10/26 20:22) — T7.3: la fuente «vivo» con SDL3 (entrada_sdl.c) y lo que comparten el asistente (scon4-mando)
 * y las pruebas. Solo existe con -DSCON4_SDL=ON. */
#ifndef SCON4_INPUT_ENTRADA_SDL_H
#define SCON4_INPUT_ENTRADA_SDL_H

#include <SDL3/SDL.h>

#include "entrada.h"
#include "mandos.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Registra el backend SDL en entrada.c (scon4-core lo llama al arrancar). */
void entrada_usar_sdl(void);

/* El backend, para usarlo fuera del juego (scon4-mando probar, pruebas). */
int entrada_sdl_iniciar(const EntradaConfig* c);
uint32_t entrada_sdl_fila(uint32_t frame, const uint32_t motor[4], EntradaFila* out);
const Mandos* entrada_sdl_mandos(void);
/* Dispositivo que lleva el puerto 1-4 (NULL si ninguno) y su perfil. */
const Identidad* entrada_sdl_puerto(int puerto, const Perfil** perfil);
int entrada_sdl_pausado(void);

/* RKO (24/10/26 21:13) — T7.11 (V2): el visor 2D (port/src/visor, scon4-core --visor) con la fuente «vivo». La pausa, el avance y
 * los atajos siguen siendo de este módulo (mandos.ini: toque de Back, F1, RB/F2…); el visor recibe los flancos de los atajos de
 * cada frame (los suyos: «visor», «datos», «entrada», «volcado») y, con el port en pausa, una llamada en cada vuelta del bucle
 * de la pausa (~5 ms) para repintar y atender su ventana. Todo en la pila del host. Sin visor registrado, nada cambia. */
typedef struct EntradaSdlVisor {
    void (*atajos)(uint32_t flancos, int en_pausa); /* flancos (1 << A_*) del frame (en_pausa = 0) o de una vuelta de la pausa */
    void (*pausa)(uint32_t frame);                 /* cada vuelta del bucle de la pausa */
} EntradaSdlVisor;
/* RKO (11/11/26 19:48) — T7.21a (B): admite varios oyentes (hasta 4; el visor 2D y la capa de interfaz de la ventana del juego,
 * port/src/gfx/interfaz.cpp): cada uno recibe los mismos flancos y las mismas vueltas de la pausa, en el orden en que se
 * registraron. Registrar dos veces el mismo no hace nada; NULL los quita todos. entrada_sdl_registrar_oyente dice además qué
 * atajos (1 << A_*) atiende ese oyente, para el aviso «todavía no hace nada» de los que no atiende nadie;
 * entrada_sdl_registrar_visor(v) es lo mismo con los cuatro del visor 2D («visor», «datos», «entrada» y «volcado»). */
void entrada_sdl_registrar_visor(const EntradaSdlVisor* v);
void entrada_sdl_registrar_oyente(const EntradaSdlVisor* v, uint32_t suyos);

/* RKO (11/11/26 19:48) — T7.21a (B): lo que enseñan las tarjetas del mando de la ventana (una por puerto; port/src/gfx/interfaz.cpp). Solo
 * lectura del estado de este módulo. */
enum {
    ENTRADA_SDL_TARJETA_NADA = 0,     /* el puerto no tiene mando ni lo ha tenido: sin tarjeta */
    ENTRADA_SDL_TARJETA_MANDO,        /* un mando lleva el puerto */
    ENTRADA_SDL_TARJETA_DESCONECTADO, /* su mando se desconectó: el puerto sigue conectado y en reposo hasta que vuelva */
    ENTRADA_SDL_TARJETA_ESPERA        /* un mando conectado sin puerto, que tomaría este al pulsar START */
};
typedef struct EntradaSdlTarjeta {
    int estado;           /* ENTRADA_SDL_TARJETA_* */
    int tipo;             /* TIPO_* del dispositivo (mandos.h) */
    char perfil[64];      /* nombre del perfil de mandos.ini; "" si no tiene (joystick en crudo) */
    char dispositivo[96]; /* nombre del dispositivo que da SDL («teclado» el teclado) */
} EntradaSdlTarjeta;
/* Rellena las cuatro (t[k] = puerto k+1). Los mandos sin puerto (ENTRADA_SDL_TARJETA_ESPERA) van a los puertos libres en el
 * orden en que los tomarían; el teclado solo aparece esperando si ningún puerto tiene mando (si no, sería una tarjeta fija). */
void entrada_sdl_tarjetas(EntradaSdlTarjeta t[4]);

/* RKO (12/11/26 18:42) — T7.21b (A): el menú de entrenamiento de la ventana (port/src/gfx/entreno_menu.cpp, em_*; contrato gfx/entreno.h). Lo
 * registra la capa de interfaz (interfaz.cpp) con fuente «vivo». En la pausa del port, en cada vuelta: los flancos de navegación
 * (ENTRADA_SDL_NAV_* = EM_* de entreno.h) de cualquier mando (menos los que tenga el asistente de asignar) y del teclado, más
 * EM_ABRIR (atajo «menu»: START en la pausa o F10) y EM_ASIGNAR (atajo «asignar», F8). Con el menú abierto, `nav` llega en
 * CADA vuelta (aunque sea 0: el asistente avanza con el reloj) y el toque de Back / F1 (pausa), RB / F2 (avance) y LB (grabar)
 * no hacen lo suyo: Back / F1 cierra el menú (EM_ABRIR) y lo demás es del menú. Fuera de la pausa, «menu» (F10) y «asignar» (F8)
 * pausan y abren el menú. Nada de lo que se pulse con el menú abierto llega al juego: los botones, sticks y gatillos de
 * GameCube que se activan con él abierto se tragan (en su puerto) hasta soltarlos, también al cerrarlo, al seguir y en el
 * avance de frame; lo que ya estaba pulsado antes de la pausa sigue llegando. Con el menú abierto, START no une un mando
 * a un puerto. Sin menú registrado, nada cambia. */
enum {
    ENTRADA_SDL_NAV_ARRIBA = 1, ENTRADA_SDL_NAV_ABAJO = 2, ENTRADA_SDL_NAV_IZQ = 4, ENTRADA_SDL_NAV_DER = 8,
    ENTRADA_SDL_NAV_ACEPTAR = 16, ENTRADA_SDL_NAV_VOLVER = 32, ENTRADA_SDL_NAV_PESTANA_ANT = 64, ENTRADA_SDL_NAV_PESTANA_SIG = 128,
    ENTRADA_SDL_NAV_ABRIR = 256, ENTRADA_SDL_NAV_ASIGNAR = 512,
    ENTRADA_SDL_NAV_SALIR = 1024 /* RKO (24/11/26 19:28) — T8.27 (A): atajo «salir» (Back+Start mantenidos ≈ 2 s): «¿Salir del port?»; pausa si hace falta y,
                                  * si la pausa la puso él y se contesta que no, el juego sigue */
};
typedef struct EntradaSdlMenu {
    int (*abierto)(void);     /* em_abierto */
    int (*nav)(uint32_t nav); /* em_nav: 1 si consumió la entrada */
} EntradaSdlMenu;
void entrada_sdl_registrar_menu(const EntradaSdlMenu* m); /* NULL lo quita */

/* Iniciar SDL para el mando: hints (sin manejadores de señal, entrada sin foco, sin HIDAPI si solo_virtuales) y
 * SDL_INIT_GAMEPAD con los eventos de mando apagados (se lee el estado con SDL_UpdateJoysticks). */
int entrada_sdl_sdl(int en_segundo_plano, int solo_virtuales);
/* RKO (23/10/26 15:55) — T7.4: SDL_PumpEvents (altas en caliente: el monitor de udev) + SDL_UpdateJoysticks (estado).
 * Todo el que lea mandos llama a esto, no a SDL_UpdateJoysticks a secas: con eso solo, un mando reenchufado no vuelve. */
void entrada_sdl_bombear(void);
/* Identidad de un joystick de SDL (abierto o no) */
void entrada_sdl_identidad(SDL_JoystickID id, SDL_Joystick* js, Identidad* out);
/* Estado de un dispositivo abierto (gp puede ser NULL: solo en crudo) */
void entrada_sdl_estado(SDL_Joystick* js, SDL_Gamepad* gp, EstadoDisp* s);
/* Resuelve los nombres de tecla (tecla:F1) a códigos de SDL */
void entrada_sdl_resolver_teclas(Mandos* m);

/* Mando virtual de SDL con la forma de un gamepad (pruebas y `scon4-mando asignar --virtual`): VID 5343 («SC»),
 * PID 0001-0004. Botones = SDL_GamepadButton de sur a cruceta.derecha; ejes = SDL_GamepadAxis. */
SDL_JoystickID entrada_sdl_virtual_nuevo(int n, SDL_Joystick** js);
/* Pone en el virtual el mando de GameCube (lo contrario del perfil «virtual»: A = sur, B = oeste, X = este, Y = norte,
 * Z = rb, START = start, L = lt, R = rt, cruceta = cruceta, stick = izq, c = der). */
void entrada_sdl_virtual_poner(SDL_Joystick* js, const GcPad* p, const Perfil* perfil);
/* El perfil de los mandos virtuales (el de entrada_sdl_virtual_poner) */
const Perfil* entrada_sdl_perfil_virtual(void);

/* RKO (12/11/26 18:46) — T7.21b (B): lo que necesita el asistente de asignar botones en pantalla (port/src/gfx/entreno_asistente.cpp, ea_*;
 * la máquina de estados es asignacion.h). Todo en el hilo principal, durante la pausa del port (el estado de los mandos lo
 * refresca el bucle de la pausa en cada vuelta). Sin llamarlas, nada cambia. */
typedef struct EntradaSdlDisp {
    SDL_JoystickID id;
    Identidad ident;
    char perfil[64];   /* nombre del perfil que tiene ahora ("" = ninguno: joystick en crudo sin perfil) */
    int perfil_fichero; /* ese perfil sale de mandos.ini (no es uno de serie ni el de los mandos virtuales) */
    int puerto;        /* 1-4; 0 = sin puerto (aún no ha pulsado START) */
    int gamepad;       /* se lee con la API de gamepad (botones por posición); 0 = en crudo (por número) */
    int virtual_;      /* mando virtual de SDL (pruebas) */
} EntradaSdlDisp;
/* Los mandos conectados (sin el teclado), en el orden en que se conectaron: cuántos (como mucho max). */
int entrada_sdl_dispositivos(EntradaSdlDisp* out, int max);
/* El estado de ahora del mando `id` (el de la última vuelta) y, si perfil != NULL, una copia de su perfil. 0 si no está. */
int entrada_sdl_estado_de(SDL_JoystickID id, EstadoDisp* out, Perfil* perfil);
/* El asistente se queda con el mando `id` (0 = con ninguno): mientras, ese mando no da atajos (ni el toque de Back), ni
 * navegación del menú, ni se une a un puerto con START. Al soltarlo (o al pasar a otro), lo que tenga pulsado se traga hasta
 * que lo suelte TODO: ni atajos, ni menú, ni juego (su puerto, en reposo). */
void entrada_sdl_capturar(SDL_JoystickID id);
/* ¿El asistente tiene el mando `id` (o lo está soltando)? Para quien calcule la navegación del menú por mando: esos, fuera. */
int entrada_sdl_del_asistente_id(SDL_JoystickID id);
/* Vuelve a leer el mandos.ini del port (el mismo fichero: SCON4_MANDOS, --mandos o el de por defecto) y da a cada mando su
 * perfil otra vez, sin moverlo de puerto. 0 = bien; -1 si no se puede leer (se queda lo que había). Avisa en stderr. */
int entrada_sdl_recargar_mandos(void);
/* SOLO PRUEBAS: el mando virtual k (0-3) de SCON4_MANDO_VIRTUAL (NULL si no hay): el asistente pulsa con él en la pausa. */
SDL_Joystick* entrada_sdl_virtual_js(int k);

#ifdef __cplusplus
}
#endif
#endif
