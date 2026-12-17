/* RKO (11/12/26 22:42) — T10.7 (F10, red local por retardo; ADR 009): el transporte UDP con Winsock 2 (Windows). Contrato:
 * port/include/red/red_udp.h; en Linux y la Deck lo implementa port/src/red/red_udp_posix.c. Lo que cambia respecto a POSIX:
 * - WSAStartup/WSACleanup en red_udp_iniciar/red_udp_terminar (el único estado global, con el último error);
 * - SIO_UDP_CONNRESET apagado al abrir: si no, un datagrama que llega a un puerto cerrado (el otro PC aún sin escuchar) hace que el
 *   siguiente recvfrom dé WSAECONNRESET (comprobado en T10.7 con Winsock directo). Por si acaso, WSAECONNRESET/WSAENETRESET = «nada»;
 * - un datagrama mayor que cap: Winsock da WSAEMSGSIZE (y lo descarta), que aquí es «nada» (0), como el MSG_TRUNC de POSIX;
 * - los mensajes de error, de FormatMessageW en UTF-8 (el idioma del sistema), sin depender de la página de códigos del proceso;
 * - el socket no se hereda (WSA_FLAG_NO_HANDLE_INHERIT).
 * Abrir en 0.0.0.0 hace que el cortafuegos de Windows pregunte la primera vez por cada .exe (docs/f10/w2-windows.md, «Red local»). */
#include "red/red_udp.h"

#define WIN32_LEAN_AND_MEAN
#include <winsock2.h>
#include <ws2tcpip.h>
#include <mstcpip.h> /* SIO_UDP_CONNRESET */
#include <windows.h>
#include <iphlpapi.h> /* T10.11b: GetAdaptersAddresses (iphlpapi, en port/src/win32/CMakeLists.txt) */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef SIO_UDP_CONNRESET
#define SIO_UDP_CONNRESET _WSAIOW(IOC_VENDOR, 12)
#endif

struct RedUdp {
    SOCKET s;
};

static char g_error[256] = "sin error";

/* el mensaje del sistema para el código e, en UTF-8 y sin el punto ni el salto de línea finales */
static void mensaje_de(int e, char* m, int cap) {
    wchar_t w[160];
    DWORD n = FormatMessageW(FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS, NULL, (DWORD)e, 0, w, 160, NULL);
    while (n > 0 && (w[n - 1] == L'\r' || w[n - 1] == L'\n' || w[n - 1] == L' ' || w[n - 1] == L'.')) w[--n] = 0;
    if (n == 0 || WideCharToMultiByte(CP_UTF8, 0, w, -1, m, cap, NULL, NULL) == 0) snprintf(m, (size_t)cap, "error");
}

/* «donde: <mensaje del sistema> (WSA nnnnn)» en g_error */
static void error_de(const char* donde, int e) {
    char m[160];
    mensaje_de(e, m, sizeof m);
    snprintf(g_error, sizeof g_error, "%s: %s (WSA %d)", donde, m, e);
}

int red_udp_iniciar(void) {
    WSADATA d;
    const int r = WSAStartup(MAKEWORD(2, 2), &d);
    if (r != 0) return error_de("WSAStartup", r), -1;
    return 0;
}

void red_udp_terminar(void) { WSACleanup(); }

RedUdp* red_udp_abrir(uint16_t puerto) {
    SOCKET s = WSASocketW(AF_INET, SOCK_DGRAM, IPPROTO_UDP, NULL, 0, WSA_FLAG_OVERLAPPED | WSA_FLAG_NO_HANDLE_INHERIT);
    if (s == INVALID_SOCKET) return error_de("socket", WSAGetLastError()), NULL;
    u_long nb = 1;
    if (ioctlsocket(s, FIONBIO, &nb) != 0) {
        error_de("ioctlsocket", WSAGetLastError());
        closesocket(s);
        return NULL;
    }
    BOOL no = FALSE;
    DWORD dev = 0;
    WSAIoctl(s, SIO_UDP_CONNRESET, &no, sizeof no, NULL, 0, &dev, NULL, NULL); /* si falla, WSAECONNRESET se filtra al recibir */
    struct sockaddr_in sa;
    memset(&sa, 0, sizeof sa);
    sa.sin_family = AF_INET;
    sa.sin_addr.s_addr = htonl(INADDR_ANY);
    sa.sin_port = htons(puerto);
    if (bind(s, (struct sockaddr*)&sa, sizeof sa) != 0) {
        error_de("bind", WSAGetLastError());
        closesocket(s);
        return NULL;
    }
    RedUdp* u = malloc(sizeof *u);
    if (!u) {
        snprintf(g_error, sizeof g_error, "sin memoria");
        closesocket(s);
        return NULL;
    }
    u->s = s;
    return u;
}

void red_udp_cerrar(RedUdp* u) {
    if (!u) return;
    closesocket(u->s);
    free(u);
}

