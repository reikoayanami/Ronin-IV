/* RKO (10/12/26 08:00) — T9.16b (B): LOS MANDOS REASIGNABLES DE LA VITA (build/t916b/REGLAS.md, «Hecho =» punto 3): qué botón de la Vita da cada botón del mando de
 * GameCube que lee el juego, el asistente para asignarlos pulsando y su fichero. C99 puro (sin sceCtrl ni ImGui): también en el PC, en la prueba
 * test_vita_mandos. La pestaña «Mandos» que lo dibuja es menu_vita_b.cpp (mvb_*); quien lee el mando (el banco, y el port en T9.18) llama a vm_pad.
 *
 * EL MODELO va SOBRE mandos.c del PC (mandos.h): los botones de la Vita se ven como un «gamepad» por posición (Cruz = sur, Círculo = este, Cuadrado = oeste,
 * Triángulo = norte, L1 = lb, R1 = rb, L2 = lt, R2 = rt, L3 = l3, R3 = r3, Select = back, Start = start, cruceta, stick izquierdo = izq, derecho = der) y el
 * perfil se evalúa con mandos_evaluar, el MISMO código que en el PC (zona muerta, puerta octogonal, SOCD, gatillos digitales → 255). El perfil de serie
 * es el de serie de gamepad del PC (mandos_perfil_defecto(TIPO_GAMEPAD), el del GCPadNew.ini del usuario): A = Cruz, B = Cuadrado, X = Círculo,
 * Y = Triángulo, Z = R1, L = L2 | L1, R = R2, START = Start; stick = stick izquierdo | cruceta; stick C = stick derecho.
 *
 * LO QUE SE ASIGNA: las 7 acciones A, B, X, Y, Z, L, R, cada una a uno o varios de los 10 botones VM_B_* (Cruz … R3). START va SIEMPRE en Start y Select no
 * va al juego (Select + Start son del menú: menu_vita.h); la cruceta y los sticks, fijos. Ninguna acción se queda sin botón: vm_poner INTERCAMBIA (si el
 * botón era de otra acción, esa se queda con los de esta).
 *
 * LO QUE LLEGA DE sceCtrl: con sceCtrlPeekBufferPositive (lo de T9.16a) los gatillos de la Vita y el L1/R1 del DS3/DS4 de la PSTV llegan como
 * SCE_CTRL_LTRIGGER/RTRIGGER (0x100/0x200) y no hay L2/R2/L3/R3 → modo «ext2 = 0»: 0x100 = L1, 0x200 = R1. Con sceCtrlPeekBufferPositiveExt2 (la PSTV
 * con DS3/DS4: hace falta para L2/R2/L3/R3, y así R del de serie) L1/R1 llegan como SCE_CTRL_L1/R1 (0x400/0x800), L2/R2 como 0x100/0x200 y L3/R3 como
 * 0x2/0x4 → modo «ext2 = 1». vm_modo_ext2 dice cuál usa quien lee (por defecto 0). vm_botones_menu pasa los de ext2 a los de siempre para el menú
 * (L1/R1 → 0x100/0x200: menu_vita.cpp cambia de pestaña con LTRIGGER/RTRIGGER).
 *
 * EL FICHERO: mandos.ini como en el PC (mandos_ruta: SCON4_MANDOS o ux0:data/scon4/mandos.ini; PRUEBAS: siempre una ruta de pruebas, p. ej.
 * ux0:data/scon4/pruebas/mandos_e1.ini), sección [perfil "PS Vita"] (nombre = PS Vita, tipo = gamepad) escrita con mandos_perfil_txt y
 * mandos_reescribir_seccion (el resto del fichero se conserva). Sin fichero o sin la sección: el de serie, sin aviso. Un fichero con errores (alguna línea
 * que mandos_leer no entiende) o un perfil «PS Vita» que no vale (una acción sin botón de la Vita, START sin Start, un botón que la Vita no tiene): el de
 * serie y vm_aviso() lo dice (decisión del usuario de T9.16a para entreno.ini, aplicada igual); al guardar, el fichero con errores se aparta como RUTA.roto
 * (.roto1 … .roto9) y se escribe uno nuevo. Se guarda al cerrar el menú (vm_guardar, junto a vo_guardar), solo si algo cambió.
 *
 * RKO (10/12/26 10:00) — T9.16b (B): DECISIONES DEL USUARIO (orq, AVISOS 09:54) — esto MANDA sobre lo de arriba donde choque:
 *   - Ext2 SIEMPRE (vm_ext2() = 1 por defecto). Fuente: psp2/ctrl.h de VitaSDK, Ext2 «bind L/R trigger value to L1/R1 instead of LTRIGGER/RTRIGGER»:
 *     en la Vita de mano L/R llegan como L1/R1 (0x400/0x800), igual que el L1/R1 de un DS3/DS4 en la PSTV.
 *   - De serie: A = Cruz, B = Cuadrado, X = Círculo, Y = Triángulo, L = L1, R = R1 y Z = el TÁCTIL TRASERO (VM_B_TRASERO; en mandos.ini «pala1», el botón
 *     trasero de SDL). La PSTV no tiene panel trasero: allí Z = R2 y el perfil es otro ([perfil "PS TV"], vm_perfil_nombre; detectada con
 *     sceKernelIsPSVitaTV); un perfil de PSTV con pala1 no vale.
 *   - El toque trasero es un BOTÓN más (asignable a cualquier acción; el asistente lo coge), pero solo en una ZONA: las dos esquinas de ARRIBA del panel
 *     (VM_TRASERO_ANCHO_PCT del ancho cada una, VM_TRASERO_ALTO_PCT del alto). Al sujetar la Vita, los dedos rozan el centro y la parte de abajo; las
 *     esquinas de arriba quedan bajo los índices y los corazones, junto a L/R (como los L2/R2 traseros de muchos homebrew). Lo lee vm_trasero_leer (sceTouch)
 *     y llega en el bit VM_CTRL_TRASERO, que sceCtrl no usa, junto a los botones.
 *
 * HILOS: vm_pad lee el perfil vigente; el menú lo cambia (vm_poner, el asistente, vm_restablecer). En el banco todo va en un hilo; en el port (T9.18), el
 * menú deja el juego quieto mientras está abierto, así que no se cruzan. */
