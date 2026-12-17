/* RKO (12/12/26 12:51) — T10.10 (F10, red local; ADR 009; buzón 20261212-1230/1233/1238): la partida en red arrancada desde el menú F10.
 *
 * La red empieza ANTES que el juego (el saludo, la huella, la tarjeta y el primer frame, iguales en los dos PC), así que el menú no la enciende
 * en caliente: RELANZA el port. «Crear» / «Unirse» (pestaña Red, entreno_menu.cpp) salen por el mismo camino que «Salir del port» (exit(0):
 * atexit guarda la tarjeta y cierra el sonido, la ventana, la grabación…) y el ÚLTIMO atexit, el primero que se registra (red_menu_iniciar, al
 * principio de main), llama a plat_relanzar con los argumentos de este arranque, sin los --red-* viejos y con los nuevos más --red-menu.
 *
 * Con --red-menu (RedOpciones.menu), la red lleva los ganchos de aquí:
 *   - la ESPERA (esperando): la pantalla «Esperando al otro jugador…» / «Conectando…» / «Pasando la tarjeta…» con «Cancelar»; cancelar
 *     relanza el port SIN red;
 *   - el AVISO (red_menu_fallo, al_terminar): si no se juega (huellas, red) o la partida termina sin que este PC salga (el otro se ha ido, no
 *     responde, desincronía), el motivo (red_mensajes) con «Aceptar», que relanza el port SIN red.
 * Cerrar la ventana en esas pantallas sale del port sin relanzar. Salir del port (Back+Start, cerrar la ventana) en la partida, igual.
 *
 * Pruebas (con la ventana oculta, sin manos):
 *   SCON4_RED_MENU_PRUEBA=F:crear | F:unirse:IP  en el frame lógico F, lo mismo que confirmar la fila del menú (em_red_prueba; puerto y
 *                                                retardo de [red] del entreno.ini). El hijo ya no la ve (se quita del entorno).
 *   SCON4_RED_MENU_PRUEBA=F:buscar               RKO (12/12/26 18:17) — T10.11b: desde el frame F, busca partidas en la LAN (como la pestaña
 *                                                Red) y se une a la primera que case, como elegirla en la lista; 20 s sin ninguna, lo dice y
 *                                                sigue sin red (SCON4_RED_PRUEBA_BUSCAR_S=S: S segundos en vez de 20).
 *   SCON4_RED_PRUEBA_CANCELAR=S                  en la espera, «Cancelar» solo a los S segundos de aparecer.
 *   SCON4_RED_PRUEBA_ACEPTAR=S                   en el aviso, «Aceptar» solo a los S segundos de aparecer. */
#if defined(SCON4_RED) && defined(SCON4_VENTANA)
#include "red_menu.h"

#include "entreno.h"
#include "plat/relanzar.h"
#include "red/red.h"
#include "red/red_udp.h"
#include "ventana.h"

#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif

void gos_host_call(void (*fn)(void*), void* arg);
extern void (*gos_visor_despues)(void);

#define MAX_ARGS 96

static struct {
    int argc;
    char* argv[MAX_ARGS];       /* los de este arranque (copias) */
    char* nuevo[MAX_ARGS + 8];  /* los del relanzamiento (apuntan a argv o a txt) */
    char txt[4][64];
    int armado;                 /* relanzar al salir */
    int cancelado, cerrada;     /* el usuario canceló la espera / cerró la ventana en una pantalla */
    const RedOpciones* ro;      /* la partida en red de este arranque (con --red-menu) */
    char ip_local[48];
    double t_pantalla;          /* SCON4_RED_PRUEBA_CANCELAR / _ACEPTAR: cuándo apareció la pantalla de ahora (0 = ninguna) */
    double cancelar_s, aceptar_s; /* SCON4_RED_PRUEBA_CANCELAR / _ACEPTAR (< 0 = sin) */
    uint32_t prueba_f, frames;  /* SCON4_RED_MENU_PRUEBA */
    int prueba_crear;
    char prueba_ip[64];
    void (*despues)(void);      /* el gancho que había en gos_visor_despues */
    /* RKO (12/12/26 18:17) — T10.11b: la búsqueda de partidas (pestaña Red y F:buscar) */
    const char* iso;            /* la del arranque (red_menu_registrar), para la huella */
    RedHuella yo;
    int huella;                 /* 1 = yo ya calculada; -1 = no se pudo (la ISO) */
    int forzar;                 /* --red-forzar o SCON4_RED_FORZAR: el código distinto no cuenta en la lista */
    RedBusca* busca;
    int busca_puerto;
    double busca_reintento;     /* sin red: cuándo se vuelve a intentar abrir la búsqueda */
    int prueba_buscar;          /* F:buscar */
    double prueba_buscar_fin;
    int prueba_vistas;          /* cuántas se dijeron la última vez (se dice la lista solo si cambia) */
    char* grabar;               /* SCON4_PAD_RECORD al arrancar (NULL = sin): red_arranque la cambia por la de la carpeta de desincronías */
} M;

