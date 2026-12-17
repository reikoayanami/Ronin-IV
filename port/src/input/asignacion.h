/* RKO (12/11/26 18:37) — T7.21b (B): la máquina de estados de «asignar los botones» (ADR 006 punto 11; docs/f7/mando.md §3.3), sacada de
 * `scon4-mando asignar` (asistente.c) para que la usen igual la terminal y el asistente en pantalla del menú de entrenamiento
 * (port/src/gfx/entreno_asistente.cpp, ea_*). C del host, sin ImGui ni ventana: trabaja sobre el estado de un dispositivo
 * (EstadoDisp, mandos.h) y un reloj en milisegundos que le pasa quien la usa.
 *
 * Los 16 pasos, en orden: A, B, X, Y, Z, L, R, START, las cuatro direcciones del stick y las cuatro del stick C. En cada uno:
 *   REPOSO   espera a que todo esté suelto (nada pasado del 30 %) durante ASIG_QUIETO_MS seguidos;
 *   ARMADO   coge la primera entrada que pase de la mitad (botón, medio eje, gatillo, hat; con la API de gamepad, por
 *            posición; en crudo, por número). Si no llega en `paso_ms`, o quien la usa llama a asig_saltar, el paso se
 *            queda sin asignar;
 *   y pasa al siguiente. Tras el 16, ASIG_FIN. Además (para la pantalla): asig_deshacer (vuelve al paso anterior y lo borra)
 *   y asig_repetir (vuelve a un paso cualquiera y, al acabarlo, otra vez a ASIG_FIN).
 * Con el perfil hecho (asig_perfil: las cuatro direcciones de un stick de gamepad → el stick entero, la cruceta también mueve
 * el stick, gatillos → su analógico), asig_guardar escribe SOLO su sección en mandos.ini (y la de [jugador.N] si se pide) y
 * asig_comprobar relee el fichero. Es exactamente lo que hacía cmd_asignar (la orden de terminal sale igual que en T7.3). */
#ifndef SCON4_INPUT_ASIGNACION_H
#define SCON4_INPUT_ASIGNACION_H

#include <stddef.h>
#include <stdint.h>

#include "mandos.h"

