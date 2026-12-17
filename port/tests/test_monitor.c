/* RKO (11/11/26 14:20) — T7.20 (B): prueba del modo del monitor (port/src/gfx/monitor.c) con el hyprctl FALSO (port/tests/hyprctl_falso.py,
 * que lee y escribe solo en la carpeta de cada caso: nunca toca Hyprland) y del núcleo del ritmo con vsync (vblank.c, vb_decidir).
 *
 * Cada caso lanza un hijo «port» (fork) que llama a mon_activar(59.94) con SCON4_HYPRCTL=falso y luego sale por un camino: exit 0,
 * exit 3, SIGINT, SIGTERM, SIGKILL, abort, kill -9 del guardián y exit, kill -9 de los dos, SIGTERM al guardián… Este proceso es
 * subreaper (PR_SET_CHILD_SUBREAPER): los guardianes huérfanos le quedan como hijos y se esperan por pid. Al final se mira el
 * registro del falso (las órdenes `keyword monitor` y su orden) y el monitors.json que deja (el refresco final).
 * Uso: test_monitor CARPETA FALSO   (CARPETA se crea; un subdirectorio por caso, que se reescribe en cada pasada) */
#define _GNU_SOURCE
#include "monitor.h"
#include "vblank.h"

#include <errno.h>
#include <fcntl.h>
#include <math.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/prctl.h>
#include <sys/resource.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

static const char* g_falso;
static char g_raiz[1024], g_firma[64];
static int fallos, casos;

#define COMPRUEBA(c, ...)                                                                                                            \
    do {                                                                                                                             \
        if (!(c)) {                                                                                                                  \
            fallos++;                                                                                                                \
            fprintf(stderr, "  FALLO (línea %d): ", __LINE__);                                                                     \
            fprintf(stderr, __VA_ARGS__);                                                                                            \
            fputc('\n', stderr);                                                                                                     \
        }                                                                                                                            \
    } while (0)

/* ------------------------------------------------------------------ datos ---- */
/* el de `hyprctl monitors -j` del equipo del usuario (11/11/26, DP-3 a 99,65 Hz), recortado a lo que se lee */
#define MODOS_DP3                                                                                                                    \
    "[\"1920x1080@60.00Hz\",\"1920x1080@99.65Hz\",\"1920x1080@84.91Hz\",\"1920x1080@60.00Hz\",\"1920x1080@59.94Hz\","            \
    "\"1920x1080@50.00Hz\",\"1680x1050@59.95Hz\",\"1280x720@59.94Hz\",\"640x480@59.94Hz\"]"
#define MON_DP3(hz, foco, extra)                                                                                                     \
    "{\"id\": 1, \"name\": \"DP-3\", \"description\": \"Microstep MSI MP271A\", \"width\": 1920, \"height\": 1080, "               \
    "\"refreshRate\": " hz ", \"x\": 0, \"y\": 0, \"activeWorkspace\": {\"id\": 4, \"name\": \"4\"}, \"reserved\": [0, 26, 0, 0], " \
    "\"scale\": 1, \"transform\": 0, \"focused\": " foco ", \"dpmsStatus\": true, \"vrr\": false, \"disabled\": false, "         \
    "\"currentFormat\": \"XRGB8888\", \"mirrorOf\": \"none\", \"availableModes\": " MODOS_DP3 ", "                                \
    "\"colorManagementPreset\": \"srgb\", \"sdrBrightness\": 1, \"sdrSaturation\": 1" extra "}"
static const char* const J_USUARIO = "[" MON_DP3("99.65000", "true", "") "]";
static const char* const J_YA = "[" MON_DP3("59.94020", "true", "") "]";
static const char* const J_SIN_MODO =
    "[{\"id\": 1, \"name\": \"DP-3\", \"width\": 1920, \"height\": 1080, \"refreshRate\": 99.65, \"x\": 0, \"y\": 0, \"scale\": 1, "
    "\"transform\": 0, \"focused\": true, \"disabled\": false, \"mirrorOf\": \"none\", \"currentFormat\": \"XRGB8888\", "
    "\"availableModes\": [\"1920x1080@60.00Hz\",\"1920x1080@99.65Hz\",\"1280x720@59.94Hz\"]}]";
