/* RKO (07/11/26 12:29) — T7.12b (C): lo que la Vita no da como en Linux (ADR 005): el entorno (no hay getenv del sistema: un fichero
 * env.txt con VAR=valor que se carga al arrancar con setenv, así las 36 lecturas de getenv del port siguen igual), las rutas
 * (ux0:data/scon4/), el reloj en microsegundos, el reloj de la CPU y el relanzado del propio programa (un proceso no puede
 * arrancar el juego dos veces: el banco encadena escenarios relanzándose). Compila también en Linux (banco de prueba en el
 * PC, mismo código): allí las rutas son relativas a una carpeta que se pasa al arrancar y no hay relanzado. */
#ifndef SCON4_VITA_PLATAFORMA_H
#define SCON4_VITA_PLATAFORMA_H
#include <stdint.h>

/* Carpeta de datos del port: ux0:data/scon4 en la Vita; en Linux, la que se le diga (por defecto «.»). Sin barra final. */
const char* plat_dir(void);
void plat_set_dir(const char* dir);

/* Lee FICHERO (líneas VAR=valor; «#» al principio = comentario; espacios alrededor del = y \r finales fuera; un valor vacío
 * quita la variable) y hace setenv con cada una (pisa lo que hubiera). Devuelve cuántas cargó, o -1 si no existe el fichero.
 * Una línea mal formada se salta y se cuenta en *malas (si no es NULL). */
int plat_entorno_cargar(const char* fichero, int* malas);

/* Microsegundos de un reloj monótono del proceso (Vita: sceKernelGetProcessTimeWide; Linux: CLOCK_MONOTONIC). */
uint64_t plat_us(void);

/* Crea la carpeta (y no se queja si ya existe). 0 = OK. */
int plat_mkdir(const char* ruta);

/* Reloj de la CPU en MHz: pide MHZ (0 = no tocarlo) y devuelve el que queda (Linux: 0, desconocido). */
int plat_cpu_mhz(int mhz);

/* RKO (07/11/26 16:11) — T7.12b (C): la pila del hilo para el trampolín de las llamadas al sistema (trampolin.S). Llamar lo PRIMERO en main,
 * en el hilo principal y antes de crear ninguna corrutina: guarda los límites de la pila del hilo (sceKernelGetThreadInfo) y fija la zona
 * del trampolín 64 KiB por debajo del SP de ese momento (lo que hay encima, los marcos de main y del planificador, sigue vivo mientras
 * corre el juego). 0 = OK; en Linux no hace nada. plat_pila_hilo_txt describe los límites y cuántas llamadas han cambiado de pila. */
int plat_pila_hilo_init(void);
const char* plat_pila_hilo_txt(char* buf, unsigned n);
unsigned plat_pila_hilo_cambios(void);
/* RKO (03/12/26 07:24) — T9.12 (A): el trampolín es POR HILO (trampolin.S): cada hilo registrado tiene su registro {lo, hi, tope, cambios} en una
 * tabla de PLAT_HILOS_MAX y un puntero a él en el hueco PLAT_TLS_HUECO de su TLS, que el trampolín lee con TPIDRURO (TPIDRURO − 0x800 + 4·hueco
 * = sceKernelGetTLSAddr(hueco); se comprueba al registrar). Un hilo sin registrar (hueco a 0: el principal, los del sistema, los de vitaGL)
 * llama directo. Las de arriba siguen: plat_pila_hilo_init() = plat_hilo_registrar(NULL, 0) (el hilo «scon4-juego», desde banco_main),
 * plat_pila_hilo_txt = plat_hilo_txt, plat_pila_hilo_cambios = plat_hilo_cambios_total y plat_pila_hilo_apagar = plat_trampolin_apagar.
 * En Linux: registrar/quitar/apagar no hacen nada (0), los contadores dan 0, plat_hilo_crear/esperar son pthread y plat_llamar_en_pila llama
 * directo. Huecos ocupados que se respetan: 0-9 (kernel/SceLibKernel), 0x40 (SceNet), 0x41 (fibras), 0x88 (SceLibc), 0x89 (newlib). */
#define PLAT_TLS_HUECO 0xFC
#define PLAT_HILOS_MAX 16
/* Registra el hilo que llama, DESDE SU PILA (no desde una corrutina): límites con sceKernelGetThreadInfo; zona del trampolín = del fondo de la
 * pila a (SP − margen) & ~7 (margen 0 = 64 KiB). nombre NULL = el del hilo. Volver a registrar actualiza el registro (los cambios siguen).
 * 0 = OK; -1 sin info del hilo, -2 SP fuera de su pila, -3 zona < 16 KiB o fuera de la pila, -4 tabla llena, -5 hueco de TLS ocupado por
 * otro o en otro sitio que TPIDRURO − 0x800 + 4·hueco, -6 trampolín apagado. */
