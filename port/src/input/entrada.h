/* RKO (22/10/26 20:21) — T7.3: módulo de entrada del port (ADR 006, punto 9): fuentes intercambiables que entregan una
 * fila por frame lógico en el gancho de HSD_PadRenewMasterStatus (port/src/os/pad.c), y la grabación.
 *
 * Fuentes:
 *   «guion»  SCON4_PAD_REPLAY=tabla.tsv: la tabla de padgen.py/padlog.py, como desde T5.66 (sin cambios).
 *   «vivo»   SCON4_PAD_LIVE=1 o `scon4-core boot ISO --mando`: los mandos del PC por SDL3 (entrada_sdl.c), con
 *            mandos.ini. Con las dos, «guion y después vivo»: mandan las filas de la tabla hasta su último frame y
 *            después el mando.
 *   «nada»   sin ninguna: el gancho no se instala y el port es el de siempre (PADRead: canal 0 conectado y en reposo).
 * Grabación: SCON4_PAD_RECORD=salida.tsv o `--grabar salida.tsv` escribe cada fila inyectada (de la tabla o en vivo) con el
 * formato de padgen.py; se reproduce bit a bit con SCON4_PAD_REPLAY.
 *
 * Reglas: este módulo no toca la RAM de consola (las filas son palabras del host; pad.c las escribe en la cola de HSD) ni
 * el tiempo virtual (el limitador y la pausa duermen con el reloj del host). SDL solo se lee aquí, una vez por frame
 * lógico, en la pila del host (os/gos_host.h, gos_host_call desde T7.14); nunca en PADRead ni desde otro hilo. */
#ifndef SCON4_INPUT_ENTRADA_H
#define SCON4_INPUT_ENTRADA_H

#include <stdint.h>

#include "gcpad.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Opciones de la línea de órdenes (scon4-core); las variables de entorno valen igual. */
typedef struct EntradaOpciones {
    int vivo;            /* --mando (SCON4_PAD_LIVE=1) */
    const char* grabar;  /* --grabar FICHERO (SCON4_PAD_RECORD) */
    const char* mandos;  /* --mandos FICHERO (SCON4_MANDOS) */
    int ritmo;           /* -1 = por defecto; 0 = sin limitador propio (con --ventana ya lo pone la ventana) */
} EntradaOpciones;
void entrada_opciones(const EntradaOpciones* o);
/* RKO (17/11/26 14:59) — T8.7 (A): la tarjeta de esta ejecución (os/tarjeta.h: gos_tarjeta_clave y gos_tarjeta_descripcion; scon4-core la da
 * antes de arrancar el juego): va en la cabecera de las grabaciones («# tarjeta: CLAVE (descripción)») y, al reproducir una tabla que diga
 * otra, avisa. Sin llamarla (pruebas), ni línea ni aviso. Las cadenas tienen que vivir toda la ejecución. */
void entrada_tarjeta(const char* clave, const char* descripcion);

/* Configuración del backend «vivo». */
typedef struct EntradaConfig {
    const char* mandos;         /* ruta de mandos.ini (NULL = mandos_ruta: SCON4_MANDOS o ~/.config/scon4/mandos.ini) */
    const char* virtual_tabla;  /* SCON4_MANDO_VIRTUAL: mandos virtuales de SDL que reproducen esta tabla (pruebas) */
    int ritmo;                  /* limitador a 59,94 Hz con el reloj del host (SCON4_MANDO_RITMO=0 lo quita) */
    int pausa;                  /* pausa del port (atajo y desconexión); 0 en `scon4-mando probar` */
    int red;                    /* RKO (12/12/26 12:53) — T10.10: partida en red (sin pausa): «salir» (Back+Start mantenidos) sale sin pregunta */
    int solo_virtuales;         /* no abrir mandos reales (pruebas con SCON4_MANDO_VIRTUAL) */
    int silencio;               /* sin mensajes de conexión (pruebas) */
    /* RKO (06/11/26 10:25) — T7.16: puertos que la tabla (guion anclado y después vivo) deja conectados (bit k = puerto k+1): siguen
     * conectados y en reposo cuando manda el vivo, hasta que un mando pulse START y los tome. Sin esto, el puerto 2 pasaba a
     * «sin mando» al acabar la tabla y SCON4 se pausaba solo («PAUSED BY P2»), una pausa que solo quita P2. */
    uint32_t puertos_tabla;
} EntradaConfig;

