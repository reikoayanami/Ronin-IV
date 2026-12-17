/* RKO (11/12/26 22:46) — T10.7 (F10, red local por retardo; ADR 009): el transporte UDP con sockets POSIX (Linux y la Deck). Contrato:
 * port/include/red/red_udp.h; en Windows lo implementa port/src/win32/red_udp_win32.c (Winsock 2). */
#include "red/red_udp.h"

#include <arpa/inet.h>
#include <errno.h>
#include <fcntl.h>
#include <ifaddrs.h> /* T10.11b: la difusión de cada interfaz */
#include <net/if.h>
#include <netdb.h>
#include <netinet/in.h>
#include <poll.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

struct RedUdp {
    int fd;
};

static char g_error[160] = "sin error";

static void error_de(const char* donde, int e) { snprintf(g_error, sizeof g_error, "%s: %s", donde, strerror(e)); }

int red_udp_iniciar(void) { return 0; }
void red_udp_terminar(void) {}

RedUdp* red_udp_abrir(uint16_t puerto) {
    int fd = socket(AF_INET, SOCK_DGRAM, 0);
    if (fd < 0) return error_de("socket", errno), NULL;
    struct sockaddr_in sa;
    memset(&sa, 0, sizeof sa);
    sa.sin_family = AF_INET;
    sa.sin_addr.s_addr = htonl(INADDR_ANY);
    sa.sin_port = htons(puerto);
    int fl = fcntl(fd, F_GETFL, 0);
    if (fl < 0 || fcntl(fd, F_SETFL, fl | O_NONBLOCK) < 0) return error_de("fcntl", errno), close(fd), NULL;
    if (bind(fd, (struct sockaddr*)&sa, sizeof sa) < 0) return error_de("bind", errno), close(fd), NULL;
    RedUdp* u = malloc(sizeof *u);
    if (!u) return snprintf(g_error, sizeof g_error, "sin memoria"), close(fd), NULL;
    u->fd = fd;
    return u;
}

void red_udp_cerrar(RedUdp* u) {
    if (!u) return;
    close(u->fd);
    free(u);
}

uint16_t red_udp_puerto(const RedUdp* u) {
    struct sockaddr_in sa;
    socklen_t n = sizeof sa;
    if (getsockname(u->fd, (struct sockaddr*)&sa, &n) < 0) return 0;
    return ntohs(sa.sin_port);
}