uint16_t red_udp_puerto(const RedUdp* u) {
    struct sockaddr_in sa;
    int n = sizeof sa;
    if (getsockname(u->s, (struct sockaddr*)&sa, &n) != 0) return 0;
    return ntohs(sa.sin_port);
}

int red_udp_resolver(const char* host, uint16_t puerto, RedDir* dir) {
    struct addrinfo pista, *res = NULL;
    memset(&pista, 0, sizeof pista);
    pista.ai_family = AF_INET;
    pista.ai_socktype = SOCK_DGRAM;
    const int r = getaddrinfo(host, NULL, &pista, &res);
    if (r != 0 || !res) {
        if (r != 0) {
            char m[160];
            mensaje_de(r, m, sizeof m); /* los EAI_* de Winsock son códigos WSA: FormatMessage los conoce */
            snprintf(g_error, sizeof g_error, "no se resuelve «%.60s»: %s (WSA %d)", host, m, r);
        } else {
            snprintf(g_error, sizeof g_error, "no se resuelve «%s»: sin direcciones", host);
        }
        return -1;
    }
    dir->ip = ntohl(((struct sockaddr_in*)res->ai_addr)->sin_addr.s_addr);
    dir->puerto = puerto;
    freeaddrinfo(res);
    return 0;
}

int red_udp_enviar(RedUdp* u, const RedDir* a, const void* datos, size_t n) {
    struct sockaddr_in sa;
    memset(&sa, 0, sizeof sa);
    sa.sin_family = AF_INET;
    sa.sin_addr.s_addr = htonl(a->ip);
    sa.sin_port = htons(a->puerto);
    if (n > 65507) return snprintf(g_error, sizeof g_error, "sendto: datagrama de %zu bytes (máximo 65507)", n), -1;
    if (sendto(u->s, (const char*)datos, (int)n, 0, (struct sockaddr*)&sa, sizeof sa) == SOCKET_ERROR) {
        const int e = WSAGetLastError();
        if (e == WSAEWOULDBLOCK || e == WSAENOBUFS) return 0; /* cola llena: enviado y perdido */
        return error_de("sendto", e), -1;
    }
    return 0;
}

int red_udp_recibir(RedUdp* u, void* datos, size_t cap, int espera_ms, RedDir* de) {
    if (espera_ms > 0) {
        WSAPOLLFD p = {u->s, POLLRDNORM, 0};
        const int r = WSAPoll(&p, 1, espera_ms);
        if (r == SOCKET_ERROR) return error_de("WSAPoll", WSAGetLastError()), -1;
        if (r == 0) return 0;
    }
    struct sockaddr_in sa;
    int n = sizeof sa;
    const int lim = cap > 0x7fffffff ? 0x7fffffff : (int)cap;
    const int r = recvfrom(u->s, (char*)datos, lim, 0, (struct sockaddr*)&sa, &n);
    if (r == SOCKET_ERROR) {
        const int e = WSAGetLastError();
        /* nada que leer; un datagrama mayor que cap (ya descartado); un ICMP de puerto cerrado */
        if (e == WSAEWOULDBLOCK || e == WSAEMSGSIZE || e == WSAECONNRESET || e == WSAENETRESET || e == WSAEINTR) return 0;
        return error_de("recvfrom", e), -1;
    }
    if (de) de->ip = ntohl(sa.sin_addr.s_addr), de->puerto = ntohs(sa.sin_port);
    return r;
}

const char* red_udp_error(void) { return g_error; }

/* RKO (12/12/26 14:00) — T10.10 (red_udp.h): la IP de la ruta por defecto, como en POSIX: connect de UDP (no envía nada) a una dirección de
 * fuera y getsockname. Necesita red_udp_iniciar (Winsock). Sin red, connect da WSAENETUNREACH: -1 y el motivo. */
int red_udp_ip_local(char* ip, int cap) {
    struct sockaddr_in fuera, yo;
    int n = sizeof yo;
    SOCKET s = WSASocketW(AF_INET, SOCK_DGRAM, IPPROTO_UDP, NULL, 0, WSA_FLAG_NO_HANDLE_INHERIT);
    if (s == INVALID_SOCKET) return error_de("socket", WSAGetLastError()), -1;
    memset(&fuera, 0, sizeof fuera);
    fuera.sin_family = AF_INET;
    fuera.sin_port = htons(9);
    fuera.sin_addr.s_addr = htonl(0x08080808u);
    if (connect(s, (struct sockaddr*)&fuera, sizeof fuera) != 0 || getsockname(s, (struct sockaddr*)&yo, &n) != 0) {
        error_de("sin ruta", WSAGetLastError());
        closesocket(s);
        return -1;
    }
    closesocket(s);
    if (yo.sin_addr.s_addr == htonl(INADDR_ANY)) return snprintf(g_error, sizeof g_error, "sin ruta: sin dirección local"), -1;
    if (!inet_ntop(AF_INET, &yo.sin_addr, ip, (size_t)cap)) return error_de("inet_ntop", WSAGetLastError()), -1;
    return 0;
}

