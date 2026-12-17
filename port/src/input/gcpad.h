/* RKO (22/10/26 20:13) — T7.3: el mando de GameCube que ve el juego (PADStatus) y la conversión desde un mando del PC.
 * Sin SDL ni libm: C puro, para Linux, Windows (F9) y la Vita (ADR 005). La fila de la cola de HSD es la de
 * tools/tdol/padlog.py y tools/pad/padgen.py: PADStatus[4] big-endian (3 palabras cada uno) + la palabra que devuelve
 * PADRead (un bit por canal que responde: 0x80000000 = el 1).
 *
 * Stick: zona muerta radial y saturación sobre el stick físico, y después la puerta de Dolphin: octágono con 101 en los
 * ejes y 71 en las diagonales (MAIN_STICK_GATE_RADIUS = 0,7937125 × 127; el C, 0,7221375 × 127 = 92), que son los
 * valores de las grabaciones de Dolphin y de padgen.py. Las direcciones digitales (cruceta, palanca, teclas) van por la
 * misma puerta con SOCD (izquierda+derecha = neutro, o «gana la última»). Docs: docs/f7/mando.md §2.5, mando-uso.md. */
#ifndef SCON4_INPUT_GCPAD_H
#define SCON4_INPUT_GCPAD_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* botones de PADStatus.button */
enum {
    GC_IZQUIERDA = 0x0001, GC_DERECHA = 0x0002, GC_ABAJO = 0x0004, GC_ARRIBA = 0x0008, /* cruceta */
    GC_Z = 0x0010, GC_R = 0x0020, GC_L = 0x0040,
    GC_A = 0x0100, GC_B = 0x0200, GC_X = 0x0400, GC_Y = 0x0800, GC_START = 0x1000
};

typedef struct GcPad {
    uint16_t boton;
    int8_t sx, sy, cx, cy; /* stick y stick C (y hacia arriba) */
    uint8_t tl, tr;        /* gatillos analógicos */
    uint8_t aa, ab;        /* A y B analógicos: 0, como Dolphin */
    int8_t err;            /* 0 conectado, -1 sin mando */
    uint8_t relleno;
} GcPad;

/* Una fila de la tabla (= una entrada de la cola de HSD_PadLibData, 0x34 B), en palabras del host. */
typedef struct EntradaFila {
    uint32_t w[13];
} EntradaFila;

#define GC_RADIO_STICK 101 /* Dolphin: 0,7937125 × 127 = 100,8 */
#define GC_RADIO_C     92  /* Dolphin: 0,7221375 × 127 = 91,7 */

typedef struct GcAjusteStick {
    double zona_muerta; /* fracción del recorrido (0,05 = 5 %), radial */
    double saturacion;  /* a partir de aquí, inclinación completa (0,95) */
    int radio;          /* GC_RADIO_STICK o GC_RADIO_C */
    int octogono;       /* 1 = puerta octogonal (Dolphin); 0 = círculo */
} GcAjusteStick;

/* (x, y) en [-1, 1] con y hacia ARRIBA → stick de GameCube. */
void gc_stick_analogico(double x, double y, const GcAjusteStick* a, int8_t* ox, int8_t* oy);
/* Dirección digital (-1, 0, 1 en cada eje, ya con SOCD) → stick a fondo por la puerta. */
void gc_stick_digital(int dx, int dy, const GcAjusteStick* a, int8_t* ox, int8_t* oy);
/* Lo contrario de gc_stick_analogico (para el mando virtual de las pruebas): valores de eje de SDL (y hacia ABAJO). */
void gc_stick_inverso(int8_t sx, int8_t sy, const GcAjusteStick* a, int16_t* ax, int16_t* ay);

/* SOCD: estado por par de direcciones opuestas (para «gana la última»). */
typedef struct GcSocd {
    int8_t ultimo;      /* -1 / +1: la última que se pulsó */
    uint8_t prev_menos, prev_mas;
} GcSocd;
/* menos/mas pulsadas → -1, 0 o +1. ultima = 0: neutro; 1: gana la última pulsada. */
int gc_socd(GcSocd* s, int menos, int mas, int ultima);

/* fila ↔ mandos. La palabra 12 lleva un bit por canal con err = 0 (como Dolphin y padgen.py). */
void gc_fila(const GcPad p[4], EntradaFila* f);
void gc_de_fila(const EntradaFila* f, GcPad p[4]);
/* mando en reposo: conectado (err 0) o sin mando (err -1) */
void gc_reposo(GcPad* p, int conectado);

/* Lo que hace el juego con el stick (HSD_PadClamp con la configuración 1 de GNT4: mínimo 15, máximo 87, normalizado
 * /72; «inclinado» si el módulo pasa de 69, handle_stick_movement). Solo para enseñarlo en el asistente. */
void gc_vista_juego(int8_t sx, int8_t sy, double* normalizado, double* modulo);

/* raíz cuadrada sin libm (la regla de T5.73: scon4-core solo importa fma y truncf de la libm) */
double gc_raiz(double x);

/* «A B Z ST ←» para mensajes (búfer estático) */
const char* gc_botones_txt(uint16_t b);

#ifdef __cplusplus
}
#endif
#endif