static double ahora_s(void) {
#ifdef _WIN32
    return (double)GetTickCount64() / 1000.0;
#else
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return (double)t.tv_sec + (double)t.tv_nsec / 1e9;
#endif
}

static void dormir_ms(int ms) {
#ifdef _WIN32
    Sleep((DWORD)ms);
#else
    struct timespec t = {0, (long)ms * 1000000L};
    nanosleep(&t, NULL);
#endif
}

static void quitar_entorno(const char* k) {
#ifdef _WIN32
    _putenv_s(k, "");
#else
    unsetenv(k);
#endif
}

/* el último atexit: con todo ya cerrado, el port otra vez */
static void al_salir(void) {
    if (!M.armado) return;
    fprintf(stderr, "scon4: relanzando el port:");
    for (int i = 0; M.nuevo[i]; i++) fprintf(stderr, " %s", M.nuevo[i]);
    fprintf(stderr, "\n");
    plat_relanzar(M.nuevo);
    fprintf(stderr, "scon4: no se puede relanzar el port: %s\n", strerror(errno));
    fflush(stderr);
    _exit(1); /* dentro de exit(): otro exit() no vale */
}

void red_menu_iniciar(int argc, char** argv) {
    const char* g = getenv("SCON4_PAD_RECORD");
    M.grabar = g && *g ? strdup(g) : NULL;
    M.argc = argc < MAX_ARGS ? argc : MAX_ARGS - 1;
    for (int i = 0; i < M.argc; i++) M.argv[i] = argv[i] ? strdup(argv[i]) : NULL;
    const char* c = getenv("SCON4_RED_PRUEBA_CANCELAR");
    const char* a = getenv("SCON4_RED_PRUEBA_ACEPTAR");
    M.cancelar_s = c && *c ? strtod(c, NULL) : -1;
    M.aceptar_s = a && *a ? strtod(a, NULL) : -1;
    atexit(al_salir); /* el primero: corre el último */
}

static int es_numero(const char* s) {
    if (!s || !*s) return 0;
    for (; *s; s++)
        if (*s < '0' || *s > '9') return 0;
    return 1;
}