/* Backend «vivo» (lo registra entrada_sdl.c con entrada_usar_sdl()). Corre en la pila del host. */
typedef struct EntradaVivo {
    int (*iniciar)(const EntradaConfig* c);                                   /* 0 = bien */
    uint32_t (*fila)(uint32_t frame, const uint32_t motor[4], EntradaFila* out); /* atajos pulsados (1 << A_*) */
} EntradaVivo;
void entrada_registrar_vivo(const EntradaVivo* v);
/* RKO (12/12/26 06:17) — T10.7 (F10, red local por retardo; port/include/red/red.h): la red, registrada por scon4-core cuando se pide
 * (--red-crear / --red-unirse). Con ella, la fila local de cada frame (de la fuente «guion» o «vivo»; hay_local = 0 si no tiene) pasa por
 * `fila`, en la pila del host, y lo que entra en el juego es la combinada de los dos PC ('N'). La pausa del port se apaga (congelaría un
 * solo PC). Sin registrar, nada cambia. La capa de entrada no depende de los sockets: scon4_os no enlaza scon4_red. */
typedef struct EntradaRed {
    int (*fila)(uint32_t frame, int hay_local, const uint32_t local[13], uint32_t out[13]); /* 1 = hay fila combinada */
} EntradaRed;
void entrada_registrar_red(const EntradaRed* r);

/* Desde PADInit, antes del primer frame: lee el entorno y prepara las fuentes. 1 = hace falta el gancho. */
int entrada_init(void);
/* La fila del frame lógico `frame`: 'R' (guion), 'V' (vivo) o 0 (ninguna: no se toca la cola). motor[c] = última orden
 * de PADControlMotor del canal c (vibración). */
char entrada_fila(uint32_t frame, const uint32_t motor[4], EntradaFila* out);
/* pad.c avisa de lo que hizo con la fila: inyectada en la cola, o perdida (cola vacía, qcount = 0). */
void entrada_inyectada(uint32_t frame, const EntradaFila* f, char origen);
void entrada_perdida(uint32_t frame, char origen);
/* ¿hay una fuente activa (guion o vivo)? */
int entrada_activa(void);

/* RKO (05/11/26 21:52) — T7.15 (A): alineación con Dolphin (tools/pad/ANCLAS.md).
 * Tabla ANCLADA: si el fichero de SCON4_PAD_REPLAY empieza por «# anclada v1» (padgen.py --anclada), la fuente «guion»
 * la reproduce por anclas (anclada.h) y escribe en stderr «ANCLA k f=F escena=E modo=M» (y ANCLA-SALTADA / ANCLA-FALLO).
 * Para mirar las anclas hace falta el estado del juego: pad.c registra su lector (escena, modo y menú de la RAM).
 * Semilla: SCON4_SEED=HEX (con o sin 0x) sustituye el valor que recibe seed_random (el juego siembra con OSGetTick() en
 * main, src/game/m_main.c, y no hay otra siembra desde el reloj). Con SCON4_SEED o con una tabla anclada, cada siembra
 * escribe en stderr «SEED 0xXXXXXXXX» con el valor usado (el mismo texto que el gancho seed_random@seed del T-DOL). Sin
 * las dos, nada cambia. */
#include "anclada.h"
void entrada_juego(const AncladaJuego* j);
int entrada_semilla_activa(void);           /* 1 = hay que poner el gancho de seed_random (SCON4_SEED o tabla anclada) */
uint32_t entrada_semilla(uint32_t semilla); /* el gancho: devuelve la semilla que se usa y escribe la línea SEED */

/* Atajo «grabar»: guarda en CARPETA/scon4-partida-FFFFFF.tsv todas las filas inyectadas desde el arranque (las de la
 * tabla y las vivas), que se reproducen tal cual con SCON4_PAD_REPLAY. Con SCON4_PAD_RECORD, además, la vuelca al
 * disco. Lo llama el backend. */
void entrada_atajo_grabar(const char* carpeta);
/* T7.4: vacía la grabación (--grabar) al disco; la llama el backend al pausar */
void entrada_vaciar(void);
/* T7.4: el atajo «grabar» en la pausa del port: guarda la partida en el momento */
void entrada_atajo_grabar_ya(const char* carpeta);

#ifdef __cplusplus
}
#endif
#endif
