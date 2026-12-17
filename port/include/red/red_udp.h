/* RKO (11/12/26 22:39) — T10.7 (F10, red local por retardo; ADR 009): el transporte UDP, lo único de la red que depende del sistema.
 * El protocolo, el retardo y el enganche en PADRead son código común (port/src/red/, Linux). Este contrato lo implementan:
 *   - port/src/red/red_udp_posix.c   (Linux y la Deck; sockets POSIX)   — sesión de Linux
 *   - port/src/win32/red_udp_win32.c (Windows; Winsock 2)                — sesión de Windows
 * Reglas: solo IPv4 (LAN), sockets NO bloqueantes, sin hilos, sin estado global salvo el arranque de Winsock. Nada de esto toca la RAM de
 * consola: lo recibido lo valida y lo aplica el código común. */
#ifndef SCON4_RED_UDP_H
#define SCON4_RED_UDP_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct RedUdp RedUdp;

/* Dirección IPv4 + puerto, en orden del host (127.0.0.1 = 0x7F000001). */
typedef struct RedDir {
    uint32_t ip;
    uint16_t puerto;
} RedDir;

/* Una vez por proceso, antes de nada (WSAStartup en Windows; en POSIX no hace nada). 0 = bien, -1 = error (red_udp_error). */
int red_udp_iniciar(void);
void red_udp_terminar(void);

/* Abre un socket UDP en 0.0.0.0:puerto (0 = el que dé el sistema), no bloqueante. NULL = error (red_udp_error). */
RedUdp* red_udp_abrir(uint16_t puerto);
void red_udp_cerrar(RedUdp* u);

/* El puerto local de verdad (útil con puerto 0). */
uint16_t red_udp_puerto(const RedUdp* u);

/* «192.0.2.11» o un nombre (getaddrinfo, solo AF_INET) → dir. 0 = bien, -1 = no se resuelve. Puede bloquear: solo al conectar. */
int red_udp_resolver(const char* host, uint16_t puerto, RedDir* dir);

/* Envía un datagrama entero. 0 = enviado; -1 = error (red_udp_error). Un «cola llena» (EWOULDBLOCK/WSAEWOULDBLOCK) cuenta como enviado
 * y perdido: UDP no garantiza nada y el protocolo reenvía. */
int red_udp_enviar(RedUdp* u, const RedDir* a, const void* datos, size_t n);

/* Recibe un datagrama. espera_ms: 0 = mirar y volver; >0 = esperar como mucho eso (select/poll); nunca bloquea para siempre.
 * Devuelve los bytes (>0), 0 si no había nada, -1 si error. Un datagrama más grande que cap se descarta y devuelve 0.
 * En Windows, WSAECONNRESET (el otro cerró su puerto: ICMP) se trata como «nada» (0), no como error. de puede ser NULL. */
int red_udp_recibir(RedUdp* u, void* datos, size_t cap, int espera_ms, RedDir* de);

/* El último error, en texto (strerror / FormatMessage), para los mensajes. Nunca NULL. */
const char* red_udp_error(void);

/* RKO (12/12/26 12:40) — T10.10: la IP de este PC en la LAN, para que el que crea se la diga al otro: la de la ruta por defecto, con un
 * socket UDP «conectado» a una dirección de fuera (connect no envía nada) y getsockname. En ip (cap ≥ 16) «192.0.2.11». 0 = bien;
 * -1 = sin ruta (red_udp_error; la pantalla dice «sin red»). No necesita red_udp_iniciar en POSIX; en Windows, sí (Winsock). */
int red_udp_ip_local(char* ip, int cap);

/* RKO (12/12/26 18:17) — T10.11b: buscar partidas en la LAN (buzón 20261212-1814). Difusión: activa SO_BROADCAST en u y manda el datagrama a
 * 255.255.255.255:puerto y a la difusión de cada interfaz IPv4 levantada que la tenga (su máscara de verdad; sin la de loopback ni
 * repetidas). Devuelve a cuántas direcciones se ha mandado (≥ 1), o -1 si a ninguna (red_udp_error). Un «cola llena» cuenta como enviado. */
int red_udp_difusion(RedUdp* u, uint16_t puerto, const void* datos, size_t n);

/* RKO (12/12/26 18:17) — T10.11b: el nombre de este PC en UTF-8 («EtrOS», «steamdeck»…; gethostname / GetComputerNameExW), cortado a cap-1
 * bytes sin partir un carácter. 0 = bien; -1 = sin nombre (buf queda «»). */
int red_udp_nombre(char* buf, int cap);

/* Para mensajes: «192.0.2.11:7654» en buf (cap ≥ 22). Devuelve buf. */
char* red_dir_texto(const RedDir* a, char* buf, size_t cap);

#ifdef __cplusplus
}
#endif
#endif