#define MON_HDMI(foco)                                                                                                               \
    "{\"id\": 2, \"name\": \"HDMI-A-1\", \"width\": 2560, \"height\": 1440, \"refreshRate\": 143.99, \"x\": 1920, \"y\": 0, "      \
    "\"scale\": 1.25, \"transform\": 0, \"focused\": " foco ", \"disabled\": false, \"mirrorOf\": \"none\", "                    \
    "\"currentFormat\": \"XRGB8888\", \"availableModes\": [\"2560x1440@143.99Hz\",\"2560x1440@60.00Hz\"]}"
static const char* const J_DOS = "[" MON_DP3("99.65000", "false", "") ", " MON_HDMI("true") "]";
/* raro: transformación, escala, 10 bits, HDR, posición */
static const char* const J_RARO =
    "[{\"id\": 1, \"name\": \"DP-3\", \"width\": 1920, \"height\": 1080, \"refreshRate\": 99.65, \"x\": 1920, \"y\": 0, "
    "\"scale\": 1.50, \"transform\": 1, \"focused\": true, \"disabled\": false, \"mirrorOf\": \"none\", "
    "\"currentFormat\": \"XRGB2101010\", \"colorManagementPreset\": \"hdr\", \"sdrBrightness\": 1.2, \"sdrSaturation\": 1, "
    "\"availableModes\": " MODOS_DP3 "}]";
static const char* const J_ESPEJO =
    "[{\"id\": 1, \"name\": \"DP-3\", \"width\": 1920, \"height\": 1080, \"refreshRate\": 99.65, \"x\": 0, \"y\": 0, \"scale\": 1, "
    "\"transform\": 0, \"focused\": true, \"disabled\": false, \"mirrorOf\": \"HDMI-A-1\", \"availableModes\": " MODOS_DP3 "}]";
static const char* const R_NUEVA = "DP-3,1920x1080@59.94,0x0,1";
static const char* const R_ANTES = "DP-3,1920x1080@99.65,0x0,1";

/* ------------------------------------------------------------------ utilidades ---- */
static void escribir(const char* dir, const char* nom, const char* txt) {
    char r[1200];
    FILE* f;
    snprintf(r, sizeof r, "%s/%s", dir, nom);
    if (!(f = fopen(r, "w"))) {
        perror(r);
        exit(2);
    }
    fputs(txt ? txt : "", f);
    fclose(f);
}

static void dormir_ms(int ms) {
    struct timespec t = {ms / 1000, (long)(ms % 1000) * 1000000L};
    while (nanosleep(&t, &t) == -1 && errno == EINTR) {}
}

/* espera (y recoge) un pid: hijo directo o guardián huérfano (somos subreaper); 0 si ha terminado en ms */
static int esperar_pid(pid_t p, int ms) {
    for (int i = 0; i < ms / 5 + 1; i++) {
        int st;
        const pid_t r = waitpid(p, &st, WNOHANG);
        if (r == p || (r < 0 && errno == ECHILD && kill(p, 0) != 0)) return 0;
        dormir_ms(5);
    }
    return -1;
}

/* las reglas de las `keyword monitor` del registro, en orden */
static int keywords(const char* dir, char reglas[][256], int max) {
    char r[1200], l[1024];
    int n = 0;
    FILE* f;
    snprintf(r, sizeof r, "%s/ordenes.log", dir);
    if (!(f = fopen(r, "r"))) return 0;
    while (fgets(l, sizeof l, f))
        if (strncmp(l, "keyword\tmonitor\t", 16) == 0 && n < max) {
            l[strcspn(l, "\n")] = 0;
            snprintf(reglas[n++], 256, "%.255s", l + 16);
        }
    fclose(f);
    return n;
}

/* el refresco de un monitor en el monitors.json que deja el falso */
static double refresco_final(const char* dir, const char* nombre) {
    char r[1200], buf[65536], clave[96], *p;
    size_t n;
    FILE* f;
    snprintf(r, sizeof r, "%s/monitors.json", dir);
    if (!(f = fopen(r, "r"))) return -1;
    n = fread(buf, 1, sizeof buf - 1, f);
    fclose(f);
    buf[n] = 0;
    snprintf(clave, sizeof clave, "\"name\": \"%s\"", nombre);
    if (!(p = strstr(buf, clave)) || !(p = strstr(p, "\"refreshRate\":"))) return -1;
    return strtod(p + 14, NULL);
}

