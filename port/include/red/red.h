/* RKO (12/12/26 06:15) — T10.7 (F10, red local por retardo; ADR 009, docs/f10/red-estado.md): dos scon4-core juegan la misma partida, cada
 * uno con su mando. En cada frame lógico, cada uno manda por UDP su fila local (la de su fuente: «vivo» o «guion») para el frame f + D
 * (D = retardo fijo) y espera la del otro para el frame f. La fila que entra en el juego es la COMBINADA, la misma en los dos:
 *   - la fila entera del que crea la partida (puertos 3 y 4 y la palabra de PADRead incluidos),
 *   - con el puerto 1 = el puerto «origen» del que crea (por defecto su puerto 1),
 *   - y el puerto 2 = el puerto «origen» del que se une (por defecto, también su puerto 1: cada uno juega con su primer mando).
 *   Si el que crea no tiene fila en ese frame, no hay fila (los dos lo saben). Los D primeros frames, sin fila.
 * Saludo antes de arrancar el juego (red_iniciar, en main: el arranque es determinista y los dos llegan al primer frame lógico solos). El
 * detector de desincronías (hash cada N frames) es T10.9.
 * RKO (12/12/26 07:51) — T10.8, el arranque sincronizado (protocolo v2): en el saludo va la huella de cada PC (código, ISO, sonido, vídeos y
 * las SCON4_* que cambian la simulación); si no coinciden, los dos se niegan (código 2) y dicen qué. Luego el que crea manda su tarjeta
 * (decisión del usuario: los dos juegan con ella, en memoria, sin escribir en disco), y en el primer frame lógico los dos se cruzan el hash
 * del estado (gos_estado_hash): distinto = desincronía (código 5; SCON4_RED_PRUEBA_DESINCRONIA=1 altera el hash de un lado, para probarlo).
 * No depende de la capa de entrada: scon4-core lo registra en ella (entrada_registrar_red). Todo corre en la pila del host.
 * RKO (12/12/26 09:47) — T10.9, el detector de desincronías (protocolo v3): el hash del estado cada N frames lógicos (--red-comprobar N), no
 * solo en el primero. Si los de un mismo frame difieren, los dos PC paran en el MISMO frame F (el que lo ve lo anuncia en sus entradas, F =
 * su frame + D + 2: el otro no puede pasar de ahí sin ellas), vuelcan la RAM de consola de F, la tarjeta con la que empezó la partida y un
 * info.txt en una carpeta de desincronía, y salen con 5. La partida entera se graba (SCON4_PAD_RECORD) en esa misma carpeta; si acaba sin
 * desincronía, se borra al salir. tools/verify/red_desinc.sh compara las dos carpetas y repite la partida para decir quién se separó. */
#ifndef SCON4_RED_H
#define SCON4_RED_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define RED_PALABRAS 13 /* una fila: PADStatus[4] (3 palabras cada uno) + la palabra de PADRead (gcpad.h: EntradaFila) */
#define RED_PUERTO_DEFECTO 7654

typedef struct RedOpciones {
    int crear;          /* 1 = crea la partida (escucha en `puerto`); 0 = se une a host:puerto */
    const char* host;   /* al unirse: IP o nombre */
    uint16_t puerto;
    int retardo;        /* D en frames (0-15). Manda el del que crea: el que se une lo recibe en el saludo */
    int origen;         /* puerto local (0-3) cuyas palabras aporta este PC */
    int espera_s;       /* tope de espera: del saludo (por defecto 120 s) y de cada frame (10 s) */
    int silencio;       /* sin mensajes de progreso (pruebas) */
    int forzar;         /* T10.8: --red-forzar / SCON4_RED_FORZAR=1: juega con un código distinto, desconocido o con cambios sin commit (avisa) */
    unsigned long long (*hash_estado)(void); /* T10.8: el hash del estado (gos_estado_hash, os/pad.c); NULL = sin comprobación */
    /* T10.9 */
    int comprobar;      /* cada cuántos frames lógicos se compara el estado (--red-comprobar N, SCON4_RED_COMPROBAR); 0 = solo el primero */
    int (*volcar_estado)(const char* ruta); /* la RAM de consola a un fichero (gos_estado_volcar, os/pad.c); 0 o -1 */
    void (*alterar_estado)(void);           /* pruebas: SCON4_RED_PRUEBA_DESINC_FRAME=X la llama en el frame X (gos_estado_alterar) */
    /* RKO (12/12/26 12:51) — T10.10: la partida arrancada desde el menú (--red-menu, que pone core/red_menu.c al relanzar) */
    int menu;
    /* la espera: red_iniciar y la tarjeta lo llaman como mucho cada 100 ms mientras esperan, y red_fila tras 1 s sin la entrada del otro;
     * fase 0 = esperando a que se una (crea), 1 = conectando (se une), 2 = la tarjeta, 3 = en el juego. Distinto de 0 = el usuario cancela:
     * red_iniciar y la tarjeta devuelven RED_CANCELADA (en la tarjeta, con la despedida al otro); en el juego, despedida y exit(3).
     * NULL = sin gancho (la línea de órdenes: como siempre) */
    int (*esperando)(int fase);
    /* la partida en marcha se acaba sin que este PC salga (el otro se ha ido o no responde: 3; desincronía: 5): justo antes de exit(codigo).
     * NULL = nada */
    void (*al_terminar)(int codigo);
    /* RKO (12/12/26 18:17) — T10.11b: el nombre de este PC para el otro (va en el saludo y en el anuncio de la búsqueda): --red-nombre X /
     * SCON4_RED_NOMBRE; NULL o «» = el del sistema (red_udp_nombre, al saludar) */
    const char* nombre;
} RedOpciones;
#define RED_CANCELADA 4 /* RKO (12/12/26 12:51) — T10.10: red_iniciar / red_tarjeta_*: el usuario ha cancelado la espera (RedOpciones.esperando) */
#define RED_COMPROBAR_DEFECTO 60

