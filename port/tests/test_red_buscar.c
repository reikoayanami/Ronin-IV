/* RKO (12/12/26 18:17) — T10.11b (F10, red local; buzón 20261212-1814): la prueba de la búsqueda de partidas en la LAN (red.h: red_buscar_*).
 * La misma en Linux y en Windows. Un hilo crea una partida (red_iniciar, que espera a alguien 5 s y contesta a quien busca); el principal la
 * busca como el menú (el puerto de la partida está ocupado: la búsqueda cae en uno cualquiera y la encuentra por 127.0.0.1):
 *   - sale en la lista con su nombre, su puerto y su retardo, y casa (misma huella);
 *   - con otro código no casa (RED_CASA_CODIGO), salvo con forzar; con otra ISO tampoco (RED_CASA_ISO); con otras opciones (RED_CASA_OPCIONES);
 *   - la misma partida no sale dos veces (contesta por 127.0.0.1 y, si hay red, por la difusión de la LAN);
 *   - cuando la partida deja de esperar, sale de la lista (3,5 s sin anuncio);
 *   - RKO (12/12/26 18:28): si la búsqueda tiene el puerto de la partida (la abrió antes, como otra ventana de este PC), al crear se lo pide
 *     (SUELTA por 127.0.0.1), lo suelta y la partida se crea y se ve igual.
 * Además red_udp_nombre y red_udp_difusion (≥ 1 dirección: la de 255.255.255.255, aunque no haya red). Sale 0 si todo va bien. */
#include "red/red.h"
#include "red/red_udp.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#ifdef _WIN32
#include <windows.h>
#else
#include <pthread.h>
#endif