/* RKO (12/12/26 18:55) — T10.11b (red_udp.h; buzón 20261212-1828/1854): la difusión a 255.255.255.255 (en Windows sale solo por la interfaz
 * de la mejor ruta) y a la de cada interfaz IPv4 levantada (GetAdaptersAddresses: OperStatus Up, sin loopback; ip | ~máscara de cada
 * dirección unicast, con OnLinkPrefixLength). Una interfaz levantada que solo tenga 169.254/16 (dos PCs con un cable) también vale. */
int red_udp_difusion(RedUdp* u, uint16_t puerto, const void* datos, size_t n) {
    uint32_t dirs[16];
    int nd = 0, enviadas = 0;
    BOOL si = TRUE;
    if (setsockopt(u->s, SOL_SOCKET, SO_BROADCAST, (const char*)&si, sizeof si) != 0)
        return error_de("SO_BROADCAST", WSAGetLastError()), -1;
    dirs[nd++] = 0xFFFFFFFFu;
    ULONG tam = 16 * 1024;
    IP_ADAPTER_ADDRESSES* lista = NULL;
    ULONG r = ERROR_BUFFER_OVERFLOW;
    for (int intento = 0; intento < 3 && r == ERROR_BUFFER_OVERFLOW; intento++) {
        free(lista);
        lista = malloc(tam);
        if (!lista) break;
        r = GetAdaptersAddresses(AF_INET, GAA_FLAG_SKIP_ANYCAST | GAA_FLAG_SKIP_MULTICAST | GAA_FLAG_SKIP_DNS_SERVER, NULL, lista, &tam);
    }
    if (lista && r == NO_ERROR) {
        for (IP_ADAPTER_ADDRESSES* a = lista; a && nd < 16; a = a->Next) {
            if (a->OperStatus != IfOperStatusUp || a->IfType == IF_TYPE_SOFTWARE_LOOPBACK) continue;
            for (IP_ADAPTER_UNICAST_ADDRESS* x = a->FirstUnicastAddress; x && nd < 16; x = x->Next) {
                const struct sockaddr* sa = x->Address.lpSockaddr;
                const unsigned pref = x->OnLinkPrefixLength;
                if (!sa || sa->sa_family != AF_INET || pref == 0 || pref >= 31) continue; /* /31 y /32 no tienen difusión */
                const uint32_t ip = ntohl(((const struct sockaddr_in*)sa)->sin_addr.s_addr);
                if ((ip >> 24) == 127) continue;
                const uint32_t d = ip | (0xFFFFFFFFu >> pref);
                int ya = 0;
                for (int k = 0; k < nd; k++) ya |= dirs[k] == d;
                if (!ya) dirs[nd++] = d;
            }
        }
    }
    free(lista);
    for (int k = 0; k < nd; k++) {
        RedDir a = {dirs[k], puerto};
        if (red_udp_enviar(u, &a, datos, n) == 0) enviadas++;
    }
    return enviadas ? enviadas : -1; /* g_error, el del último envío fallido */
}

/* RKO (12/12/26 18:55) — T10.11b: el nombre DNS del PC (GetComputerNameExW, sin Winsock) en UTF-8, sin partir un carácter al cortar */
int red_udp_nombre(char* buf, int cap) {
    wchar_t w[256];
    char t[1024];
    DWORD nw = 256;
    if (cap <= 0) return -1;
    buf[0] = 0;
    if (!GetComputerNameExW(ComputerNameDnsHostname, w, &nw) || nw == 0) {
        nw = 256;
        if (!GetComputerNameW(w, &nw) || nw == 0) {
            snprintf(g_error, sizeof g_error, "el PC no tiene nombre (%lu)", (unsigned long)GetLastError());
            return -1;
        }
    }
    const int nt = WideCharToMultiByte(CP_UTF8, 0, w, (int)nw, t, (int)sizeof t - 1, NULL, NULL);
    if (nt <= 0) return snprintf(g_error, sizeof g_error, "el nombre del PC no pasa a UTF-8"), -1;
    t[nt] = 0;
    size_t n = (size_t)nt;
    if (n >= (size_t)cap) {
        n = (size_t)cap - 1;
        while (n > 0 && ((unsigned char)t[n] & 0xC0) == 0x80) n--; /* sin partir un carácter UTF-8 */
    }
    memcpy(buf, t, n), buf[n] = 0;
    return n ? 0 : -1;
}

char* red_dir_texto(const RedDir* a, char* buf, size_t cap) {
    snprintf(buf, cap, "%u.%u.%u.%u:%u", (unsigned)(a->ip >> 24), (unsigned)(a->ip >> 16 & 255), (unsigned)(a->ip >> 8 & 255),
             (unsigned)(a->ip & 255), (unsigned)a->puerto);
    return buf;
}
