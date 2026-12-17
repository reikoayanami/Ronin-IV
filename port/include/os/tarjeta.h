/* RKO (15/11/26 14:23) — T8.4 (B): la tarjeta de memoria virtual por debajo del CARD del SDK (ADR 007, decisiones 12-15; docs/f8/tarjeta.md):
 * el interruptor SCON4_TARJETA, el dispositivo de sectores en tiempo virtual (port/src/os/card_dispositivo.c), las imágenes (port/src/os/tarjeta.c,
 * gemelo de tools/tarjeta.py) y lo del SO que mira el CARD (port/src/os/sram.c: OSGetFontEncode, la SRAM). Las firmas del SDK que implementa B
 * están en os/card.h (A); aquí, lo del port.
 *
 * SCON4_TARJETA se lee UNA vez al arrancar (scon4-core, antes de gos_init) y vale para toda la ejecución:
 *   sin la variable, vacía o «no» → NO: exactamente lo de hoy (fn_80089244, la «bomba nula», sigue en stub; nada armado, ni alarmas, ni
 *       estado en GOS_STATE, ni ficheros; ni siquiera se reserva la imagen);
 *   «ninguna» → la ranura A vacía, fiel: el SDK ve NOCARD (EXIProbe = 0);
 *   «ref» → la tarjeta de referencia en memoria (2043 bloques, Shift-JIS, vacía; flashID «SCON4 REF 01» y hora de formateo 0 → serie fija; la
 *       misma que `tools/tarjeta.py ref`); nada se escribe al host;
 *   «gci:CARPETA» → la imagen determinista de los .gci de la carpeta (en orden de nombre, sobre la ref; `tools/tarjeta.py construir`);
 *   «raw:RUTA» → la imagen entera de un fichero .raw (512 KiB-16 MiB, como Dolphin).
 *   En T8.4 lo que se escriba en la tarjeta se queda en memoria; desde T8.7 gci: y raw: lo vuelcan al disco (bloque «T8.7» al final). La
 *   ranura B, siempre vacía.
 *   Otro valor, o una carpeta/fichero que no se puede cargar → mensaje en stderr y 2 (scon4-core sale con 2).
 *
 * Reparto de GOS_STATE: 0x480-0x4FF es de la tarjeta (2 × 0x40, un TarjetaDisp por ranura: la OSAlarm de la orden en curso, el estado del
 * aparato, la orden y la dirección). El estado del EXI va donde en el DOL (Ecb, 0x8024A3B0) y el del CARD en __CARDBlock (A). La imagen es memoria
 * del host (como la ARAM: aram.c), reservada solo si el modo no es NO. */
#ifndef PORT_OS_TARJETA_H
#define PORT_OS_TARJETA_H
#include <stddef.h>
#include "guest/gtypes.h"
#include "os/gos.h"

enum { TARJETA_NO = 0, TARJETA_NINGUNA = 1, TARJETA_REF = 2, TARJETA_GCI = 3, TARJETA_RAW = 4 };
/* qué hay en una ranura */
enum { TARJETA_VACIA = 0, TARJETA_MEMORIA = 1, TARJETA_OTRO = 2 };

/* Lee SCON4_TARJETA y carga la imagen. 0, o 2 con un mensaje. Antes de gos_init. */
int gos_tarjeta_entorno(void);
/* Lo mismo sin mirar el entorno (pruebas): modo TARJETA_* y su argumento (carpeta o ruta). Antes de gos_init. */
int gos_tarjeta_fijar(int modo, const char* arg);
int gos_tarjeta(void);
/* Lo llama gos_init: con el modo NO no hace nada; si no, pone el dispositivo de cada ranura en GOS_STATE+0x480 (estado inicial: tarjeta
 * BLOQUEADA, como al encenderla: el primer montaje pasa por el desbloqueo). */
void gos_tarjeta_reset(void);
/* Una línea para el registro de arranque: «ref 2043 bloques fnv=…» (NULL con el modo NO). */
const char* gos_tarjeta_descripcion(void);

/* ---- para las pruebas (después de gos_init) ---- */
/* cambia lo que hay en la ranura: VACIA, OTRO (un micrófono: EXIGetID = 0x0A000000 → WRONGDEVICE) o MEMORIA con una copia de img (len B, un
 * tamaño de tarjeta válido); la tarjeta nueva empieza bloqueada. 0 o -1. */