static int fallos;
#define MIRA(c)                                                                                                                       \
    do {                                                                                                                              \
        if (!(c)) printf("FALLA %s:%d: %s (%s)\n", __FILE__, __LINE__, #c, red_udp_error()), fallos++;                                \
    } while (0)

static RedOpciones g_o;
static RedHuella g_h;
static volatile int g_fin;

static void dormir_ms(int ms) {
#ifdef _WIN32
    Sleep((DWORD)ms);
#else
    struct timespec t = {ms / 1000, (long)(ms % 1000) * 1000000L};
    nanosleep(&t, NULL);
#endif
}

static double ahora_s(void) {
#ifdef _WIN32
    return (double)GetTickCount64() / 1000.0;
#else
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return (double)t.tv_sec + (double)t.tv_nsec / 1e9;
#endif
}

#ifdef _WIN32
static DWORD WINAPI crea(LPVOID a) {
#else
static void* crea(void* a) {
#endif
    (void)a;
    const int r = red_iniciar(&g_o, &g_h); /* nadie se une: -1 a los espera_s */
    if (r != -1) printf("FALLA: red_iniciar devolvió %d (se esperaba -1: nadie se une)\n", r), fallos++;
    g_fin = 1;
    return 0;
}

/* busca durante s segundos; la lista de la última vuelta en p (devuelve cuántas) */
static int buscar_un_rato(RedBusca* b, RedPartida* p, int cap, double s, int hasta_que_haya) {
    const double fin = ahora_s() + s;
    int n = 0;
    while (ahora_s() < fin) {
        n = red_buscar(b, p, cap);
        if (hasta_que_haya && n > 0) break;
        dormir_ms(20);
    }
    return n;
}

int main(void) {
    char nombre[RED_NOMBRE_MAX];
    MIRA(red_udp_iniciar() == 0);
    MIRA(red_udp_nombre(nombre, sizeof nombre) == 0 && nombre[0]);
    {
        char corto[3];
        MIRA(red_udp_nombre(corto, sizeof corto) == 0 && strlen(corto) <= 2);
    }
    {
        RedUdp* u = red_udp_abrir(0);
        const char x[] = "SCON4 difusion";
        MIRA(u && red_udp_difusion(u, 9, x, sizeof x) >= 1); /* al puerto 9 (discard): nadie escucha */
        red_udp_cerrar(u);
    }

    /* la partida: un puerto al azar (otra prueba puede estar en el 7654) */
    srand((unsigned)time(NULL) ^ (unsigned)(size_t)&g_o);
    const uint16_t puerto = (uint16_t)(30000 + rand() % 20000);
    memset(&g_h, 0, sizeof g_h);
    snprintf(g_h.codigo, sizeof g_h.codigo, "port=111111111111 patches=222222222222 gen=333333333333");
    g_h.iso_hash = 0x1234567890abcdefull, g_h.iso_tam = 1459978240ull, g_h.sonido = 1;
    memset(&g_o, 0, sizeof g_o);
    g_o.crear = 1, g_o.puerto = puerto, g_o.retardo = 3, g_o.espera_s = 5, g_o.silencio = 1, g_o.comprobar = 60;
    g_o.nombre = "prueba-crea";
#ifdef _WIN32
    HANDLE hilo = CreateThread(NULL, 0, crea, NULL, 0, NULL);
    MIRA(hilo != NULL);
#else
    pthread_t hilo;
    MIRA(pthread_create(&hilo, NULL, crea, NULL) == 0);
#endif
    dormir_ms(200); /* que abra el puerto */

    /* la misma huella: sale y casa */
    RedPartida p[8];
    RedBusca* b = red_buscar_abrir(puerto, &g_h, 0);
    MIRA(b != NULL);
    MIRA(b && red_buscar_puerto(b) != 0 && red_buscar_puerto(b) != puerto); /* el de la partida está ocupado: otro */
    int n = buscar_un_rato(b, p, 8, 2.0, 1);
    n = buscar_un_rato(b, p, 8, 1.2, 0); /* otra vuelta de BUSCA: que no se repita (127.0.0.1 y la LAN) */
    MIRA(n == 1);
    if (n >= 1) {
        MIRA(strcmp(p[0].nombre, "prueba-crea") == 0);
        MIRA(p[0].puerto == puerto);
        MIRA(p[0].retardo == 3);
        MIRA(p[0].casa == 0);
        MIRA(p[0].ip != 0);
        printf("vista: «%s» en %u.%u.%u.%u:%u, retardo %d, casa %u\n", p[0].nombre, p[0].ip >> 24, p[0].ip >> 16 & 255, p[0].ip >> 8 & 255,
               p[0].ip & 255, p[0].puerto, p[0].retardo, p[0].casa);
    }
    red_buscar_cerrar(b);

    /* otro código: no casa; con forzar, sí */
    RedHuella otra = g_h;
    snprintf(otra.codigo, sizeof otra.codigo, "port=999999999999 patches=222222222222 gen=333333333333");
    b = red_buscar_abrir(puerto, &otra, 0);
    n = buscar_un_rato(b, p, 8, 2.0, 1);
    MIRA(n == 1 && p[0].casa == RED_CASA_CODIGO);
    red_buscar_cerrar(b);
    b = red_buscar_abrir(puerto, &otra, 1);
    n = buscar_un_rato(b, p, 8, 2.0, 1);
    MIRA(n == 1 && p[0].casa == 0);
    red_buscar_cerrar(b);

    /* otra ISO; otras opciones (sin sonido) */
    otra = g_h, otra.iso_hash ^= 1;
    b = red_buscar_abrir(puerto, &otra, 0);
    n = buscar_un_rato(b, p, 8, 2.0, 1);
    MIRA(n == 1 && p[0].casa == RED_CASA_ISO);
    red_buscar_cerrar(b);
    otra = g_h, otra.sonido = 0;
    b = red_buscar_abrir(puerto, &otra, 0);
    n = buscar_un_rato(b, p, 8, 2.0, 1);
    MIRA(n == 1 && p[0].casa == RED_CASA_OPCIONES);

    /* la partida deja de esperar: fuera de la lista */
#ifdef _WIN32
    WaitForSingleObject(hilo, INFINITE);
    CloseHandle(hilo);
#else
    pthread_join(hilo, NULL);
#endif
    MIRA(g_fin);
    n = buscar_un_rato(b, p, 8, 4.0, 0);
    MIRA(n == 0);
    red_buscar_cerrar(b);

    /* la búsqueda primero, en el puerto de la partida; luego se crea en él: SUELTA */
    const uint16_t p2 = (uint16_t)(puerto + 1);
    b = red_buscar_abrir(p2, &g_h, 0);
    MIRA(b && red_buscar_puerto(b) == p2);
    g_fin = 0, g_o.puerto = p2, g_o.espera_s = 3;
#ifdef _WIN32
    hilo = CreateThread(NULL, 0, crea, NULL, 0, NULL);
#else
    MIRA(pthread_create(&hilo, NULL, crea, NULL) == 0);
#endif
    n = buscar_un_rato(b, p, 8, 2.5, 1);
    MIRA(n == 1 && p[0].puerto == p2 && p[0].casa == 0);
    MIRA(red_buscar_puerto(b) != 0 && red_buscar_puerto(b) != p2);
#ifdef _WIN32
    WaitForSingleObject(hilo, INFINITE);
    CloseHandle(hilo);
#else
    pthread_join(hilo, NULL);
#endif
    red_buscar_cerrar(b);

    red_udp_terminar();
    if (fallos) return printf("test_red_buscar: %d fallos\n", fallos), 1;
    printf("test_red_buscar: bien\n");
    return 0;
}
