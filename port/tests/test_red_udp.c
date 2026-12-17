/* RKO (11/12/26 22:46) — T10.7 (F10, red local; ADR 009): la prueba del contrato port/include/red/red_udp.h. La misma en Linux (POSIX) y en
 * Windows (Winsock): dos sockets en 127.0.0.1 que se mandan datagramas, con espera y sin ella, el descarte de los grandes, «nada» cuando no
 * hay nada, la resolución y el texto de las direcciones. Sale 0 si todo va bien. */
#include "red/red_udp.h"

#include <stdio.h>
#include <string.h>

static int fallos;
#define MIRA(c)                                                                                                                       \
    do {                                                                                                                              \
        if (!(c)) printf("FALLA %s:%d: %s (%s)\n", __FILE__, __LINE__, #c, red_udp_error()), fallos++;                                \
    } while (0)

int main(void) {
    MIRA(red_udp_iniciar() == 0);
    RedUdp* a = red_udp_abrir(0);
    RedUdp* b = red_udp_abrir(0);
    MIRA(a && b);
    if (!a || !b) return 1;
    uint16_t pa = red_udp_puerto(a), pb = red_udp_puerto(b);
    MIRA(pa != 0 && pb != 0 && pa != pb);

    RedDir da, db;
    MIRA(red_udp_resolver("127.0.0.1", pa, &da) == 0 && da.ip == 0x7F000001u && da.puerto == pa);
    MIRA(red_udp_resolver("localhost", pb, &db) == 0 && db.ip == 0x7F000001u);
    db.puerto = pb;
    RedDir nada;
    MIRA(red_udp_resolver("no.existe.invalid", 1, &nada) == -1);

    char buf[256], txt[32];
    MIRA(strcmp(red_dir_texto(&da, txt, sizeof txt), "127.0.0.1:") > 0 && strncmp(txt, "127.0.0.1:", 10) == 0);

    /* nada que recibir: sin espera y con espera corta */
    MIRA(red_udp_recibir(b, buf, sizeof buf, 0, NULL) == 0);
    MIRA(red_udp_recibir(b, buf, sizeof buf, 20, NULL) == 0);

    /* a → b, con espera; el remitente es a */
    const char hola[] = "SCON4 hola";
    MIRA(red_udp_enviar(a, &db, hola, sizeof hola) == 0);
    RedDir de = {0, 0};
    int n = red_udp_recibir(b, buf, sizeof buf, 1000, &de);
    MIRA(n == (int)sizeof hola && memcmp(buf, hola, sizeof hola) == 0);
    MIRA(de.ip == 0x7F000001u && de.puerto == pa);

    /* b → a, varios seguidos, en orden (en 127.0.0.1 no se pierden) */
    for (int i = 0; i < 50; i++) {
        unsigned char m[4] = {(unsigned char)i, 1, 2, 3};
        MIRA(red_udp_enviar(b, &da, m, sizeof m) == 0);
    }
    for (int i = 0; i < 50; i++) {
        n = red_udp_recibir(a, buf, sizeof buf, 1000, NULL);
        MIRA(n == 4 && (unsigned char)buf[0] == i);
    }

    /* un datagrama más grande que el búfer se descarta (0) y el siguiente llega bien */
    char grande[600];
    memset(grande, 'x', sizeof grande);
    MIRA(red_udp_enviar(a, &db, grande, sizeof grande) == 0);
    MIRA(red_udp_enviar(a, &db, hola, sizeof hola) == 0);
    int vistos = 0, buenos = 0;
    for (int i = 0; i < 4 && buenos == 0; i++) {
        n = red_udp_recibir(b, buf, sizeof buf, 500, NULL);
        if (n == 0) vistos++;
        if (n == (int)sizeof hola) buenos++;
    }
    MIRA(vistos >= 1 && buenos == 1);

    /* enviar a un puerto cerrado no es un error, y lo que venga después (en Windows, WSAECONNRESET) es «nada» */
    RedUdp* c = red_udp_abrir(0);
    RedDir dc;
    red_udp_resolver("127.0.0.1", red_udp_puerto(c), &dc);
    red_udp_cerrar(c);
    MIRA(red_udp_enviar(a, &dc, hola, sizeof hola) == 0);
    MIRA(red_udp_recibir(a, buf, sizeof buf, 50, NULL) == 0);

    /* RKO (12/12/26 12:40) — T10.10: la IP local (sin red, -1 y se dice; con red, una IPv4 que no es la del bucle).
     * RKO (12/12/26 14:00) — y en Windows (red_udp_win32.c) */
    {
        char ip[64];
        if (red_udp_ip_local(ip, sizeof ip) == 0) {
            unsigned x[4];
            printf("test_red_udp: IP local %s\n", ip);
            MIRA(sscanf(ip, "%u.%u.%u.%u", &x[0], &x[1], &x[2], &x[3]) == 4 && x[0] != 127);
        } else
            printf("test_red_udp: sin red (%s)\n", red_udp_error());
    }

    red_udp_cerrar(a);
    red_udp_cerrar(b);
    red_udp_terminar();
    printf("test_red_udp: %s (%d fallos)\n", fallos ? "FALLA" : "bien", fallos);
    return fallos ? 1 : 0;
}