/* T10.8: lo que tiene que coincidir en los dos PC (docs/f10/red-estado.md, «Lo que SÍ tiene que coincidir») */
#define RED_CODIGO_MAX 128
#define RED_OPCIONES_MAX 256
typedef struct RedHuella {
    char codigo[RED_CODIGO_MAX];     /* huella del código («port=… patches=… gen=…», « sucio» si hay cambios sin commit; o «desconocido») */
    uint64_t iso_hash, iso_tam;      /* la ISO entera (red_huella_iso) */
    uint8_t sonido, videos;          /* gos_sonido(), gos_videos() */
    char opciones[RED_OPCIONES_MAX]; /* las SCON4_* que cambian la simulación (red_huella_opciones) */
} RedHuella;

/* El hash de la ISO entera (FNV-1a de 64 bits por palabras de 8 bytes; ~2,5 s en frío) y su tamaño, con caché por ruta, tamaño y fecha en
 * SCON4_RED_HUELLAS (por defecto $XDG_DATA_HOME/scon4/huellas_iso.tsv o %APPDATA%\scon4\huellas_iso.tsv; «0» = sin caché). 0, o -1. */
int red_huella_iso(const char* ruta, uint64_t* hash, uint64_t* tam);
/* «SCON4_O1=…;SCON4_O2=…;…» con las variables que cambian la simulación (vacías si no están). */
void red_huella_opciones(char* out, size_t n);

/* RKO (12/12/26 18:17) — T10.11b: qué no casa entre dos huellas, sin decir nada (0 = se juega; la comparación de verdad, con los mensajes,
 * es la del saludo). Como en el saludo: «desconocido» y «sucio» no casan nunca, salvo con forzar (--red-forzar), que pasa por alto el código. */
#define RED_CASA_CODIGO 1u    /* otro código (otra versión del port) */
#define RED_CASA_ISO 2u       /* otra ISO */
#define RED_CASA_OPCIONES 4u  /* el sonido, los vídeos o las SCON4_* que cambian la simulación */
#define RED_CASA_PROTOCOLO 8u /* otra versión del protocolo de red (la huella ni se lee) */
unsigned red_huella_casa(const RedHuella* yo, const RedHuella* otro, int forzar);

/* RKO (12/12/26 18:17) — T10.11b (buzón 20261212-1814): BUSCAR PARTIDAS EN LA LAN. El que se une manda cada segundo un BUSCA por difusión
 * (red_udp_difusion) y a 127.0.0.1, al puerto de la partida; el que crea, mientras espera al otro (red_iniciar), contesta a quien pregunta
 * con un ANUNCIO: su nombre, su puerto, el retardo, un id de partida y su huella. En el juego no contesta. Los dos paquetes tienen su propia
 * cabecera estable («SC4B» / «SC4A», versión 1 de la búsqueda) para que versiones futuras del protocolo se sigan viendo en la lista (como
 * «otra versión»). Sin hilos: red_buscar se llama en cada vuelta del menú. */