int gos_tarjeta_insertar(s32 chan, int que, const u8* img, u32 len);
/* la imagen del host de la ranura (NULL si no hay tarjeta) */
u8* gos_tarjeta_imagen(s32 chan, u32* len);
/* bits de error de estado (0x08 programa, 0x10 borrado) que pondrá la próxima orden de programa o borrado (una vez) */
void gos_tarjeta_error(s32 chan, u8 bits);

/* ---- interno (tarjeta.c ↔ card_dispositivo.c): lo que hay en cada ranura y su imagen del host ---- */
int tarjeta_ranura(s32 chan, u8** img, u32* len);                          /* TARJETA_VACIA/MEMORIA/OTRO */
int tarjeta_ranura_poner(s32 chan, int que, const u8* img, u32 len);       /* copia img; 0 o -1 */

/* ---- tiempos virtuales (ticks de 40,5 MHz) ----
 * Los ritmos de Dolphin (EXI_DeviceMemoryCard.cpp, solo referencia): DMA de lectura a 512 KiB/s y de escritura a 96,125 KiB/s, con la división
 * entera de Dolphin (486 000 000 / 524 288 = 926 y 486 000 000 / 98 432 = 4937 ciclos de 486 MHz por byte); fin de borrado y de programa
 * 5000 ciclos después (CmdDoneLater). Ciclos / 12 = ticks, redondeado al más cercano. El desbloqueo, que Dolphin no hace (su tarjeta arranca
 * desbloqueada), dura TARJETA_TICKS_DESBLOQUEO (estimación fija: 2 ms). */
#define TARJETA_CICLOS_BYTE_LEER    926u
#define TARJETA_CICLOS_BYTE_ESCRIBIR 4937u
#define TARJETA_CICLOS_FIN_ORDEN    5000u
#define TARJETA_TICKS(ciclos) ((OSTime)(((u64)(ciclos) + 6u) / 12u))
#define TARJETA_TICKS_DESBLOQUEO ((OSTime)81000) /* 2 ms */

/* ---- el formato (gemelo de tools/tarjeta.py) ---- */
#define TARJETA_BLOQUE 0x2000u
extern const u8 TARJETA_REF_FLASHID[12]; /* «SCON4 REF 01» */
#define TARJETA_REF_HORA ((s64)0)
/* imagen recién formateada (malloc; *len = tamaño): bloques útiles 59/251/1019/2043, encode 0 ANSI / 1 Shift-JIS. NULL si no vale. */
u8* tarjeta_formatear(u32 bloques_utiles, u16 encode, const u8 flashid[12], s64 hora, u32* len);
/* la imagen de una carpeta GCI sobre la ref (malloc). NULL con el motivo en err. */
u8* tarjeta_construir_gci(const char* carpeta, u32* len, char* err, size_t nerr);
/* el flashID con el que la serie de la cabecera (bloque 0) es válida: lo que la tarjeta da al desbloquearla */
void tarjeta_flashid_de(const u8* cabecera, u8 flashid[12]);
/* EXIGetID de una tarjeta de len bytes (megabits: 0x04, 0x10, 0x40, 0x80…); 0 si el tamaño no es de tarjeta */
u32 tarjeta_id_de(u32 len);

/* el registro DTV del VI (0xCC00206E, __VIRegs[55]): 0x0002 = consola NTSC-J (bit 1; el bit 0, cable de componentes, a 0 como
 * VIGetDTVStatus). Lo leen OSGetFontEncode y __CARDFormatRegionAsync (serial[28]). */
u16 gos_vi_dtv(void);

/* RKO (17/11/26 14:39) — T8.7 (A): las partidas en el disco (ADR 007, decisiones «Valores por defecto» y «Partidas», técnicas 13 y 14;
 * docs/f8/tarjeta.md §3). Contrato:
 *  - Con gci: y raw:, al acabar cada operación del CARD que haya cambiado la imagen (crear, escribir, borrar, renombrar, SetStatus,
 *    formatear: el aviso es __CARDPutControlBlock, después de la última orden de la tarjeta en tiempo virtual) se vuelca al host, FUERA de la
 *    simulación (nada de lo que tarde o falle el disco entra en el juego): en gci:, el .gci de cada fichero que haya cambiado (escritura
 *    atómica) y el de un fichero que ya no está pasa a «X.gci.deleted» (como el FlushToFile de Dolphin: no se pierde); en raw:, la .raw
 *    entera (atómica). Un fallo de E/S: aviso en stderr y se reintenta en la operación siguiente y al salir. También al salir (atexit:
 *    exit(4), exit(5), el final normal) se vuelca lo pendiente. Un .raw o una carpeta sin permiso de escritura = SOLO LECTURA (un aviso y
 *    lo escrito se queda en memoria, como en T8.6): así las imágenes de prueba no cambian entre pasadas.
 *  - Con ref, ninguna o no, nada se escribe nunca al host. */

