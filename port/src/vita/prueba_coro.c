/* RKO (07/11/26 12:44) — T7.12b (C): autoprueba del cambio de contexto (coro.c + coro_<arquitectura>.S) en el propio aparato. En la Vita no se
 * puede pasar test_coro (es de Linux y en parte de x86): el banco llama a coro_autotest() al arrancar cada pase, antes del juego, y la
 * escribe en pantalla y en el registro. Usa una pila del HOST (coro_create_host): no deja nada en la RAM de consola ni en las pilas
 * de los hilos del juego, así que la simulación que viene después es la misma con prueba o sin ella. Comprueba:
 *   1. ida y vuelta: 1000 cambios con un contador;
 *   2. registros que el AAPCS (y el System V) mandan conservar: cada lado carga 12 doubles y 10 enteros que siguen vivos a través
 *      de coro_switch_to (el compilador los pone en d8-d15 / r4-r11, o en rbx, r12-r15… en x86) mientras el otro lado carga los
 *      suyos en los mismos registros;
 *   3. entorno de coma flotante: la corrutina nueva hereda el FZ (modo NI) de quien la crea, y cada lado conserva el suyo;
 *   4. alineación de la pila en la corrutina (8 bytes en ARM, 16 en x86-64) y que el final de la función vuelva a on_finish;
 *   5. (T7.12b) llamadas al sistema desde la corrutina: en la Vita pasan por el trampolín de trampolin.S. */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include <sys/stat.h>

#include "coro.h"
#include "plataforma.h"

int coro_autotest(char* msg, size_t len);

static Coro t_host, t_c;
static volatile int t_paso;
static volatile double t_vd[2][12];
static volatile int t_vi[2][10];
static int t_ok1, t_fz_heredado, t_fz_propio, t_alin, t_sis;

/* carga el juego de valores SET en variables que siguen vivas a través del cambio de corrutina y, al volver, las compara con la
 * fuente (volatile: el compilador no puede rehacerlas tras la llamada, tiene que conservarlas en registros o en la pila) */
__attribute__((noinline)) static int t_regs(Coro* yo, Coro* otro, int set) {
    double a0 = t_vd[set][0], a1 = t_vd[set][1], a2 = t_vd[set][2], a3 = t_vd[set][3], a4 = t_vd[set][4], a5 = t_vd[set][5];
    double a6 = t_vd[set][6], a7 = t_vd[set][7], a8 = t_vd[set][8], a9 = t_vd[set][9], a10 = t_vd[set][10], a11 = t_vd[set][11];
    int b0 = t_vi[set][0], b1 = t_vi[set][1], b2 = t_vi[set][2], b3 = t_vi[set][3], b4 = t_vi[set][4];
    int b5 = t_vi[set][5], b6 = t_vi[set][6], b7 = t_vi[set][7], b8 = t_vi[set][8], b9 = t_vi[set][9];

    coro_switch_to(yo, otro);
    return a0 == t_vd[set][0] && a1 == t_vd[set][1] && a2 == t_vd[set][2] && a3 == t_vd[set][3] && a4 == t_vd[set][4] &&
           a5 == t_vd[set][5] && a6 == t_vd[set][6] && a7 == t_vd[set][7] && a8 == t_vd[set][8] && a9 == t_vd[set][9] &&
           a10 == t_vd[set][10] && a11 == t_vd[set][11] && b0 == t_vi[set][0] && b1 == t_vi[set][1] && b2 == t_vi[set][2] &&
           b3 == t_vi[set][3] && b4 == t_vi[set][4] && b5 == t_vi[set][5] && b6 == t_vi[set][6] && b7 == t_vi[set][7] &&
           b8 == t_vi[set][8] && b9 == t_vi[set][9];
}