#define RED_NOMBRE_MAX 32
typedef struct RedPartida {
    char nombre[RED_NOMBRE_MAX]; /* el del que crea (UTF-8) */
    uint32_t ip;                 /* desde donde contesta (orden del host); la de la LAN si contesta por las dos (la misma partida en este PC) */
    uint16_t puerto;
    int retardo;
    unsigned casa;               /* 0 = se puede jugar; si no, RED_CASA_* */
    uint64_t id;                 /* el de la partida (el mismo en cada anuncio) */
    uint64_t visto_us;           /* el último anuncio (interno: pasados 3,5 s sin anuncio, fuera de la lista) */
} RedPartida;
typedef struct RedBusca RedBusca;
/* Abre la búsqueda en `puerto` (el de la partida; si está ocupado, en uno cualquiera: lo dice red_buscar_puerto). yo = la huella de este PC
 * y forzar (para RedPartida.casa). NULL = error (red_udp_error). */
RedBusca* red_buscar_abrir(uint16_t puerto, const RedHuella* yo, int forzar);
/* Una vuelta: pregunta si toca (cada segundo), lee los anuncios sin esperar y quita los viejos. En out (hasta cap), las partidas vistas, en
 * el orden en que aparecieron. Devuelve cuántas. */
int red_buscar(RedBusca* b, RedPartida* out, int cap);
uint16_t red_buscar_puerto(const RedBusca* b);
void red_buscar_cerrar(RedBusca* b);

/* Lee `--red-crear [PUERTO]`, `--red-unirse HOST[:PUERTO]`, `--red-retardo N`, `--red-origen K` (y, T10.9, `--red-comprobar N`) de argv (los quita, como las demás
 * opciones de scon4-core) y SCON4_RED_CREAR / SCON4_RED_UNIRSE / SCON4_RED_RETARDO / SCON4_RED_ORIGEN del entorno. Devuelve 1 si se ha
 * pedido red (o rellena `o`), 0 si no, -1 si una opción está mal (con mensaje). */
int red_opciones(int* argc, char** argv, RedOpciones* o);

/* Abre el socket, saluda al otro (bloquea hasta que llega o hasta espera_s) y compara las huellas. 0 = conectados; 2 = las huellas no
 * coinciden (con la lista de diferencias); -1 = error de red (con mensaje). SCON4_RED_PRUEBA_CODIGO=X cambia la huella del código (pruebas). */
int red_iniciar(const RedOpciones* o, const RedHuella* h);

/* T10.8: la tarjeta del que crea. El que crea: red_tarjeta_enviar con su modo (TARJETA_*) y su imagen (NULL/0 sin tarjeta). El que se une:
 * red_tarjeta_recibir (la imagen, con malloc; NULL si no hay). Por trozos de 1 KB con confirmación, saltando los trozos uniformes. 0, o -1. */
int red_tarjeta_enviar(int modo, const uint8_t* img, uint32_t len);
int red_tarjeta_recibir(int* modo, uint8_t** img, uint32_t* len);

/* La fila del frame lógico `frame`: `hay_local` = el PC tiene fila propia en este frame, `local` = sus 13 palabras. Manda la local para
 * frame + D, espera la del otro para `frame` y escribe en `out` la combinada. Devuelve 1 si hay fila combinada, 0 si no. Si el otro se
 * calla más de 10 s o se despide, termina el proceso con un mensaje (exit 3). */
int red_fila(uint32_t frame, int hay_local, const uint32_t local[RED_PALABRAS], uint32_t out[RED_PALABRAS]);

/* T10.9: la carpeta de esta partida para la desincronía: SCON4_RED_DESINC/AAAAMMDD-HHMMSS-crea (o -une; -2, -3… si ya existe), con
 * SCON4_RED_DESINC por defecto $XDG_DATA_HOME/scon4/desinc o %APPDATA%\scon4\desinc. Avisa si hay carpetas de partidas anteriores (no las
 * borra). `iso`: la ruta de la ISO (va a info.txt, para la repetición). `grabacion`: la grabación que ya ha pedido el usuario (SCON4_PAD_RECORD o --grabar), o NULL: entonces escribe en `ruta` la de
 * la carpeta (partida.tsv), que scon4-core pone en SCON4_PAD_RECORD, y se borra al salir si no hubo desincronía. Después de red_iniciar.
 * 0, o -1 (sin carpeta: se juega igual, sin volcados). */
int red_desinc_preparar(const char* iso, const char* grabacion, char* ruta, size_t n);

/* Despedida (la registra red_iniciar con atexit), resumen en stderr y, sin desincronía, el borrado de la grabación de la carpeta. */
void red_terminar(void);

/* RKO (12/12/26 12:51) — T10.10: todos los mensajes de la red de esta partida («…\n» por línea, sin el «scon4: red: » de stderr; los más viejos se pierden pasados ~4 KB),
 * para la pantalla de aviso. Nunca NULL. */
const char* red_mensajes(void);

#ifdef __cplusplus
}
#endif
#endif