/* bloques útiles de la tarjeta de una carpeta GCI: 2043 en PC (como Dolphin), 251 en la Vita (16 Mbit: 2 MiB de RAM) */
#if defined(__vita__)
#define TARJETA_BLOQUES_GCI 251u
#else
#define TARJETA_BLOQUES_GCI 2043u
#endif
#define TARJETA_DENTRY 0x40u
#define TARJETA_MAX_FICHEROS 127

/* La regla de encendido (como gos_sonido_arranque): sin SCON4_TARJETA (o vacía) y con la ventana VISIBLE, gci: de la carpeta por defecto
 * (creada si no existe); sin ventana o con la oculta, apagada (NO); con la variable, gos_tarjeta_entorno («no» la apaga también al jugar).
 * 0, o 2 con un mensaje. Antes de gos_init. */
int gos_tarjeta_arranque(int ventana_visible);
/* la carpeta por defecto: Linux $XDG_DATA_HOME/scon4/tarjeta/A (si no, $HOME/.local/share/scon4/tarjeta/A), Windows
 * %APPDATA%\scon4\tarjeta\A, Vita ux0:data/scon4/tarjeta/A. Sin la barra final; no la crea. 0, o -1 si no hay HOME/APPDATA o no cabe. */
int tarjeta_carpeta_defecto(char* out, size_t n);
/* la clave de la imagen inicial (la que va en el registro y en las grabaciones, «# tarjeta: …»): «no», «ninguna» o «fnv=XXXXXXXXXXXXXXXX»
 * (FNV-1a 64 de la imagen entera tal como la ve el juego al arrancar: la misma para ref y para una carpeta GCI vacía, porque el juego ve lo
 * mismo). Nunca NULL. */
const char* gos_tarjeta_clave(void);
/* RKO (12/12/26 07:51) — T10.8 (F10, red local): la tarjeta del que crea la partida, en memoria en los dos PC y sin escribir en disco.
 * gos_tarjeta_sin_persistencia: el que crea, tras cargar la suya: deja la imagen y quita el volcado al host (nada se escribe al salir).
 * gos_tarjeta_fijar_imagen: el que se une: modo TARJETA_* del que crea y su imagen (se copia; NULL/0 con NO o NINGUNA), sin persistencia.
 * 0, o 2 con un mensaje. Las dos, antes de gos_init. */
void gos_tarjeta_sin_persistencia(void);
int gos_tarjeta_fijar_imagen(int m, const u8* img, u32 len);
/* vuelca ahora lo pendiente (C: antes de un reinicio en caliente; también lo hace el atexit). Sin persistencia, nada. */
void gos_tarjeta_volcar(void);
/* 1 si esta ejecución escribe al host (gci: o raw: con permiso de escritura) */
int gos_tarjeta_persiste(void);
/* ---- internos: los avisos del dispositivo y del CARD ---- */
void tarjeta_marcar_sucia(s32 chan);      /* card_dispositivo.c: un borrado o un programa ha cambiado la imagen */
void tarjeta_operacion_acabada(s32 chan); /* __CARDPutControlBlock: fin de una operación del CARD (no es del DOL: ppcdiff no la ve) */