int plat_hilo_registrar(const char* nombre, unsigned margen);
/* Para pruebas: el registro con límites a mano. Exige lo < hi y [tope − 16 KiB, tope] dentro de la pila REAL del hilo (tope puede quedar por
 * debajo de lo: el trampolín solo mira tope); tope se redondea a 8. Mismos códigos.
 * RKO (03/12/26 07:56) — T9.12 (R): OJO con la zona FUERA de [lo, hi): lo que el sistema llame de vuelta mientras corre en la zona (la callback
 * de sceKernelCheckCallback…) no puede llamar a importadas: el trampolín volvería a cambiar a tope y pisaría la llamada en curso. Con la zona
 * dentro de [lo, hi) (plat_hilo_registrar, plat_hilo_crear) la llamada anidada va directa. */
int plat_hilo_registrar_zona(const char* nombre, uint32_t lo, uint32_t hi, uint32_t tope);
void plat_hilo_quitar(void);   /* el hilo que llama: hueco a 0, sus cambios pasan al total y el registro se reutiliza */
int plat_hilo_registrado(void); /* 1 sí, 0 no; Linux: -1 */
int plat_hilo_limites(uint32_t* lo, uint32_t* hi, uint32_t* tope); /* los del registro del hilo que llama: 0 = OK, -1 sin registrar */
/* Crea Y arranca un hilo que se registra antes de fn (zona = pila/4 en [16, 64] KiB, en el FONDO de su pila) y se quita al volver de fn (volver,
 * no sceKernelExitThread). nucleos: bit k = núcleo k (0-2; el 3, 4.º núcleo con CapUnlocker, = SCE 0x80000); 0 = cualquiera. prioridad 0 = la de
 * serie (0x10000100). Devuelve el SceUID (Linux: un índice) ≥ 0, o < 0. */
int plat_hilo_crear(const char* nombre, int (*fn)(void*), void* arg, unsigned pila, unsigned nucleos, int prioridad);
/* us = 0: sin límite. 0 = acabó y queda BORRADO (*estado = lo que devolvió fn, si estado no es NULL), 1 = se acabó el tiempo (sigue vivo), < 0 error */
int plat_hilo_esperar(int h, int* estado, unsigned us);
int plat_hilo_fallos(void);              /* hilos de plat_hilo_crear que no pudieron registrarse (corrieron directos) */
unsigned plat_hilo_cambios(void);        /* llamadas del hilo que llama que han cambiado de pila (0 sin registrar) */
unsigned plat_hilo_cambios_total(void);  /* las de todos: registros vivos + quitados */
const char* plat_hilo_txt(char* buf, unsigned n); /* una línea por registro vivo (nombre, uid, lo-hi, tope, cambios) y los totales */
void plat_trampolin_apagar(void);        /* global: todos los registros a «directo» y ya no se registra nada (plat_salir, plat_relanzar) */
/* fn(arg) con el SP en tope (se alinea a 8 hacia abajo) y vuelta a la pila de antes; Linux: fn(arg) directo. Ayuda para pruebas y medidas. */
int plat_llamar_en_pila(void* tope, int (*fn)(void*), void* arg);

/* Vuelve a arrancar este mismo programa con ARGV (terminado en NULL; sin argv[0]). Solo vuelve si falla (-1). */
int plat_relanzar(char* const argv[]);
/* RKO (07/11/26 17:19) — T7.12b (A): el juego en un hilo con pila GRANDE (Vita: sceKernelCreateThread; prueba de mayor a menor y deja en
 * *pila_bytes la que aceptó el kernel) y espera a que acabe; en Linux llama a fn directamente. Devuelve lo que devuelve fn (o < 0 si no
 * pudo crear el hilo). plat_pilas_juego: llamada DESDE ese hilo, el bloque de 8 MiB (alineado a 4 KiB) para la ventana de pilas de
 * consola (gmem_fijar_pilas), en la parte baja de la pila del hilo, con guarda y sin tocar la zona del trampolín ni los marcos del host;
 * en Linux, NULL (gmem_init lo pide al montón). plat_sp_en_pila_hilo: 1 si sp está dentro de la pila del hilo (Linux: -1, no aplica). */
int plat_hilo_juego(int (*fn)(int, char**), int argc, char** argv, unsigned* pila_bytes);
int plat_pilas_juego(void** pilas, void** zona_host, unsigned* zona_host_n, char* msg, unsigned len); /* zona_host: pilas de coro_create_host */
int plat_sp_en_pila_hilo(uint32_t sp);
/* RKO (03/12/26 07:24) — T9.12 (A): con el trampolín por hilo el apagado ya no es imprescindible (el principal no se registra y la pila borrada del
 * juego se lleva su TLS), pero se queda como red. */
/* RKO (07/11/26 18:06) — T7.12b (orq.): salir del proceso con el trampolín apagado (Vita: sceKernelExitProcess; Linux: exit). Usarla SIEMPRE en
 * vez de sceKernelExitProcess: si no, los finalizadores de la libc, que corren en el hilo principal, saltan a la zona del trampolín de
 * la pila del hilo del juego. plat_relanzar también lo apaga. */
void plat_pila_hilo_apagar(void);
void plat_salir(int codigo);
/* RKO (25/11/26 21:04) — T9.1 (A): lo que hay que hacer antes de que el proceso acabe (plat_salir y plat_relanzar lo llaman una vez, con el trampolín
 * todavía encendido): el banco descarga ahí libperf (banco_zonas.c). NULL = nada. */
extern void (*plat_al_salir)(void);
#endif