#ifdef __cplusplus
extern "C" {
#endif

#define ASIG_PASOS 16
#define ASIG_QUIETO_MS 150   /* todo suelto tanto tiempo seguido para armar un paso */
#define ASIG_ACTOR_MS 50     /* el mando virtual de las pruebas pulsa esto después de armar */
extern const int asig_destino[ASIG_PASOS]; /* D_* de cada paso */

enum { ASIG_REPOSO, ASIG_ARMADO, ASIG_FIN };
/* lo que ha pasado en una llamada a asig_avanzar */
enum { ASIG_EV_NADA, ASIG_EV_ARMADO, ASIG_EV_CAPTURADA, ASIG_EV_SALTADO };

typedef struct Asignacion {
    int usa_gp;             /* la API de gamepad (botones por posición) o en crudo (por número) */
    uint64_t paso_ms;       /* tiempo para pulsar en cada paso (8000 en la terminal) */
    int paso;               /* el que se está asignando (0-15); ASIG_PASOS al acabar */
    int fase;               /* ASIG_REPOSO, ASIG_ARMADO o ASIG_FIN */
    int hay_quieto;
    uint64_t t_quieto, t_armado, t_fin; /* ms del reloj de quien llama */
    int solo;               /* asig_repetir: al acabar este paso, a ASIG_FIN */
    int ultimo;             /* el último paso terminado (capturado o saltado); -1 */
    Entrada cap[ASIG_PASOS];
    int tiene[ASIG_PASOS];
} Asignacion;

void asig_empezar(Asignacion* a, int usa_gp, uint64_t paso_ms, uint64_t ahora_ms);
/* Una vuelta con el estado del dispositivo de ahora (ASIG_EV_*). Sin efecto en ASIG_FIN. */
int asig_avanzar(Asignacion* a, const EstadoDisp* s, uint64_t ahora_ms);
/* El paso actual, sin asignar, y al siguiente (Intro en la terminal; «saltar» en la pantalla). */
void asig_saltar(Asignacion* a, uint64_t ahora_ms);
/* Vuelve al paso anterior al actual (o al último si ya se acabó), lo borra y lo vuelve a pedir. 0 si no hay anterior. */
int asig_deshacer(Asignacion* a, uint64_t ahora_ms);
/* Vuelve a pedir el paso k (lo borra) y, al acabarlo, vuelve a ASIG_FIN. */
void asig_repetir(Asignacion* a, int k, uint64_t ahora_ms);
/* ms que quedan para que se salte el paso armado (0 si no está armado) */
uint64_t asig_restante_ms(const Asignacion* a, uint64_t ahora_ms);
/* El primer paso j != k con la misma entrada que k (−1 si ninguno): «¡ya asignada a …!» */
int asig_repetida(const Asignacion* a, int k);
/* La primera entrada pasada del 50 % (lo que coge un paso armado); 0 si no hay. */
int asig_capturar(const EstadoDisp* s, int gp, Entrada* e);
int asig_iguales(const Entrada* a, const Entrada* b);

/* El perfil: `nombre`, el filtro del dispositivo (VID:PID; sin ellos, el nombre) y lo capturado, con el stick entero y los
 * analógicos de gatillo como en T7.3. `base` (puede ser NULL: la terminal) es el perfil que el dispositivo ya tenía en
 * mandos.ini: si lo hay, se conservan sus ajustes (zona muerta, saturación, gatillo.click, umbral, socd, puerta, jugador) y su
 * filtro si casa con el dispositivo (p. ej. VID:PID + serie del Qanba); las asignaciones son las nuevas. */
void asig_perfil(const Asignacion* a, const char* nombre, const Identidad* id, const Perfil* base, Perfil* out);
/* Escribe en `ruta` la sección [perfil "nombre"] con `cuerpo` (mandos_perfil_txt) y, con jugador 1-4, [jugador.N]
 * dispositivo = VID:PID; el resto del fichero se queda igual (mandos_reescribir_seccion). Crea la carpeta la primera vez.
 * 0 = bien; 1 = no se puede escribir la sección del perfil; 2 = la del jugador. */
int asig_guardar(const char* ruta, const char* nombre, const char* cuerpo, int jugador, const Identidad* id);
/* Relee `ruta`: 0 = se lee sin errores y da el mismo perfil (y *otro = 1 si a este dispositivo le tocaría otro perfil, con más
 * prioridad: guid, [jugador.N]…); 3 = no se lee bien; 4 = no está el perfil; 5 = el perfil leído no es el escrito. */
int asig_comprobar(const char* ruta, const char* nombre, const char* cuerpo, const Identidad* id, int jugador, int* otro);

/* PRUEBAS: lo que pulsa el mando virtual en cada paso (`scon4-mando asignar --virtual` y el asistente en pantalla con
 * SCON4_ASISTENTE_VIRTUAL=1): las entradas «canónicas» (A = sur, B = oeste…, C = stick derecho) o, con
 * SCON4_ASIGNAR_PULSA="e1,e2,…,e16" (nombres de mandos.ini de gamepad: sur, oeste, rb, lt, izq.arriba…; «-» = nada), otras.
 * NULL = nada. */
const char* asig_virtual_entrada(int paso);
/* Pone el mando virtual `js` (entrada_sdl_virtual_nuevo) en reposo y, si `pulsar`, con la entrada del paso pulsada a fondo
 * (paso < 0: solo reposo). */
struct SDL_Joystick;
void asig_virtual_actuar(struct SDL_Joystick* js, int paso, int pulsar);

#ifdef __cplusplus
}
#endif
#endif