/* ---- el formato, para la herramienta (B, `scon4-core tarjeta …`) y las pruebas; sin estado: funciones puras sobre imágenes en memoria ---- */
typedef struct TarjetaFichero {
    u8 dentry[TARJETA_DENTRY]; /* la entrada del directorio vigente tal cual (big-endian; +0x36 primer bloque, +0x38 bloques) */
    u16 slot;                  /* posición en el directorio (0-126) */
    u16 primero, bloques;
} TarjetaFichero;
/* FNV-1a 64 (la de gos_tarjeta_descripcion y la clave) */
u64 tarjeta_fnv(const u8* p, u32 len);
/* una .raw entera (512 KiB-16 MiB; malloc). NULL con el motivo en err. */
u8* tarjeta_leer_raw(const char* ruta, u32* len, char* err, size_t nerr);
/* como tarjeta_construir_gci con otro tamaño (bloques útiles 59/251/1019/2043; la de siempre = 2043) */
u8* tarjeta_construir_gci_n(const char* carpeta, u32 bloques_utiles, u32* len, char* err, size_t nerr);
/* los ficheros del directorio vigente (las dos copias de directorio y FAT, la de checkCode mayor, como tools/tarjeta.py analizar): cuántos
 * (0-127) en out[TARJETA_MAX_FICHEROS], o -1 con el motivo (cabecera de tamaño imposible, sin directorio o FAT válidos) */
int tarjeta_listar(const u8* img, u32 len, TarjetaFichero* out, char* err, size_t nerr);
/* el .gci de un fichero (DEntry tal cual + sus bloques en el orden de la FAT; malloc, *gci_len = 0x40 + bloques·0x2000), como lo escribe
 * Dolphin; NULL si su cadena de la FAT está rota */
u8* tarjeta_gci_de(const u8* img, u32 len, const TarjetaFichero* f, u32* gci_len);
/* añade un .gci a la imagen como el SDK (__CARDAllocBlock desde lastSlot+1, la primera entrada libre; directorio y FAT nuevos en la copia
 * que NO es la vigente con checkCode + 1 y sus sumas). -1 con el motivo: tamaño, repetido (mismo juego, compañía y nombre), sin entradas
 * (NOENT) o sin bloques (INSSPACE), imagen sin directorio válido. */
int tarjeta_anadir_gci(u8* img, u32 len, const u8* gci, u32 gci_len, char* err, size_t nerr);
/* quita el fichero `slot` (directorio y FAT nuevos como en anadir; los bloques de datos no se tocan, como CARDDelete). 0 o -1. */
int tarjeta_quitar(u8* img, u32 len, u16 slot, char* err, size_t nerr);
/* el nombre de Dolphin «MAKER-GAME-fichero.gci» (GenerateDefaultGCIFilename + Common::EscapeFileName: «__xx__» para " * / : < > ? \ | 0x7F
 * y < 0x20, «__» → «__5f____5f__»; los bytes ≥ 0x80 también con «__xx__»: Dolphin los pasaría a UTF-8 desde Shift-JIS o CP1252). */
void tarjeta_nombre_gci(const u8* dentry, char* out, size_t n);
/* escritura atómica: «RUTA.tmp» + fsync + rename (Linux), MoveFileEx con REPLACE_EXISTING|WRITE_THROUGH (Windows), y en la Vita (sceIoRename
 * no sobrescribe) RUTA → «RUTA.bak», «RUTA.tmp» → RUTA y borra el .bak. 0, o -1 con errno (el temporal no se queda). */
int tarjeta_escribir_atomico(const char* ruta, const void* datos, size_t len);

/* ---- pruebas: fallos de E/S simulados (los n próximos volcados fallan en la etapa dada: 1 abrir, 2 escribir, 3 rename) ---- */
void gos_tarjeta_fallar_es(int etapa, int n);
/* RKO (08/12/26 11:32) — T9.15 (B): cortes de prueba: la n-ésima operación de E/S (contando desde esta llamada; n = 0 desarma) termina el
 * proceso con _Exit(80 + etapa), como cerrar la app. gos_tarjeta_entorno la arma con SCON4_TARJETA_CORTE=N. */
void gos_tarjeta_corte_es(long n);

/* RKO (08/12/26 11:29) — T9.15 (A): la secuencia .bak de la Vita (tarjeta.c, escribir_bak; también en el PC con -DTARJETA_SECUENCIA_BAK, solo
 * pruebas) tiene las etapas 1 abrir, 2 cada trozo, 4 sync, 5 cerrar, 6 borrar un .bak viejo, 7 RUTA → .bak, 3 .tmp → RUTA, 8 borrar el .bak,
 * 9 .bak → RUTA (recuperar). Lo de abajo es de prueba (el pase TJ del banco y los cortes de B): fuera de él, nada lo toca y no cuesta nada. */