static void t_fn(void* arg) {
    (void)arg;
    for (int i = 0; i < 1000; i++) {
        t_paso++;
        coro_switch_to(&t_c, &t_host);
    }
    t_ok1 = t_regs(&t_c, &t_host, 1); /* vuelve aquí cuando el anfitrión, con los suyos cargados, cambia otra vez */
    t_fz_heredado = coro_ftz(0);      /* el FZ que traía (heredado al crearla: 1) y lo pone a 0 en esta corrutina */
    coro_switch_to(&t_c, &t_host);
    t_fz_propio = coro_ftz(1); /* tiene que seguir a 0: el anfitrión lo tiene a 1 y el cambio guarda cada uno el suyo */
    {
        _Alignas(8) volatile unsigned char b[8];
        b[0] = 1;
        t_alin = ((uintptr_t)b & 7) == 0;
    }
    {
        /* RKO (07/11/26 16:11) — T7.12b (C): llamadas al sistema DE VERDAD desde la pila de la corrutina (el reloj, sceIoGetstat y un sceIoWrite
         * al registro): en la Vita real, sin el trampolín (trampolin.S) el kernel mataría aquí la aplicación (C2-12828-1), en la
         * autoprueba y no en el pase. Vita3K no hace esa comprobación: allí pasa con trampolín o sin él. */
        struct stat st;
        uint64_t t0 = plat_us();
        t_sis = stat(plat_dir(), &st) == 0;
        t_sis &= plat_us() >= t0;
        fprintf(stderr, "scon4-banco: coro: escritura en el registro desde una corrutina\n");
        t_sis &= fflush(stderr) == 0;
    }
    /* al volver, coro_finished cede a on_finish (t_host) */
}

int coro_autotest(char* msg, size_t len) {
    int fz0, malos = 0, vueltas = 0, ok0, fz_main;

    for (int s = 0; s < 2; s++) {
        for (int k = 0; k < 12; k++) t_vd[s][k] = (s + 1) * 1000.25 + k * 3.0625 - (k & 1 ? 0.5 : 0);
        for (int k = 0; k < 10; k++) t_vi[s][k] = (s + 1) * 0x01010101 + k * 77;
    }
    t_paso = 0, t_ok1 = 0, t_fz_heredado = -1, t_fz_propio = -1, t_alin = 0;
    coro_init_host(&t_host);
    fz0 = coro_ftz(1); /* el FZ de quien crea la corrutina: lo tiene que heredar */
    if (coro_create_host(&t_c, t_fn, NULL, &t_host, 64 * 1024) != 0) {
        coro_ftz(fz0);
        snprintf(msg, len, "coro: coro_create_host falló");
        return 1;
    }
    for (int i = 0; i < 1000; i++) {
        coro_switch_to(&t_host, &t_c);
        vueltas += t_paso == i + 1;
    }
    coro_switch_to(&t_host, &t_c);   /* la corrutina carga su juego 1 y vuelve */
    ok0 = t_regs(&t_host, &t_c, 0); /* el anfitrión carga el juego 0 y cambia: la corrutina comprueba el 1, pone su FZ a 0 y vuelve */
    fz_main = coro_ftz(1);          /* el del anfitrión: 1 */
    coro_switch_to(&t_host, &t_c);  /* la corrutina comprueba su FZ, la alineación y termina */
    malos = (vueltas != 1000) + !ok0 + !t_ok1 + (t_fz_heredado != 1) + (fz_main != 1) + (t_fz_propio != 0) + !t_alin + !t_c.finished + !t_sis;
    coro_destroy(&t_c);
    coro_ftz(fz0);
    snprintf(msg, len, "coro: vueltas %d/1000, registros anfitrión %s corrutina %s, FZ heredado %d propio %d anfitrión %d, pila %s, fin %s, "
             "llamadas al sistema desde la corrutina %s (%u cambiadas de pila)",
             vueltas, ok0 ? "OK" : "MAL", t_ok1 ? "OK" : "MAL", t_fz_heredado, t_fz_propio, fz_main, t_alin ? "OK" : "MAL",
             t_c.finished ? "OK" : "MAL", t_sis ? "OK" : "MAL", plat_pila_hilo_cambios());
    return malos != 0;
}