/* ------------------------------------------------------------------ casos ---- */
enum Salida { S_EXIT0, S_EXIT3, S_SIGINT, S_SIGTERM, S_SIGKILL, S_ABORT, S_MATA_GUARDIAN, S_MATA_LOS_DOS, S_TERM_GUARDIAN, S_DUERME };

typedef struct Resultado {
    int r, guardian, sesion_propia;
    char reglas[8][256];
    int n;
    double hz_final;
} Resultado;

/* El hijo «port»: mon_activar y salir por el camino pedido. Escribe en w: resultado, pid del guardián y si va en su sesión. */
static void hijo(int w, enum Salida s, int espera_ms) {
    MonInfo mi;
    int v[3];
    struct rlimit sin_core = {0, 0};
    setrlimit(RLIMIT_CORE, &sin_core); /* abort sin volcado */
    if (espera_ms) dormir_ms(espera_ms);
    v[0] = (int)mon_activar(59.94, &mi);
    if (v[0] == MON_CAMBIADO) atexit(mon_restaurar);
    v[1] = mon_guardian();
    v[2] = v[1] > 0 && getsid(v[1]) == v[1];
    if (write(w, v, sizeof v) != (ssize_t)sizeof v) _exit(9);
    close(w);
    switch (s) {
    case S_EXIT0: exit(0);
    case S_EXIT3: exit(3);
    case S_SIGINT: raise(SIGINT); break;
    case S_SIGTERM: raise(SIGTERM); break;
    case S_SIGKILL: raise(SIGKILL); break;
    case S_ABORT: abort();
    case S_MATA_GUARDIAN:
        if (v[1] > 0) kill(v[1], SIGKILL), waitpid(v[1], NULL, 0);
        exit(0);
    case S_MATA_LOS_DOS:
        if (v[1] > 0) kill(v[1], SIGKILL), waitpid(v[1], NULL, 0);
        raise(SIGKILL);
        break;
    case S_TERM_GUARDIAN: /* el guardián restaura y sale; el padre sigue y al salir lo vuelve a hacer él */
        if (v[1] > 0) kill(v[1], SIGTERM), waitpid(v[1], NULL, 0);
        exit(0);
    case S_DUERME: dormir_ms(1500); exit(0);
    }
    _exit(8);
}

/* Prepara la carpeta del caso y lanza un hijo (sin esperarlo). */
static pid_t lanzar(const char* dir, int con_hyprland, enum Salida s, int espera_ms, int* rd) {
    int pp[2];
    pid_t p;
    if (pipe(pp) != 0) exit(2);
    fflush(NULL);
    if ((p = fork()) == 0) {
        close(pp[0]);
        setenv("SCON4_HYPRCTL", g_falso, 1);
        setenv("SCON4_HYPRCTL_FALSO_DIR", dir, 1);
        if (con_hyprland) setenv("HYPRLAND_INSTANCE_SIGNATURE", g_firma, 1);
        else unsetenv("HYPRLAND_INSTANCE_SIGNATURE");
        hijo(pp[1], s, espera_ms);
    }
    close(pp[1]);
    *rd = pp[0];
    return p;
}

static void recoger(pid_t p, int rd, const char* dir, Resultado* res) {
    int v[3] = {-1, 0, 0};
    const ssize_t n = read(rd, v, sizeof v);
    close(rd);
    res->r = n == (ssize_t)sizeof v ? v[0] : -1;
    res->guardian = v[1], res->sesion_propia = v[2];
    esperar_pid(p, 20000);
    if (res->guardian > 0 && esperar_pid(res->guardian, 10000) != 0) {
        COMPRUEBA(0, "el guardián %d no termina: lo mato", res->guardian);
        kill(res->guardian, SIGKILL);
        esperar_pid(res->guardian, 2000);
    }
    res->n = keywords(dir, res->reglas, 8);
    res->hz_final = refresco_final(dir, "DP-3");
}

/* Un caso de un solo hijo. conf: el falso.conf. */
static void caso(const char* nombre, const char* monitors, const char* clients, const char* conf, int con_hyprland, enum Salida s,
                 Resultado* res) {
    char dir[1100];
    int rd;
    pid_t p;
    snprintf(dir, sizeof dir, "%s/%s", g_raiz, nombre);
    mkdir(dir, 0755);
    escribir(dir, "monitors.json", monitors);
    escribir(dir, "clients.json", clients ? clients : "[]");
    escribir(dir, "falso.conf", conf ? conf : "");
    escribir(dir, "ordenes.log", "");
    casos++;
    fprintf(stderr, "caso %s\n", nombre);
    memset(res, 0, sizeof *res);
    p = lanzar(dir, con_hyprland, s, 0, &rd);
    recoger(p, rd, dir, res);
}