/* modo 0 = sin red; 1 = crear; 2 = unirse a ip */
static void armar(int modo, const char* ip, int puerto, int retardo) {
    int n = 0;
    for (int i = 0; i < M.argc && n < MAX_ARGS; i++) {
        const char* a = M.argv[i];
        if (i > 0 && a && strncmp(a, "--red-", 6) == 0) {
            if (strcmp(a, "--red-crear") == 0) {
                if (i + 1 < M.argc && es_numero(M.argv[i + 1])) i++;
                continue;
            }
            if (strcmp(a, "--red-unirse") == 0 || strcmp(a, "--red-retardo") == 0 || strcmp(a, "--red-nombre") == 0) { /* T10.11b: + nombre */
                i++;
                continue;
            }
            if (strcmp(a, "--red-menu") == 0) continue;
            /* --red-comprobar, --red-origen y --red-forzar se quedan (las puso quien arrancó el port) */
        }
        M.nuevo[n++] = M.argv[i];
    }
    if (modo) {
        snprintf(M.txt[0], sizeof M.txt[0], "%d", puerto);
        snprintf(M.txt[1], sizeof M.txt[1], "%s:%d", ip ? ip : "", puerto);
        snprintf(M.txt[2], sizeof M.txt[2], "%d", retardo);
        M.nuevo[n++] = "--red-menu";
        M.nuevo[n++] = modo == 1 ? "--red-crear" : "--red-unirse";
        M.nuevo[n++] = modo == 1 ? M.txt[0] : M.txt[1];
        M.nuevo[n++] = "--red-retardo";
        M.nuevo[n++] = M.txt[2];
        /* RKO (12/12/26 18:17) — T10.11b: el nombre de [red] (sin él, el del sistema: red.c) */
        const EntrenoOpciones* eo = eo_opciones();
        if (eo && eo->red_nombre[0]) {
            snprintf(M.txt[3], sizeof M.txt[3], "%.*s", (int)sizeof eo->red_nombre, eo->red_nombre);
            M.nuevo[n++] = "--red-nombre";
            M.nuevo[n++] = M.txt[3];
        }
    }
    M.nuevo[n] = NULL;
    /* que el hijo no repita la prueba ni lo pida otra vez por el entorno */
    quitar_entorno("SCON4_RED_MENU_PRUEBA");
    quitar_entorno("SCON4_RED_CREAR");
    quitar_entorno("SCON4_RED_UNIRSE");
    /* la grabación, la de este arranque: la de la partida en red (en su carpeta de desincronías, que se borra al salir) no es del hijo */
    if (M.grabar) {
#ifdef _WIN32
        _putenv_s("SCON4_PAD_RECORD", M.grabar);
#else
        setenv("SCON4_PAD_RECORD", M.grabar, 1);
#endif
    } else {
        quitar_entorno("SCON4_PAD_RECORD");
    }
    M.armado = 1;
}

/* EmRed.lanzar: «Crear» / «Unirse» confirmados (o la prueba) */
static void lanzar(int crear, const char* ip, int puerto, int retardo) {
    if (!crear && (!ip || !*ip)) return;
    fprintf(stderr, "scon4: red: desde el menú: %s %s%s%d (retardo %d); se relanza el port\n", crear ? "crear la partida en el puerto" : "unirse a",
            crear ? "" : ip, crear ? "" : ":", puerto, retardo);
    armar(crear ? 1 : 2, ip, puerto, retardo);
    exit(0);
}

/* RKO (12/12/26 18:17) — T10.11b: EmRed.buscar / buscar_parar (la pestaña Red, en cada vuelta del menú) */
static void buscar_parar(void) {
    red_buscar_cerrar(M.busca);
    M.busca = NULL;
}

static int buscar_en(int puerto, RedPartida* p, int cap) {
    if (M.busca && M.busca_puerto != puerto) buscar_parar(); /* han cambiado el puerto en la pestaña */
    if (!M.busca) {
        if (ahora_s() < M.busca_reintento) return -1;
        if (!M.huella) {
            M.huella = M.iso && scon4_red_huella(M.iso, &M.yo) == 0 ? 1 : -1;
            fprintf(stderr, "scon4: red: buscando partidas en la LAN (puerto %d)%s\n", puerto,
                    M.huella < 0 ? "; sin la huella de este PC: ninguna casará" : "");
        }
        M.busca = red_buscar_abrir((uint16_t)puerto, &M.yo, M.forzar);
        if (!M.busca) {
            M.busca_reintento = ahora_s() + 2.0;
            return -1;
        }
        M.busca_puerto = puerto;
    }
    const int n = red_buscar(M.busca, p, cap);
    if (M.huella < 0)
        for (int i = 0; i < n; i++) p[i].casa |= RED_CASA_ISO;
    return n;
}