#ifndef SCON4_VITA_MANDOS_H
#define SCON4_VITA_MANDOS_H

#include <stddef.h>
#include <stdint.h>

#include "gcpad.h"
#include "mandos.h"

#ifdef __cplusplus
extern "C" {
#endif

/* los botones de la Vita que se pueden asignar (bit k de las máscaras = VM_B_k) */
enum { VM_B_CRUZ, VM_B_CIRCULO, VM_B_CUADRADO, VM_B_TRIANGULO, VM_B_L1, VM_B_R1, VM_B_L2, VM_B_R2, VM_B_L3, VM_B_R3, VM_B_TRASERO, VM_BOTONES };
/* y los que no (en las máscaras de vm_mascara_de_ctrl, para el asistente) */
#define VM_SELECT (1u << 16)
#define VM_START (1u << 17)
#define VM_OTRO (1u << 18) /* cruceta, o cualquier otro bit de sceCtrl */
/* las acciones (el mando de GameCube) que se asignan; START, aparte y fija */
enum { VM_A, VM_B, VM_X, VM_Y, VM_Z, VM_L, VM_R, VM_ACCIONES };

/* los bits de sceCtrl que usa (= SceCtrlButtons de psp2common/ctrl.h; aquí, para compilar en el PC) */
enum {
    VM_CTRL_SELECT = 0x1, VM_CTRL_L3 = 0x2, VM_CTRL_R3 = 0x4, VM_CTRL_START = 0x8, VM_CTRL_UP = 0x10, VM_CTRL_RIGHT = 0x20, VM_CTRL_DOWN = 0x40,
    VM_CTRL_LEFT = 0x80, VM_CTRL_LTRIGGER = 0x100, VM_CTRL_RTRIGGER = 0x200, VM_CTRL_L1 = 0x400, VM_CTRL_R1 = 0x800, VM_CTRL_TRIANGLE = 0x1000,
    VM_CTRL_CIRCLE = 0x2000, VM_CTRL_CROSS = 0x4000, VM_CTRL_SQUARE = 0x8000
};
/* RKO (10/12/26 10:00) — T9.16b (B): el toque trasero, en un bit que sceCtrl no usa (quien lee: botones = sceCtrl | vm_trasero_leer()) */
#define VM_CTRL_TRASERO 0x40000000u

/* ---------------------------------------------------------------- lo que llega del mando ---- */
void vm_modo_ext2(int ext2);   /* 1 (por defecto desde las decisiones del 10/12/26): …Ext2; 0: sceCtrlPeekBufferPositive (ver arriba) */
int vm_ext2(void);
/* RKO (10/12/26 10:00) — T9.16b (B): Vita de mano o PSTV. En la Vita, la 1.ª vez se pregunta a sceKernelIsPSVitaTV; vm_modo_pstv lo fuerza (pruebas)
 * y vuelve al de serie de esa plataforma (llamarlo ANTES de vm_cargar) */
void vm_modo_pstv(int pstv);
int vm_pstv(void);
/* EL TOQUE TRASERO. La zona: las dos esquinas de arriba, cada una del VM_TRASERO_ANCHO_PCT % del ancho y el VM_TRASERO_ALTO_PCT % del alto del área
 * activa [x0, x1] × [y0, y1] (y crece hacia abajo, como sceTouch). Pura: 1 si (x, y) cae dentro */
#define VM_TRASERO_ANCHO_PCT 35
#define VM_TRASERO_ALTO_PCT 50
int vm_trasero_en_zona(int x, int y, int x0, int y0, int x1, int y1);
/* VM_CTRL_TRASERO si algún dedo del panel trasero está en la zona (sceTouchPeek, puerto BACK; la 1.ª vez, sceTouchSetSamplingState y
 * sceTouchGetPanelInfo), 0 si no. Siempre 0 en la PSTV y en el PC */
uint32_t vm_trasero_leer(void);
/* los botones de sceCtrl (en el modo vigente) a la convención de siempre, para mv_entrada (con ext2 = 0, iguales) */
uint32_t vm_botones_menu(uint32_t botones);
/* los botones de sceCtrl → máscara VM_B_* | VM_SELECT | VM_START | VM_OTRO */
uint32_t vm_mascara_de_ctrl(uint32_t botones);
/* sceCtrl → el estado de un gamepad de mandos.h (lx, ly, rx, ry: 0-255, 128 en el centro, y hacia abajo) */
void vm_estado_de_ctrl(uint32_t botones, uint8_t lx, uint8_t ly, uint8_t rx, uint8_t ry, EstadoDisp* s);
/* LO QUE LLEGA AL JUEGO: el perfil vigente sobre lo que da sceCtrl (los botones DESPUÉS de mv_entrada: con el menú abierto, 0). Arrastra el SOCD de
 * un frame a otro: una llamada por frame lógico. out->err = 0 (conectado) */
void vm_pad(uint32_t botones, uint8_t lx, uint8_t ly, uint8_t rx, uint8_t ry, GcPad* out);
void vm_pad_reiniciar(void);   /* el SOCD a cero (al empezar una partida o una prueba) */
/* LA FUENTE «VIVO» DE LA VITA (input/entrada.h, EntradaVivo: la misma que entrada_sdl.c registra en el PC): con SCON4_PAD_LIVE=1, pad.c pide en cada frame
 * lógico la fila del mando y la mete en la cola de HSD, como en el PC (también «guion y después vivo» con SCON4_PAD_REPLAY). Puerto 1 = vm_pad de lo
 * que da `lector`; los puertos 2-4 sin mando (o conectados en reposo si la tabla anclada los dejó conectados: EntradaConfig.puertos_tabla, T7.16).
 * lector: lo que llega al juego en este frame (quien tiene el menú pasa los botones por mv_entrada, que con el menú abierto da 0); NULL = sceCtrl del
 * puerto 0 tal cual (sceCtrlPeekBufferPositive o …Ext2 según vm_modo_ext2; en el PC, nada pulsado). Registrar ANTES de arrancar el juego (PADInit). */
typedef void (*VmLector)(uint32_t* botones, uint8_t* lx, uint8_t* ly, uint8_t* rx, uint8_t* ry);
void vm_vivo_registrar(VmLector lector);
uint32_t vm_vivo_filas(void);  /* cuántas filas ha dado */
struct EntradaVivo;
const struct EntradaVivo* vm_vivo(void); /* el backend (para las pruebas: llamar a su fila sin el juego) */

/* ---------------------------------------------------------------- el modelo (la pestaña Mandos) ---- */
const char* vm_accion_nombre(int accion);        /* «A» … «R» */
const char* vm_boton_nombre(int boton, int id);  /* id 0 es, 1 en: «Cruz»/«Cross» … «R3» */
uint32_t vm_botones(int accion);                  /* máscara VM_B_* de la acción (0 fuera de rango) */
/* «L2 / L1» (los de la acción, del orden de mandos.ini), en buf */
void vm_botones_txt(int accion, int id, char* buf, size_t n);
/* la acción a la que va el botón (−1 ninguna) */
int vm_accion_de(int boton);
/* la acción pasa a tener SOLO ese botón; si era de otra acción, esa se queda con los botones que tenía esta (intercambio; si tenía otros además de
 * este, solo lo pierde). Devuelve la otra acción afectada (−1 ninguna); −2 fuera de rango */
int vm_poner(int accion, int boton);
void vm_restablecer(void);                        /* el de serie (y «cambiado» si era distinto) */
int vm_es_defecto(void);                          /* 1 si es el de serie */
/* el perfil vigente entero (para mandos_perfil_txt y las pruebas) */
const Perfil* vm_perfil(void);

/* ---------------------------------------------------------------- el fichero ---- */
#define VM_PERFIL "PS Vita"
#define VM_PERFIL_TV "PS TV" /* RKO (10/12/26 10:00) — T9.16b (B): el de la PSTV (sin táctil trasero) */
const char* vm_perfil_nombre(void); /* VM_PERFIL o VM_PERFIL_TV según vm_pstv() */
/* lee mandos.ini (NULL = mandos_ruta). 0 = bien (o no existe, o no trae la sección: el de serie); 1 = con errores o perfil que no vale (el de serie;
 * vm_aviso); −1 = no se puede leer (el de serie) */
int vm_cargar(const char* ruta);
int vm_guardar(void);          /* si algo cambió: 0 = bien o nada que guardar; −1 = no se pudo (vm_aviso) */
int vm_cambiado(void);
const char* vm_aviso(void);    /* «» si nada */
const char* vm_ruta(void);

/* ---------------------------------------------------------------- el asistente (como ea_* del PC) ---- */
/* «Asignar todo»: las 7 acciones en orden (A, B, X, Y, Z, L, R). En cada paso:
 *   REPOSO   espera a que no haya NINGÚN botón abajo VM_ASIS_QUIETO_MS seguidos;
 *   ARMADO   el primer botón VM_B_* que se pulse es el de la acción. Si ya lo cogió un paso anterior: no vale (VMA_EV_REPETIDA, sigue armado).
 *            Select (al SOLTARLO, sin Start de por medio) = MANTENER el que tenía (los que no haya cogido un paso anterior; si no le queda ninguno, no
 *            vale: VMA_EV_REPETIDA).
 *            Start = CANCELAR: todo como antes de empezar. La cruceta no hace nada.
 * Tras el 7.º, VMA_FIN y el perfil nuevo pasa al modelo (cambiado). Sin tiempo límite (Start cancela). «Asignar uno» (vm_asis_uno): solo esa acción,
 * con un botón ya usado se INTERCAMBIA (vm_poner); Select = mantener; Start = cancelar.
 * Mientras vm_asis_activo(), todos los botones son del asistente (el menú no navega); al acabar, hasta soltarlo todo (vm_asis_tragando). */
#define VM_ASIS_QUIETO_MS 150
enum { VMA_INACTIVO, VMA_REPOSO, VMA_ARMADO };
enum { VMA_EV_NADA, VMA_EV_ARMADO, VMA_EV_CAPTURADA, VMA_EV_REPETIDA, VMA_EV_MANTENIDA, VMA_EV_FIN, VMA_EV_CANCELADO };
void vm_asis_empezar(uint64_t ahora_ms);
void vm_asis_uno(int accion, uint64_t ahora_ms);
/* una vuelta con los botones de sceCtrl de ahora (en el modo vigente): VMA_EV_* */
int vm_asis_avanzar(uint32_t botones, uint64_t ahora_ms);
void vm_asis_cancelar(void);
int vm_asis_activo(void);      /* 1 en REPOSO o ARMADO */
int vm_asis_tragando(void);    /* 1 desde que acaba hasta que se suelta todo (vm_asis_avanzar lo lleva) */
int vm_asis_fase(void);        /* VMA_INACTIVO / REPOSO / ARMADO */
int vm_asis_accion(void);      /* la acción del paso actual (−1 inactivo) */
int vm_asis_paso(void);        /* 0-6 con «todo»; 0 con «uno» */
int vm_asis_pasos(void);       /* 7 con «todo»; 1 con «uno» */
uint32_t vm_asis_provisional(int accion); /* con «todo», la máscara elegida hasta ahora (0 si aún no) */
const char* vm_asis_mensaje(void); /* el último «no vale: … ya es de A» («» si nada) */
uint32_t vm_asis_cambios(void);    /* sube con cada cambio de paso o fase (para las fotos de las pruebas) */

#ifdef __cplusplus
}
#endif
#endif