/* restaurado como debe: el cambio y luego la vuelta, y el monitor de nuevo a 99,65 */
static void comprueba_ida_vuelta(const char* nombre, const Resultado* r) {
    COMPRUEBA(r->r == MON_CAMBIADO, "%s: mon_activar = %d (se esperaba MON_CAMBIADO)", nombre, r->r);
    COMPRUEBA(r->guardian > 0 && r->sesion_propia, "%s: guardián %d en su propia sesión: %d", nombre, r->guardian, r->sesion_propia);
    COMPRUEBA(r->n == 2, "%s: %d órdenes keyword (se esperaban 2)", nombre, r->n);
    if (r->n >= 1) COMPRUEBA(strcmp(r->reglas[0], R_NUEVA) == 0, "%s: regla del cambio «%s»", nombre, r->reglas[0]);
    if (r->n >= 2) COMPRUEBA(strcmp(r->reglas[1], R_ANTES) == 0, "%s: regla de la vuelta «%s»", nombre, r->reglas[1]);
    COMPRUEBA(fabs(r->hz_final - 99.65) < 1e-6, "%s: el monitor acaba a %.3f Hz", nombre, r->hz_final);
}

static void pruebas_monitor(void) {
    Resultado r;
    char clientes[256];

    caso("sin_hyprland", J_USUARIO, NULL, NULL, 0, S_EXIT0, &r);
    COMPRUEBA(r.r == MON_NADA && r.n == 0 && r.guardian == 0, "sin Hyprland: r=%d, %d keyword, guardián %d", r.r, r.n, r.guardian);

    caso("sin_modo", J_SIN_MODO, NULL, NULL, 1, S_EXIT0, &r);
    COMPRUEBA(r.r == MON_NADA && r.n == 0 && r.guardian == 0, "sin el modo: r=%d, %d keyword", r.r, r.n);

    caso("ya_a_5994", J_YA, NULL, NULL, 1, S_EXIT0, &r);
    COMPRUEBA(r.r == MON_YA && r.n == 0 && r.guardian == 0, "ya a 59,94: r=%d, %d keyword, guardián %d", r.r, r.n, r.guardian);

    caso("espejo", J_ESPEJO, NULL, NULL, 1, S_EXIT0, &r);
    COMPRUEBA(r.r == MON_NADA && r.n == 0, "duplicado: r=%d, %d keyword", r.r, r.n);

    caso("exit0", J_USUARIO, NULL, NULL, 1, S_EXIT0, &r);
    comprueba_ida_vuelta("exit0", &r);
    caso("exit3", J_USUARIO, NULL, NULL, 1, S_EXIT3, &r);
    comprueba_ida_vuelta("exit3", &r);
    caso("sigint", J_USUARIO, NULL, NULL, 1, S_SIGINT, &r);
    comprueba_ida_vuelta("sigint", &r);
    caso("sigterm", J_USUARIO, NULL, NULL, 1, S_SIGTERM, &r);
    comprueba_ida_vuelta("sigterm", &r);
    caso("sigkill", J_USUARIO, NULL, NULL, 1, S_SIGKILL, &r);
    comprueba_ida_vuelta("sigkill", &r);
    caso("abort", J_USUARIO, NULL, NULL, 1, S_ABORT, &r);
    comprueba_ida_vuelta("abort", &r);
    caso("kill9_guardian", J_USUARIO, NULL, NULL, 1, S_MATA_GUARDIAN, &r);
    comprueba_ida_vuelta("kill9_guardian", &r);

    caso("term_guardian", J_USUARIO, NULL, NULL, 1, S_TERM_GUARDIAN, &r);
    COMPRUEBA(r.r == MON_CAMBIADO && r.n == 3 && fabs(r.hz_final - 99.65) < 1e-6,
              "SIGTERM al guardián: r=%d, %d keyword (cambio, guardián, padre), acaba a %.3f", r.r, r.n, r.hz_final);
    if (r.n == 3) COMPRUEBA(!strcmp(r.reglas[1], R_ANTES) && !strcmp(r.reglas[2], R_ANTES), "SIGTERM al guardián: reglas");

    /* el único caso sin cubrir (monitor.h): los dos con SIGKILL. Se queda a 59,94 y sin ninguna vuelta */
    caso("kill9_los_dos", J_USUARIO, NULL, NULL, 1, S_MATA_LOS_DOS, &r);
    COMPRUEBA(r.r == MON_CAMBIADO && r.n == 1 && fabs(r.hz_final - 59.94) < 1e-6, "kill -9 de los dos: r=%d, %d keyword, %.3f Hz",
              r.r, r.n, r.hz_final);

    caso("keyword_falla", J_USUARIO, NULL, "falla_keyword\n", 1, S_EXIT0, &r);
    COMPRUEBA(r.r == MON_NADA && r.n == 1 && fabs(r.hz_final - 99.65) < 1e-6,
              "keyword que falla: r=%d, %d keyword (solo el intento), %.3f Hz", r.r, r.n, r.hz_final);

    caso("keyword_ignorada", J_USUARIO, NULL, "ignora_keyword\n", 1, S_EXIT0, &r);
    COMPRUEBA(r.r == MON_NADA && r.n == 2 && fabs(r.hz_final - 99.65) < 1e-6,
              "keyword sin efecto: r=%d, %d keyword (intento y vuelta), %.3f Hz", r.r, r.n, r.hz_final);

    caso("lento", J_USUARIO, NULL, "lento_ms=4500\n", 1, S_EXIT0, &r);
    COMPRUEBA(r.r == MON_NADA && r.n == 0, "hyprctl que no contesta: r=%d, %d keyword", r.r, r.n);

    /* dos monitores, el enfocado (HDMI) sin 59,94: sin la ventana listada, nada; con la ventana del pid en DP-3, DP-3 */
    caso("dos_enfocado", J_DOS, NULL, NULL, 1, S_EXIT0, &r);
    COMPRUEBA(r.r == MON_NADA && r.n == 0, "dos monitores, el enfocado sin el modo: r=%d, %d keyword", r.r, r.n);
    /* con la ventana del port (el falso pone su pid en «__PID_PADRE__») en DP-3 (id 1), aunque el enfocado sea HDMI-A-1: DP-3 */
    snprintf(clientes, sizeof clientes, "[{\"pid\": 1, \"monitor\": 2, \"title\": \"otra\", \"mapped\": true}, "
                                        "{\"pid\": __PID_PADRE__, \"monitor\": 1, \"title\": \"SCON4\", \"mapped\": true}]");
    caso("dos_por_ventana", J_DOS, clientes, NULL, 1, S_EXIT0, &r);
    comprueba_ida_vuelta("dos_por_ventana", &r);

    caso("regla_rara", J_RARO, NULL, NULL, 1, S_EXIT0, &r);
    COMPRUEBA(r.r == MON_CAMBIADO && r.n == 2, "regla rara: r=%d, %d keyword", r.r, r.n);
    if (r.n == 2) {
        COMPRUEBA(!strcmp(r.reglas[0], "DP-3,1920x1080@59.94,1920x0,1.50,transform,1,bitdepth,10,cm,hdr,sdrbrightness,1.2"),
                  "regla rara del cambio «%s»", r.reglas[0]);
        COMPRUEBA(!strcmp(r.reglas[1], "DP-3,1920x1080@99.65,1920x0,1.50,transform,1,bitdepth,10,cm,hdr,sdrbrightness,1.2"),
                  "regla rara de la vuelta «%s»", r.reglas[1]);
    }

    /* el cerrojo: A cambia y tarda 1,5 s en salir; B empieza 0,3 s después y tiene que esperar a que A devuelva el monitor (si no,
     * tomaría 59,94 por «lo de antes» y lo dejaría así) */
    {
        char dir[1100];
        int ra, rb;
        pid_t a, b;
        Resultado x, y;
        snprintf(dir, sizeof dir, "%s/cerrojo", g_raiz);
        mkdir(dir, 0755);
        escribir(dir, "monitors.json", J_USUARIO);
        escribir(dir, "clients.json", "[]");
        escribir(dir, "falso.conf", "");
        escribir(dir, "ordenes.log", "");
        casos++;
        fprintf(stderr, "caso cerrojo\n");
        memset(&x, 0, sizeof x), memset(&y, 0, sizeof y);
        a = lanzar(dir, 1, S_DUERME, 0, &ra);
        b = lanzar(dir, 1, S_EXIT0, 300, &rb);
        recoger(a, ra, dir, &x);
        recoger(b, rb, dir, &y);
        y.n = keywords(dir, y.reglas, 8);
        COMPRUEBA(x.r == MON_CAMBIADO && y.r == MON_CAMBIADO, "cerrojo: A=%d B=%d", x.r, y.r);
        COMPRUEBA(y.n == 4, "cerrojo: %d keyword (se esperaban 4: A ida, A vuelta, B ida, B vuelta)", y.n);
        if (y.n == 4)
            COMPRUEBA(!strcmp(y.reglas[0], R_NUEVA) && !strcmp(y.reglas[1], R_ANTES) && !strcmp(y.reglas[2], R_NUEVA) &&
                          !strcmp(y.reglas[3], R_ANTES),
                      "cerrojo: orden «%s» «%s» «%s» «%s»", y.reglas[0], y.reglas[1], y.reglas[2], y.reglas[3]);
        COMPRUEBA(fabs(refresco_final(dir, "DP-3") - 99.65) < 1e-6, "cerrojo: acaba a %.3f", refresco_final(dir, "DP-3"));
    }
}