static int buscar(int puerto, EmPartida* out, int cap) {
    RedPartida p[16];
    const int n = buscar_en(puerto, p, cap < 16 ? cap : 16);
    for (int i = 0; i < n; i++) {
        memset(&out[i], 0, sizeof out[i]);
        memcpy(out[i].nombre, p[i].nombre, sizeof out[i].nombre - 1); /* los dos de 32: RedPartida ya termina en 0 */
        snprintf(out[i].ip, sizeof out[i].ip, "%u.%u.%u.%u", (unsigned)(p[i].ip >> 24), (unsigned)(p[i].ip >> 16 & 255),
                 (unsigned)(p[i].ip >> 8 & 255), (unsigned)(p[i].ip & 255));
        out[i].puerto = p[i].puerto, out[i].retardo = p[i].retardo, out[i].casa = p[i].casa;
    }
    return n;
}

static const EmRed EMRED = {red_udp_ip_local, lanzar, red_udp_nombre, buscar, buscar_parar};

/* SCON4_RED_MENU_PRUEBA: en el frame lógico F, en la pila del host (como la pausa) */
static void prueba_host(void* arg) {
    (void)arg;
    fprintf(stderr, "scon4: SCON4_RED_MENU_PRUEBA: frame lógico %u: %s\n", M.frames,
            M.prueba_buscar ? "buscar" : M.prueba_crear ? "crear" : M.prueba_ip);
    if (M.prueba_buscar) { /* T10.11b: desde aquí, una vuelta de la búsqueda por frame (prueba_buscar_host) */
        const char* s = getenv("SCON4_RED_PRUEBA_BUSCAR_S");
        M.prueba_buscar_fin = ahora_s() + (s && *s ? strtod(s, NULL) : 20.0);
        M.prueba_vistas = -1;
        return;
    }
    em_red_prueba(M.prueba_crear, M.prueba_crear ? NULL : M.prueba_ip);
}

/* RKO (12/12/26 18:17) — T10.11b: F:buscar, una vuelta por frame: la primera partida que case, como elegirla en la lista */
static void prueba_buscar_host(void* arg) {
    (void)arg;
    EmPartida p[16];
    const EntrenoOpciones* eo = eo_opciones();
    const int n = buscar(eo ? eo->red_puerto : RED_PUERTO_DEFECTO, p, 16);
    for (int i = 0; i < n; i++) {
        if (n != M.prueba_vistas) /* la lista, solo cuando cambia cuántas hay */
            fprintf(stderr, "scon4: SCON4_RED_MENU_PRUEBA: vista «%s» en %s:%d (retardo %d, casa %u)\n", p[i].nombre, p[i].ip, p[i].puerto,
                    p[i].retardo, p[i].casa);
        if (p[i].casa) continue;
        M.prueba_buscar = 0;
        buscar_parar();
        lanzar(0, p[i].ip, p[i].puerto, eo ? eo->red_retardo : 2); /* no vuelve */
    }
    M.prueba_vistas = n;
    if (M.prueba_buscar && ahora_s() > M.prueba_buscar_fin) {
        fprintf(stderr, "scon4: SCON4_RED_MENU_PRUEBA: ninguna partida que case en el plazo; se sigue sin red\n");
        M.prueba_buscar = 0;
        buscar_parar();
    }
}

static void prueba_frame(void) {
    if (M.despues) M.despues();
    if (++M.frames == M.prueba_f) gos_host_call(prueba_host, NULL);
    else if (M.prueba_buscar && M.frames > M.prueba_f) gos_host_call(prueba_buscar_host, NULL); /* T10.11b */
}