enum {
    TARJETA_TRAZA_VOLCADO = 0,      /* empieza un volcado (gos_tarjeta_volcar con algo que escribir) */
    TARJETA_TRAZA_VOLCADO_FIN,      /* acaba */
    TARJETA_TRAZA_ABRIR,            /* los pasos de la secuencia .bak, ANTES de hacerlos (ruta = el fichero que tocan) */
    TARJETA_TRAZA_ESCRIBIR,
    TARJETA_TRAZA_SYNC,
    TARJETA_TRAZA_CERRAR,
    TARJETA_TRAZA_BORRAR_BAK_VIEJO,
    TARJETA_TRAZA_BAK_A_RUTA,
    TARJETA_TRAZA_RUTA_A_BAK,
    TARJETA_TRAZA_TMP_A_RUTA,
    TARJETA_TRAZA_BORRAR_BAK,
    TARJETA_TRAZA_HECHO,            /* la secuencia acabó bien */
    TARJETA_TRAZA_RECUPERADO        /* recuperar_bak devolvió un .bak a su sitio */
};
/* el gancho (NULL = nada): se llama en la pila del host (en la Vita, dentro de gos_host_call) */
extern void (*gos_tarjeta_traza)(int paso, const char* ruta);
const char* tarjeta_traza_nombre(int paso);
/* escribir el .tmp en trozos de n bytes (0 = de una vez; solo la secuencia .bak) */
void gos_tarjeta_trozo_es(unsigned n);
/* cuentas desde que arrancó el proceso (solo el host las ve; no entran en la simulación) */
typedef struct TarjetaCuentas {
    unsigned operaciones; /* operaciones del CARD acabadas en la ranura A (tarjeta_operacion_acabada) */
    unsigned volcados;    /* volcados con algo que escribir */
    unsigned escritos;    /* tarjeta_escribir_atomico bien */
    unsigned errores;     /* tarjeta_escribir_atomico mal */
    unsigned recuperados; /* .bak devueltos a su sitio */
} TarjetaCuentas;
const TarjetaCuentas* gos_tarjeta_cuentas(void);

/* RKO (11/12/26 10:57) — T9.19 (C): EL VOLCADO DIFERIDO (el tirón al guardar en la Vita: 25-40 ms de E/S en el hilo del juego). Encendido (solo la app de
 * la Vita; el PC y el banco no lo llaman: nada cambia), al acabar cada operación del CARD con gci: el hilo del juego solo CAPTURA los .gci de la
 * imagen y los deja pendientes (la última captura gana); el hilo de E/S de quien lo encendió los VUELCA con gos_tarjeta_diferida_trabajar (la
 * misma secuencia .tmp/sync/.bak, los mismos nombres y «.deleted»). gos_tarjeta_volcar y el atexit esperan antes a que no quede nada.
 *  - gos_tarjeta_diferir(avisar): enciende (avisar despierta al hilo de E/S tras cada captura; se llama desde el hilo del juego); NULL: espera a
 *    vaciar lo pendiente (aquí mismo si nadie lo toma) y apaga. Con el juego quieto (al arrancar, antes de gos_init; al cerrar).
 *  - gos_tarjeta_diferida_trabajar(): en el hilo de E/S; vuelca la captura pendiente si la hay. 1 = volcó una; 0 = nada.
 *  - gos_tarjeta_diferida_esperar(): hasta que no quede nada (la toma él si el hilo no lo hace); un volcado fallido vuelve a poner «sucia». */
typedef struct TarjetaDiferidaCuentas {
    unsigned capturas, sustituidas, volcadas, fallos;
    double captura_us_suma, captura_us_max; /* en el hilo del juego */
    double volcar_ms_suma, volcar_ms_max;   /* en el hilo de E/S */
    unsigned juego_n;                       /* operaciones con volcado (diferido o no) */
    double juego_ms_suma, juego_ms_max;     /* lo que se lleva cada una del hilo del juego (con la llamada al host), diferido o no */
    /* RKO (11/12/26 12:50) — T9.19 (C2): la ventana del diferido (R-4): de la captura (el juego ya sigue) a acabar su volcado en el disco */
    double disco_ms_suma, disco_ms_max;
} TarjetaDiferidaCuentas;
void gos_tarjeta_diferir(void (*avisar)(void));
int gos_tarjeta_diferida_trabajar(void);
void gos_tarjeta_diferida_esperar(void);
const TarjetaDiferidaCuentas* gos_tarjeta_diferida_cuentas(void);
#endif