/* ------------------------------------------------------------------ vblank.c ---- */
#define P_MON 16683333.0
#define T0 1000000000LL
/* vb_decidir con el último vblank antes de ahora, con vblanks en T0 + k·P_MON */
static void decide(VbEstado* e, uint32_t r, int64_t ahora, VbDecision* d) {
    const int64_t seq = (int64_t)floor((double)(ahora - T0) / P_MON);
    vb_decidir(e, r, ahora, seq, T0 + (int64_t)llround((double)seq * P_MON), P_MON, d);
}
static void pruebas_vblank(void) {
    VbEstado e;
    VbDecision d;
    const int64_t M = 5000000;
    int64_t ahora;
    uint32_t r = 500;
    memset(&e, 0, sizeof e);
    e.margen = M, e.tol = M / 4;
    casos++;
    fprintf(stderr, "caso vblank\n");
    /* ancla: a mitad de un periodo, la primera ranura cuyo instante no ha pasado */
    ahora = T0 + 3 * (int64_t)P_MON + 4000000;
    decide(&e, r, ahora, &d);
    COMPRUEBA(d.reancla == 1 && d.ranura == 0 && d.objetivo >= ahora - M / 4 && d.objetivo - ahora < (int64_t)P_MON,
              "ancla: reancla %d ranura %lld objetivo − ahora %lld", d.reancla, (long long)d.ranura, (long long)(d.objetivo - ahora));
    /* régimen: una copia por retrace, llega 3 ms después de presentar la anterior → ranuras seguidas, en su sitio exacto */
    for (int i = 1; i <= 100; i++) {
        const int64_t prev = d.objetivo;
        ahora = prev + 3000000;
        decide(&e, ++r, ahora, &d);
        COMPRUEBA(d.ranura == i && d.salto == 0 && !d.reancla && llabs(d.objetivo - prev - (int64_t)P_MON) <= 1,
                  "régimen %d: ranura %lld salto %d paso %lld", i, (long long)d.ranura, d.salto, (long long)(d.objetivo - prev));
    }
    /* un retrace sin copia (carga): se salta una ranura */
    ahora = d.objetivo + 3000000;
    r += 2;
    decide(&e, r, ahora, &d);
    COMPRUEBA(d.ranura == 102 && d.salto == 0 && e.huecos == 1, "carga: ranura %lld salto %d huecos %llu", (long long)d.ranura, d.salto,
              (unsigned long long)e.huecos);
    /* otra copia en el mismo retrace: la ranura siguiente y el reloj se corre 1 */
    ahora = d.objetivo + 1000000;
    decide(&e, r, ahora, &d);
    COMPRUEBA(d.ranura == 103 && d.salto == 1 && e.mismo == 1, "mismo retrace: ranura %lld salto %d", (long long)d.ranura, d.salto);
    ahora = d.objetivo + 3000000;
    decide(&e, ++r, ahora, &d);
    COMPRUEBA(d.ranura == 104 && d.salto == 0, "tras el mismo retrace: ranura %lld salto %d", (long long)d.ranura, d.salto);
    /* tarde dentro de la tolerancia (1 ms pasado el instante): misma ranura, presentar ya */
    ahora = d.objetivo + (int64_t)P_MON + 1000000;
    decide(&e, ++r, ahora, &d);
    COMPRUEBA(d.ranura == 105 && d.salto == 0 && d.objetivo < ahora, "tarde 1 ms: ranura %lld salto %d", (long long)d.ranura, d.salto);
    /* tarde fuera de la tolerancia (4 ms): la ranura siguiente */
    ahora = d.objetivo + (int64_t)P_MON + 4000000;
    decide(&e, ++r, ahora, &d);
    COMPRUEBA(d.ranura == 107 && d.salto == 1 && e.tarde == 1 && d.objetivo > ahora, "tarde 4 ms: ranura %lld salto %d objetivo − ahora %lld",
              (long long)d.ranura, d.salto, (long long)(d.objetivo - ahora));
    /* 40 ms tarde (un periodo de juego + 23 ms): 2 ranuras corridas, aún sin reanclar */
    ahora = d.objetivo + 40000000;
    decide(&e, ++r, ahora, &d);
    COMPRUEBA(d.reancla == 0 && d.salto == 2 && d.objetivo > ahora, "40 ms tarde: reancla %d salto %d", d.reancla, d.salto);
    /* muy tarde (60 ms: más de 2 ranuras): reanclar */
    ahora = d.objetivo + 60000000;
    decide(&e, ++r, ahora, &d);
    COMPRUEBA(d.reancla == 1 && e.reanclas == 1, "60 ms tarde: reancla %d", d.reancla);
    /* retrace hacia atrás (reinicio del juego): reanclar */
    ahora = d.objetivo + 3000000;
    decide(&e, r - 50, ahora, &d);
    COMPRUEBA(d.reancla == 1 && e.reanclas == 2, "retrace hacia atrás: reancla %d", d.reancla);
    /* el monitor real va a −6,7 ppm del reloj virtual (el DP-3 a 59,94 previsto, vblank.c): 200 000 frames (55 min) con el juego
     * llegando 3 ms después de cada presentación → ni un salto: el reloj sigue al monitor */
    {
        const double pm = 1001e9 / 60000 * (1 + 6.7e-6);
        int saltos = 0, malos = 0;
        memset(&e, 0, sizeof e);
        e.margen = M, e.tol = M / 4;
        r = 0;
        ahora = T0 + 5000000;
        for (int i = 0; i < 200000; i++) {
            const int64_t s = (int64_t)floor((double)(ahora - T0) / pm);
            vb_decidir(&e, r++, ahora, s, T0 + (int64_t)llround((double)s * pm), pm, &d);
            saltos += d.salto != 0 || (i && d.reancla);
            malos += i && (d.objetivo <= ahora || d.objetivo - ahora > (int64_t)pm);
            ahora = d.objetivo + 3000000;
        }
        COMPRUEBA(saltos == 0 && malos == 0 && d.ranura == 199999, "deriva −6,7 ppm: %d saltos, %d esperas fuera de (0, P), ranura %lld",
                  saltos, malos, (long long)d.ranura);
    }
}