int red_menu_registrar(const char* iso) {
    const char* p = getenv("SCON4_RED_MENU_PRUEBA");
    const char* fz = getenv("SCON4_RED_FORZAR");
    M.iso = iso; /* T10.11b */
    M.forzar = fz && *fz && strcmp(fz, "0") != 0;
    for (int i = 1; i < M.argc; i++) M.forzar |= M.argv[i] && strcmp(M.argv[i], "--red-forzar") == 0;
    if (red_udp_iniciar() != 0) return -1; /* Winsock para la IP local (en POSIX, nada) */
    em_red_registrar(&EMRED);
    if (p && *p) {
        char modo[16] = "";
        unsigned f = 0;
        int k = 0;
        if (sscanf(p, "%u:%15[a-z]%n", &f, modo, &k) < 2 || f == 0 ||
            (strcmp(modo, "crear") != 0 && strcmp(modo, "unirse") != 0 && strcmp(modo, "buscar") != 0) ||
            (strcmp(modo, "unirse") == 0 && (p[k] != ':' || !p[k + 1]))) {
            fprintf(stderr, "scon4: SCON4_RED_MENU_PRUEBA=%s: F:crear, F:unirse:IP o F:buscar\n", p);
            return -1;
        }
        M.prueba_f = f, M.prueba_crear = modo[0] == 'c', M.prueba_buscar = modo[0] == 'b'; /* T10.11b: + buscar */
        if (modo[0] == 'u') snprintf(M.prueba_ip, sizeof M.prueba_ip, "%s", p + k + 1);
        M.despues = gos_visor_despues;
        gos_visor_despues = prueba_frame;
    }
    return 0;
}

/* SCON4_RED_PRUEBA_CANCELAR / _ACEPTAR: ¿toca pulsar ya? (s segundos desde que apareció esta pantalla) */
static int tecla_prueba(double s) {
    if (s < 0) return 0;
    if (M.t_pantalla == 0) M.t_pantalla = ahora_s();
    return ahora_s() - M.t_pantalla >= s;
}

/* RedOpciones.esperando */
static int esperando(int fase) {
    VentanaRedPantalla p;
    memset(&p, 0, sizeof p);
    p.tipo = 0, p.fase = fase;
    p.ip = fase == 0 ? M.ip_local : M.ro->host;
    p.puerto = M.ro->puerto, p.retardo = M.ro->retardo;
    if (fase == 0 && !M.ip_local[0] && red_udp_ip_local(M.ip_local, sizeof M.ip_local) != 0) snprintf(M.ip_local, sizeof M.ip_local, "?");
    int r = ventana_red_pantalla(&p, fase == 3);
    if (r == 0 && tecla_prueba(M.cancelar_s)) {
        fprintf(stderr, "scon4: SCON4_RED_PRUEBA_CANCELAR: «Cancelar» en la espera (fase %d)\n", fase);
        r = 1;
    }
    if (r == 0) return 0;
    M.cancelado = 1;
    if (r == 2) M.cerrada = 1;
    ventana_red_pantalla_fin();
    return 1;
}

/* el aviso hasta «Aceptar» (o la ventana cerrada); en_juego: desde el gancho del mando */
static void aviso(int terminada, int en_juego) {
    VentanaRedPantalla p;
    memset(&p, 0, sizeof p);
    p.tipo = 1, p.terminada = terminada, p.detalle = red_mensajes();
    M.t_pantalla = 0;
    while (ventana_activa()) {
        int r = ventana_red_pantalla(&p, en_juego);
        if (r == 0 && tecla_prueba(M.aceptar_s)) {
            fprintf(stderr, "scon4: SCON4_RED_PRUEBA_ACEPTAR: «Aceptar» en el aviso\n");
            r = 1;
        }
        if (r == 2) M.cerrada = 1;
        if (r) break;
        dormir_ms(16);
    }
    ventana_red_pantalla_fin();
}

/* RedOpciones.al_terminar: la partida se acaba sin que este PC salga */
static void al_terminar(int codigo) {
    (void)codigo;
    if (!M.cancelado && !M.cerrada) aviso(1, 1);
    if (!M.cerrada) armar(0, NULL, 0, 0);
}

void red_menu_ganchos(RedOpciones* ro) {
    if (!ro->menu || !ventana_activa()) return;
    M.ro = ro;
    ro->esperando = esperando;
    ro->al_terminar = al_terminar;
}

void red_menu_conectado(void) {
    if (M.ro) ventana_red_pantalla_fin();
    M.t_pantalla = 0;
}

int red_menu_fallo(int r) {
    if (!M.ro) return r;
    if (r != RED_CANCELADA && !M.cerrada) aviso(0, 0);
    if (!M.cerrada) armar(0, NULL, 0, 0);
    return 0;
}
#endif