int red_udp_resolver(const char* host, uint16_t puerto, RedDir* dir) {
    struct addrinfo pista, *res = NULL;
    memset(&pista, 0, sizeof pista);
    pista.ai_family = AF_INET;
    pista.ai_socktype = SOCK_DGRAM;
    int r = getaddrinfo(host, NULL, &pista, &res);
    if (r != 0 || !res) {
        snprintf(g_error, sizeof g_error, "no se resuelve «%s»: %s", host, r ? gai_strerror(r) : "sin direcciones");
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
    ssize_t r = sendto(u->fd, datos, n, 0, (struct sockaddr*)&sa, sizeof sa);
    if (r < 0) {
        if (errno == EAGAIN || errno == EWOULDBLOCK || errno == ENOBUFS) return 0; /* cola llena: enviado y perdido */
        return error_de("sendto", errno), -1;
    }
    return 0;
}

int red_udp_recibir(RedUdp* u, void* datos, size_t cap, int espera_ms, RedDir* de) {
    if (espera_ms > 0) {
        struct pollfd p = {u->fd, POLLIN, 0};
        int r = poll(&p, 1, espera_ms);
        if (r < 0) return errno == EINTR ? 0 : (error_de("poll", errno), -1);
        if (r == 0) return 0;
    }
    struct sockaddr_in sa;
    socklen_t n = sizeof sa;
    /* MSG_TRUNC: devuelve el tamaño real aunque no quepa, para descartar los datagramas grandes */
    ssize_t r = recvfrom(u->fd, datos, cap, MSG_TRUNC, (struct sockaddr*)&sa, &n);
    if (r < 0) {
        if (errno == EAGAIN || errno == EWOULDBLOCK || errno == EINTR || errno == ECONNREFUSED) return 0;
        return error_de("recvfrom", errno), -1;
    }
    if ((size_t)r > cap) return 0;
    if (de) de->ip = ntohl(sa.sin_addr.s_addr), de->puerto = ntohs(sa.sin_port);
    return (int)r;
}

const char* red_udp_error(void) { return g_error; }

/* RKO (12/12/26 12:40) — T10.10 (red_udp.h) */
int red_udp_ip_local(char* ip, int cap) {
    struct sockaddr_in fuera, yo;
    socklen_t n = sizeof yo;
    int fd = socket(AF_INET, SOCK_DGRAM, 0);
    if (fd < 0) return error_de("socket", errno), -1;
    memset(&fuera, 0, sizeof fuera);
    fuera.sin_family = AF_INET;
    fuera.sin_port = htons(9);                     /* cualquiera: connect de UDP no envía nada */
    fuera.sin_addr.s_addr = htonl(0x08080808u);    /* una dirección de fuera de la LAN: así sale la de la ruta por defecto */
    if (connect(fd, (struct sockaddr*)&fuera, sizeof fuera) != 0 || getsockname(fd, (struct sockaddr*)&yo, &n) != 0) {
        error_de("sin ruta", errno);
        close(fd);
        return -1;
    }
    close(fd);
    if (!inet_ntop(AF_INET, &yo.sin_addr, ip, (socklen_t)cap)) return error_de("inet_ntop", errno), -1;
    return 0;
}

/* RKO (12/12/26 18:17) — T10.11b (red_udp.h) */
int red_udp_difusion(RedUdp* u, uint16_t puerto, const void* datos, size_t n) {
    uint32_t dirs[16];
    int nd = 0, enviadas = 0, si = 1;
    if (setsockopt(u->fd, SOL_SOCKET, SO_BROADCAST, &si, sizeof si) < 0) return error_de("SO_BROADCAST", errno), -1;
    dirs[nd++] = 0xFFFFFFFFu;
    struct ifaddrs *lista = NULL, *i;
    if (getifaddrs(&lista) == 0) {
        for (i = lista; i && nd < 16; i = i->ifa_next) {
            if (!i->ifa_addr || i->ifa_addr->sa_family != AF_INET || !i->ifa_broadaddr) continue;
            if (!(i->ifa_flags & IFF_UP) || !(i->ifa_flags & IFF_BROADCAST) || (i->ifa_flags & IFF_LOOPBACK)) continue;
            const uint32_t d = ntohl(((struct sockaddr_in*)i->ifa_broadaddr)->sin_addr.s_addr);
            int ya = 0;
            for (int k = 0; k < nd; k++) ya |= dirs[k] == d;
            if (!ya && d) dirs[nd++] = d;
        }
        freeifaddrs(lista);
    }
    for (int k = 0; k < nd; k++) {
        RedDir a = {dirs[k], puerto};
        if (red_udp_enviar(u, &a, datos, n) == 0) enviadas++;
    }
    return enviadas ? enviadas : -1;
}

int red_udp_nombre(char* buf, int cap) {
    char t[256];
    if (cap <= 0) return -1;
    buf[0] = 0;
    if (gethostname(t, sizeof t) != 0) return error_de("gethostname", errno), -1;
    t[sizeof t - 1] = 0;
    size_t n = strlen(t);
    if (n >= (size_t)cap) {
        n = (size_t)cap - 1;
        while (n > 0 && ((unsigned char)t[n] & 0xC0) == 0x80) n--; /* sin partir un carácter UTF-8 */
    }
    memcpy(buf, t, n), buf[n] = 0;
    if (!n) return snprintf(g_error, sizeof g_error, "el PC no tiene nombre"), -1;
    return 0;
}

char* red_dir_texto(const RedDir* a, char* buf, size_t cap) {
    snprintf(buf, cap, "%u.%u.%u.%u:%u", (unsigned)(a->ip >> 24), (unsigned)(a->ip >> 16 & 255), (unsigned)(a->ip >> 8 & 255),
             (unsigned)(a->ip & 255), (unsigned)a->puerto);
    return buf;
}