int main(int argc, char** argv) {
    if (argc != 3) {
        fprintf(stderr, "uso: test_monitor CARPETA FALSO\n");
        return 2;
    }
    snprintf(g_raiz, sizeof g_raiz, "%s", argv[1]);
    g_falso = argv[2];
    snprintf(g_firma, sizeof g_firma, "scon4-prueba-%d", (int)getpid()); /* el cerrojo de las pruebas: nunca el de la sesión real */
    if (mkdir(g_raiz, 0755) != 0 && errno != EEXIST) {
        perror(g_raiz);
        return 2;
    }
    if (access(g_falso, X_OK) != 0) {
        fprintf(stderr, "test_monitor: %s no es ejecutable\n", g_falso);
        return 2;
    }
    prctl(PR_SET_CHILD_SUBREAPER, 1); /* los guardianes huérfanos, nuestros: se esperan por pid */
    signal(SIGPIPE, SIG_IGN);
    pruebas_vblank();
    pruebas_monitor();
    while (waitpid(-1, NULL, WNOHANG) > 0) {}
    if (fallos) {
        fprintf(stderr, "test_monitor: %d FALLOS en %d casos\n", fallos, casos);
        return 1;
    }
    printf("test_monitor: OK (%d casos)\n", casos);
    return 0;
}
