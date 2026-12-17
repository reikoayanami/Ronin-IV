/* RKO (11/11/26 14:09) — T7.20 (B): el modo del monitor en caliente con Hyprland y su restauración garantizada (monitor.h: qué
 * hace, el guardián, el cerrojo y los casos). Lado del host, POSIX/Linux; no lo ve el juego (ADR 005).
 *
 * Orden de mon_activar: hyprctl (SCON4_HYPRCTL o el del PATH) → cerrojo del monitor → clients -j y monitors -j → elegir monitor y
 * modo → reglas → guardián (fork) → keyword → comprobar con monitors -j (si no cambió: restaurar ya y MON_NADA). hyprctl se lanza
 * con posix_spawn (vale con hilos) y un tope de 3 s; su salida se lee de una tubería. Los JSON de hyprctl se leen con un analizador
 * mínimo de aquí (árbol en un arena, cadenas sin copiar). */
#define _GNU_SOURCE
#include "monitor.h"

#include <ctype.h>
#include <errno.h>
#include <fcntl.h>
#include <math.h>
#include <poll.h>
#include <signal.h>
#include <spawn.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/syscall.h>
#include <sys/un.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

extern char** environ;

#define PRE "scon4: monitor: "
#define TOPE_HYPRCTL_MS 3000
#define TOPE_RESTAURAR_MS 5000
#define TOL_HZ 0.015

/* ------------------------------------------------------------------ estado ---- */
static char g_hyprctl[1024];      /* ruta de hyprctl (o del falso) */
static char g_regla_antes[256];   /* la restauración */
static char* g_argv_rest[5];      /* hyprctl keyword monitor <regla_antes>: preparado para el guardián */
static char g_msg_muerto[512], g_msg_fallo[512]; /* mensajes del guardián, ya escritos */
static size_t g_msg_muerto_n, g_msg_fallo_n;
static int g_cambiado;            /* hay algo que restaurar */
static int g_activado;            /* mon_activar ya llamada */
static int g_canal = -1;          /* socket con el guardián */
static int g_cerrojo = -1;        /* socket abstracto: el cerrojo del monitor */
static pid_t g_guardian;
static MonInfo g_info;
static volatile sig_atomic_t g_term; /* SIGTERM en el guardián */

static int64_t ahora_ms(void) {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return (int64_t)t.tv_sec * 1000 + t.tv_nsec / 1000000;
}

static void dormir_ms(int ms) {
    struct timespec t = {ms / 1000, (long)(ms % 1000) * 1000000L};
    while (nanosleep(&t, &t) == -1 && errno == EINTR) {}
}

double mon_leer_hz(const char* s) {
    char b[32], *fin;
    double hz;
    size_t i;
    if (!s || !*s || strlen(s) >= sizeof b) return 0;
    for (i = 0; s[i]; i++) b[i] = s[i] == ',' ? '.' : s[i]; /* «59,94» */
    b[i] = 0;
    hz = strtod(b, &fin);
    if (*fin != 0 || !(hz > 0) || hz > 1000) return 0;
    return hz == 1 ? 60000.0 / 1001.0 : hz; /* «1» = el de la consola */
}

/* ------------------------------------------------------------------ hyprctl ---- */
/* SCON4_HYPRCTL (ruta, o nombre que se busca en el PATH) o «hyprctl» en el PATH → g_hyprctl. 0 = bien. */
static int resolver_hyprctl(void) {
    const char* e = getenv("SCON4_HYPRCTL");
    const char* nom = e && *e ? e : "hyprctl";
    const char* path;
    if (strchr(nom, '/')) {
        if (strlen(nom) >= sizeof g_hyprctl || access(nom, X_OK) != 0) return -1;
        strcpy(g_hyprctl, nom);
        return 0;
    }
    path = getenv("PATH");
    if (!path) path = "/usr/local/bin:/usr/bin:/bin";
    while (*path) {
        const char* f = strchr(path, ':');
        size_t n = f ? (size_t)(f - path) : strlen(path);
        if (n && n + 1 + strlen(nom) < sizeof g_hyprctl) {
            memcpy(g_hyprctl, path, n);
            g_hyprctl[n] = '/';
            strcpy(g_hyprctl + n + 1, nom);
            if (access(g_hyprctl, X_OK) == 0) return 0;
        }
        path += n + (f ? 1 : 0);
    }
    g_hyprctl[0] = 0;
    return -1;
}

/* hyprctl a1 a2 [a3] → su salida (malloc, terminada en 0) en *out. Devuelve el código de salida (0 bien), -1 si no se pudo
 * lanzar o pasó el tope (se mata). */
static int hyprctl(const char* a1, const char* a2, const char* a3, char** out) {
    char* argv[5] = {(char*)"hyprctl", (char*)a1, (char*)a2, (char*)a3, NULL};
    posix_spawn_file_actions_t fa;
    int pp[2], st = 0, rc;
    pid_t pid;
    char* buf = NULL;
    size_t n = 0, cap = 0;
    int64_t tope = ahora_ms() + TOPE_HYPRCTL_MS;
    int vencido = 0;

    *out = NULL;
    if (pipe2(pp, O_CLOEXEC) != 0) return -1;
    posix_spawn_file_actions_init(&fa);
    posix_spawn_file_actions_addopen(&fa, 0, "/dev/null", O_RDONLY, 0);
    posix_spawn_file_actions_adddup2(&fa, pp[1], 1);
    rc = posix_spawn(&pid, g_hyprctl, &fa, NULL, argv, environ);
    posix_spawn_file_actions_destroy(&fa);
    close(pp[1]);
    if (rc != 0) {
        close(pp[0]);
        fprintf(stderr, PRE "no puedo lanzar %s: %s\n", g_hyprctl, strerror(rc));
        return -1;
    }
    for (;;) {
        struct pollfd p = {pp[0], POLLIN, 0};
        int64_t queda = tope - ahora_ms();
        ssize_t r;
        if (queda <= 0) {
            vencido = 1;
            break;
        }
        const int pr = poll(&p, 1, (int)queda);
        if (pr < 0 && errno == EINTR) continue;
        if (pr <= 0) {
            vencido = 1;
            break;
        }
        if (n + 4096 + 1 > cap) {
            char* nb = realloc(buf, cap = cap ? cap * 2 : 16384);
            if (!nb) break;
            buf = nb;
        }
        r = read(pp[0], buf + n, cap - n - 1);
        if (r < 0 && errno == EINTR) continue;
        if (r <= 0) break;
        n += (size_t)r;
        if (n > (8u << 20)) break; /* 8 MiB: algo va mal */
    }
    close(pp[0]);
    if (vencido) {
        kill(pid, SIGKILL);
        fprintf(stderr, PRE "`hyprctl %s %s` no contesta en %d s\n", a1, a2 ? a2 : "", TOPE_HYPRCTL_MS / 1000);
    }
    while (waitpid(pid, &st, 0) < 0 && errno == EINTR) {}
    if (!buf) buf = malloc(1);
    if (buf) {
        while (n && (buf[n - 1] == '\n' || buf[n - 1] == ' ')) n--; /* el salto de línea final, fuera de los mensajes */
        buf[n] = 0;
    }
    *out = buf;
    if (vencido) return -1;
    return WIFEXITED(st) ? WEXITSTATUS(st) : -1;
}

/* ------------------------------------------------------------------ JSON mínimo ---- */
/* Árbol en un arena de nodos (índices, no punteros: el arena crece). Cadenas y números se quedan en el texto (k/s + longitud). */
typedef struct Jv {
    char t;             /* 'o' objeto, 'a' array, 's' cadena, 'n' número, 'b' booleano, 'z' null */
    const char* k;      /* clave (dentro de un objeto) */
    int kl;
    const char* s;      /* texto de la cadena (sin comillas, escapes tal cual), del número o del booleano */
    int sl;
    int hijo, sig;      /* primer hijo y hermano siguiente: índices o -1 */
} Jv;
typedef struct Json {
    Jv* v;
    int n, cap;
    const char *p, *fin;
    int err;
} Json;

static int jv_nuevo(Json* j) {
    if (j->n == j->cap) {
        Jv* nv = realloc(j->v, (size_t)(j->cap = j->cap ? j->cap * 2 : 256) * sizeof *nv);
        if (!nv) {
            j->err = 1;
            return -1;
        }
        j->v = nv;
    }
    memset(&j->v[j->n], 0, sizeof *j->v);
    j->v[j->n].hijo = j->v[j->n].sig = -1;
    return j->n++;
}
static void jv_ws(Json* j) {
    while (j->p < j->fin && isspace((unsigned char)*j->p)) j->p++;
}
static int jv_cadena(Json* j, const char** s, int* sl) {
    const char* a;
    if (j->p >= j->fin || *j->p != '"') return j->err = 1, -1;
    a = ++j->p;
    while (j->p < j->fin && *j->p != '"') j->p += *j->p == '\\' ? 2 : 1;
    if (j->p >= j->fin) return j->err = 1, -1;
    *s = a, *sl = (int)(j->p - a);
    j->p++;
    return 0;
}
static int jv_valor(Json* j, int prof) {
    int i, ult = -1;
    jv_ws(j);
    if (prof > 32 || j->p >= j->fin || (i = jv_nuevo(j)) < 0) return j->err = 1, -1;
    if (*j->p == '{' || *j->p == '[') {
        const char cierre = *j->p == '{' ? '}' : ']';
        j->v[i].t = *j->p == '{' ? 'o' : 'a';
        j->p++;
        jv_ws(j);
        if (j->p < j->fin && *j->p == cierre) return j->p++, i;
        for (;;) {
            const char* k = NULL;
            int kl = 0, h;
            jv_ws(j);
            if (cierre == '}') {
                if (jv_cadena(j, &k, &kl) < 0) return -1;
                jv_ws(j);
                if (j->p >= j->fin || *j->p != ':') return j->err = 1, -1;
                j->p++;
            }
            if ((h = jv_valor(j, prof + 1)) < 0) return -1;
            j->v[h].k = k, j->v[h].kl = kl;
            if (ult < 0) j->v[i].hijo = h;
            else j->v[ult].sig = h;
            ult = h;
            jv_ws(j);
            if (j->p < j->fin && *j->p == ',') {
                j->p++;
                continue;
            }
            if (j->p < j->fin && *j->p == cierre) return j->p++, i;
            return j->err = 1, -1;
        }
    }
    if (*j->p == '"') {
        j->v[i].t = 's';
        return jv_cadena(j, &j->v[i].s, &j->v[i].sl) < 0 ? -1 : i;
    }
    j->v[i].s = j->p;
    if (*j->p == 't' || *j->p == 'f' || *j->p == 'n') {
        const char* lit = *j->p == 't' ? "true" : *j->p == 'f' ? "false" : "null";
        const size_t l = strlen(lit);
        if ((size_t)(j->fin - j->p) < l || strncmp(j->p, lit, l) != 0) return j->err = 1, -1;
        j->v[i].t = *j->p == 'n' ? 'z' : 'b', j->v[i].sl = (int)l, j->p += l;
        return i;
    }
    while (j->p < j->fin && (isdigit((unsigned char)*j->p) || strchr("+-.eE", *j->p))) j->p++;
    if (j->p == j->v[i].s) return j->err = 1, -1;
    j->v[i].t = 'n', j->v[i].sl = (int)(j->p - j->v[i].s);
    return i;
}
/* 0 = la raíz (índice 0); -1 si no es JSON */
static int jv_leer(Json* j, const char* txt) {
    memset(j, 0, sizeof *j);
    j->p = txt, j->fin = txt + strlen(txt);
    if (jv_valor(j, 0) != 0 || j->err) return -1;
    return 0;
}
static void jv_soltar(Json* j) {
    free(j->v);
    j->v = NULL;
}
static int jv_campo(const Json* j, int obj, const char* clave) {
    const size_t l = strlen(clave);
    if (obj < 0 || j->v[obj].t != 'o') return -1;
    for (int h = j->v[obj].hijo; h >= 0; h = j->v[h].sig)
        if ((size_t)j->v[h].kl == l && strncmp(j->v[h].k, clave, l) == 0) return h;
    return -1;
}
static double jv_num(const Json* j, int i, double def) {
    char b[64];
    if (i < 0 || j->v[i].t != 'n' || j->v[i].sl >= (int)sizeof b) return def;
    memcpy(b, j->v[i].s, (size_t)j->v[i].sl);
    b[j->v[i].sl] = 0;
    return strtod(b, NULL);
}
static int jv_bool(const Json* j, int i, int def) {
    if (i < 0 || j->v[i].t != 'b') return def;
    return j->v[i].s[0] == 't';
}
/* el texto (cadena con los escapes simples deshechos; número o booleano tal cual) */
static void jv_txt(const Json* j, int i, char* out, size_t cap) {
    size_t o = 0;
    if (!cap) return;
    if (i >= 0 && j->v[i].t != 'o' && j->v[i].t != 'a')
        for (int k = 0; k < j->v[i].sl && o + 1 < cap; k++) {
            char c = j->v[i].s[k];
            if (c == '\\' && j->v[i].t == 's' && k + 1 < j->v[i].sl) c = j->v[i].s[++k] == 'n' ? '\n' : j->v[i].s[k];
            out[o++] = c;
        }
    out[o] = 0;
}

/* ------------------------------------------------------------------ monitores ---- */
#define MON_MAX 16
typedef struct Mon {
    int id;
    char nombre[64];
    int ancho, alto, x, y, transform;
    double hz, sdrb, sdrs;
    char escala[32], espejo[64], formato[32], cm[32];
    int enfocado, apagado;
    int nodo, modos; /* índices en el JSON */
} Mon;

static int leer_monitores(const Json* j, Mon* m) {
    int n = 0;
    if (j->v[0].t != 'a') return -1;
    for (int o = j->v[0].hijo; o >= 0 && n < MON_MAX; o = j->v[o].sig) {
        Mon* x = &m[n];
        if (j->v[o].t != 'o') continue;
        memset(x, 0, sizeof *x);
        x->nodo = o;
        x->id = (int)jv_num(j, jv_campo(j, o, "id"), -1);
        jv_txt(j, jv_campo(j, o, "name"), x->nombre, sizeof x->nombre);
        x->ancho = (int)jv_num(j, jv_campo(j, o, "width"), 0);
        x->alto = (int)jv_num(j, jv_campo(j, o, "height"), 0);
        x->hz = jv_num(j, jv_campo(j, o, "refreshRate"), 0);
        x->x = (int)jv_num(j, jv_campo(j, o, "x"), 0);
        x->y = (int)jv_num(j, jv_campo(j, o, "y"), 0);
        jv_txt(j, jv_campo(j, o, "scale"), x->escala, sizeof x->escala);
        if (!x->escala[0]) strcpy(x->escala, "1");
        x->transform = (int)jv_num(j, jv_campo(j, o, "transform"), 0);
        x->enfocado = jv_bool(j, jv_campo(j, o, "focused"), 0);
        x->apagado = jv_bool(j, jv_campo(j, o, "disabled"), 0);
        jv_txt(j, jv_campo(j, o, "mirrorOf"), x->espejo, sizeof x->espejo);
        jv_txt(j, jv_campo(j, o, "currentFormat"), x->formato, sizeof x->formato);
        jv_txt(j, jv_campo(j, o, "colorManagementPreset"), x->cm, sizeof x->cm);
        x->sdrb = jv_num(j, jv_campo(j, o, "sdrBrightness"), 1);
        x->sdrs = jv_num(j, jv_campo(j, o, "sdrSaturation"), 1);
        x->modos = jv_campo(j, o, "availableModes");
        if (x->nombre[0] && x->ancho > 0 && x->alto > 0) n++;
    }
    return n;
}

/* El modo de availableModes («1920x1080@59.94Hz») a la resolución del monitor más cercano a hz (si |Δ| ≤ tol): su refresco
 * (double y el texto tal cual, «59.94»). -1 si no hay. */
static int buscar_modo(const Json* j, const Mon* m, double hz, double tol, double* hz_modo, char* txt, size_t cap) {
    double mejor = 1e9;
    if (m->modos < 0 || j->v[m->modos].t != 'a') return -1;
    for (int h = j->v[m->modos].hijo; h >= 0; h = j->v[h].sig) {
        char s[64], *arr, *fin;
        int w = 0, a = 0;
        double r;
        jv_txt(j, h, s, sizeof s);
        if (sscanf(s, "%dx%d", &w, &a) != 2 || w != m->ancho || a != m->alto || !(arr = strchr(s, '@'))) continue;
        r = strtod(arr + 1, &fin);
        if (fabs(r - hz) > tol || fabs(r - hz) >= mejor) continue;
        mejor = fabs(r - hz);
        *hz_modo = r;
        snprintf(txt, cap, "%.*s", (int)(fin - arr - 1), arr + 1);
    }
    return mejor < 1e9 ? 0 : -1;
}

/* La regla de `hyprctl keyword monitor` que deja el monitor como está salvo el refresco: nombre, WxH@hz, posición, escala y, solo
 * si no son los valores por defecto, transformación, 10 bits, gestión de color y brillo/saturación SDR. El VRR no va: así se queda
 * el que diga la configuración general (misc:vrr), como estaba. */
static void hacer_regla(char* out, size_t cap, const Mon* m, const char* hz_txt) {
    int n = snprintf(out, cap, "%s,%dx%d@%s,%dx%d,%s", m->nombre, m->ancho, m->alto, hz_txt, m->x, m->y, m->escala);
    if (m->transform && n > 0 && (size_t)n < cap) n += snprintf(out + n, cap - (size_t)n, ",transform,%d", m->transform);
    if (strstr(m->formato, "2101010") && n > 0 && (size_t)n < cap) n += snprintf(out + n, cap - (size_t)n, ",bitdepth,10");
    if (m->cm[0] && strcmp(m->cm, "srgb") != 0 && n > 0 && (size_t)n < cap) n += snprintf(out + n, cap - (size_t)n, ",cm,%s", m->cm);
    if (fabs(m->sdrb - 1) > 1e-6 && n > 0 && (size_t)n < cap) n += snprintf(out + n, cap - (size_t)n, ",sdrbrightness,%g", m->sdrb);
    if (fabs(m->sdrs - 1) > 1e-6 && n > 0 && (size_t)n < cap) snprintf(out + n, cap - (size_t)n, ",sdrsaturation,%g", m->sdrs);
}

/* `hyprctl clients -j`: el id del monitor de la ventana de este proceso (título «SCON4» si hay varias, p. ej. con el visor), -1 si
 * no la lista. *mapeada = 1 si está en pantalla. */
static int monitor_de_ventana(void) {
    char* txt = NULL;
    Json j;
    int id = -1;
    if (hyprctl("clients", "-j", NULL, &txt) != 0 || !txt || jv_leer(&j, txt) != 0) {
        free(txt);
        return -1;
    }
    if (j.v[0].t == 'a')
        for (int o = j.v[0].hijo; o >= 0; o = j.v[o].sig) {
            char t[64];
            if ((pid_t)jv_num(&j, jv_campo(&j, o, "pid"), -1) != getpid()) continue;
            if (!jv_bool(&j, jv_campo(&j, o, "mapped"), 1)) continue;
            jv_txt(&j, jv_campo(&j, o, "title"), t, sizeof t);
            if (id < 0 || strcmp(t, "Rōnin IV") == 0 /* RKO (17/12/26 18:49) — el título de ventana_aurora.cpp */) id = (int)jv_num(&j, jv_campo(&j, o, "monitor"), -1);
        }
    jv_soltar(&j);
    free(txt);
    return id;
}

/* ------------------------------------------------------------------ cerrojo ---- */
/* El socket abstracto «scon4-monitor:<firma de Hyprland>» (uno por sesión de Hyprland: dos scon4-core a la vez, aunque sean en
 * monitores distintos, van de uno en uno). Espera hasta 5 s a que lo suelte otro (su guardián restaurando). */
static int tomar_cerrojo(const char* firma) {
    struct sockaddr_un a;
    socklen_t l;
    int fd = socket(AF_UNIX, SOCK_STREAM | SOCK_CLOEXEC, 0);
    if (fd < 0) return -1;
    memset(&a, 0, sizeof a);
    a.sun_family = AF_UNIX;
    snprintf(a.sun_path + 1, sizeof a.sun_path - 1, "scon4-monitor:%s", firma);
    l = (socklen_t)(offsetof(struct sockaddr_un, sun_path) + 1 + strlen(a.sun_path + 1));
    for (int i = 0; i < 100; i++) {
        if (bind(fd, (struct sockaddr*)&a, l) == 0) return fd;
        if (errno != EADDRINUSE) break;
        if (i == 0) fprintf(stderr, PRE "otro scon4-core tiene un monitor cambiado: espero a que lo devuelva…\n");
        dormir_ms(50);
    }
    close(fd);
    return -1;
}

/* ------------------------------------------------------------------ guardián ---- */
/* Todo lo que sigue al fork, en el hijo: solo llamadas seguras en señales sobre lo ya preparado (g_hyprctl, g_argv_rest, los
 * mensajes). Devuelve 1 si hyprctl contestó «ok». */
static int restaurar_seguro(void) {
    int pp[2], st = 0;
    char b[64];
    size_t n = 0;
    pid_t h;
    struct timespec t0, t;
    if (pipe2(pp, O_CLOEXEC) != 0) return 0;
    h = fork();
    if (h < 0) return close(pp[0]), close(pp[1]), 0;
    if (h == 0) {
        dup2(pp[1], 1);
        execve(g_hyprctl, g_argv_rest, environ);
        _exit(127);
    }
    close(pp[1]);
    clock_gettime(CLOCK_MONOTONIC, &t0);
    for (;;) {
        struct pollfd p = {pp[0], POLLIN, 0};
        long ms;
        ssize_t r;
        clock_gettime(CLOCK_MONOTONIC, &t);
        ms = TOPE_RESTAURAR_MS - ((t.tv_sec - t0.tv_sec) * 1000 + (t.tv_nsec - t0.tv_nsec) / 1000000);
        const int pr = ms > 0 ? poll(&p, 1, (int)ms) : 0;
        if (pr < 0 && errno == EINTR) continue;
        if (pr <= 0) {
            kill(h, SIGKILL);
            break;
        }
        r = read(pp[0], b + n, sizeof b - 1 - n);
        if (r < 0 && errno == EINTR) continue;
        if (r <= 0) break;
        n += (size_t)r;
        if (n >= sizeof b - 1) break;
    }
    close(pp[0]);
    while (waitpid(h, &st, 0) < 0 && errno == EINTR) {}
    return n >= 2 && b[0] == 'o' && b[1] == 'k';
}

static void al_term(int s) {
    (void)s;
    g_term = 1;
}

static void cerrar_desde(int desde) {
#ifdef SYS_close_range
    if (syscall(SYS_close_range, (unsigned)desde, ~0U, 0) == 0) return;
#endif
    for (int i = desde; i < 4096; i++) close(i);
}

/* El cuerpo del guardián (hijo): canal en el 3, cerrojo en el 4, stdin/stdout a /dev/null, stderr el del padre; espera «R», el
 * fin de fichero (el padre ha muerto) o SIGTERM, restaura, contesta («K» bien, «F» mal) y sale; con «S», sale sin tocar nada. No
 * vuelve. */
static void guardian(int canal) {
    struct sigaction sa;
    sigset_t vacio;
    int c, k, dn, padre_muerto = 0;
    char x = 0;
    memset(&sa, 0, sizeof sa);
    sigemptyset(&sa.sa_mask);
    sa.sa_handler = SIG_IGN;
    sigaction(SIGINT, &sa, NULL);
    sigaction(SIGQUIT, &sa, NULL);
    sigaction(SIGHUP, &sa, NULL);
    sigaction(SIGPIPE, &sa, NULL);
    sigaction(SIGTSTP, &sa, NULL);
    sigaction(SIGTTIN, &sa, NULL);
    sigaction(SIGTTOU, &sa, NULL);
    sa.sa_handler = al_term; /* sin SA_RESTART: el read vuelve con EINTR */
    sigaction(SIGTERM, &sa, NULL);
    sigemptyset(&vacio);
    sigprocmask(SIG_SETMASK, &vacio, NULL);
    setsid(); /* fuera del grupo del terminal: Ctrl+C y el cierre del terminal no le llegan */
    c = fcntl(canal, F_DUPFD_CLOEXEC, 10);
    if (c < 0) _exit(1); /* sin canal no hay guardián: el padre lo verá (no contesta) y restaurará él */
    k = g_cerrojo >= 0 ? fcntl(g_cerrojo, F_DUPFD_CLOEXEC, 10) : -1;
    dn = open("/dev/null", O_RDWR);
    if (dn >= 0) dup2(dn, 0), dup2(dn, 1);
    dup2(c, 3);
    if (k >= 0) dup2(k, 4);
    else close(4);
    cerrar_desde(5); /* Wayland, Vulkan, la ISO, la tubería del padre… y las copias ≥ 10 */
    fcntl(3, F_SETFD, FD_CLOEXEC);
    fcntl(4, F_SETFD, FD_CLOEXEC);
    for (;;) {
        const ssize_t n = read(3, &x, 1);
        if (n == 1 && x == 'S') _exit(0); /* el cambio no llegó a hacerse: nada que devolver */
        if (n == 1 && x == 'R') break;
        if (n == 0) {
            padre_muerto = 1;
            break;
        }
        if (n < 0 && errno == EINTR && !g_term) continue;
        if (n < 0) break; /* SIGTERM u otro error: restaurar igual */
    }
    /* RKO (11/11/26 17:52) — T7.20 (ORQ, de la revisión de R): si el juego murió con el `hyprctl keyword` del cambio en vuelo, ese
     * hyprctl sigue vivo y podría llegar después de la restauración (el monitor se quedaría a 59,94). Con el padre muerto se esperan
     * 300 ms antes de restaurar: el keyword tarda unos ms. nanosleep es seguro tras el fork. */
    if (padre_muerto) dormir_ms(300);
    if (restaurar_seguro()) {
        if (padre_muerto) (void)!write(2, g_msg_muerto, g_msg_muerto_n);
        x = 'K';
    } else {
        (void)!write(2, g_msg_fallo, g_msg_fallo_n);
        x = 'F';
    }
    (void)!write(3, &x, 1);
    _exit(0);
}

static int crear_guardian(void) {
    int sv[2];
    pid_t p;
    if (socketpair(AF_UNIX, SOCK_STREAM | SOCK_CLOEXEC, 0, sv) != 0) return -1;
    fflush(NULL); /* que el hijo no herede nada a medio escribir de stdio (no lo usa, pero por si acaso) */
    p = fork();
    if (p < 0) {
        close(sv[0]), close(sv[1]);
        return -1;
    }
    if (p == 0) {
        close(sv[0]); /* el extremo del padre: si se quedara abierto aquí, el fin de fichero no llegaría nunca */
        guardian(sv[1]);
    }
    close(sv[1]);
    g_canal = sv[0];
    g_guardian = p;
    return 0;
}

/* ------------------------------------------------------------------ restaurar ---- */
/* En el propio proceso (sin guardián o con el guardián muerto): 1 si hyprctl dijo «ok». */
static int restaurar_aqui(void) {
    char* out = NULL;
    const int rc = hyprctl("keyword", "monitor", g_regla_antes, &out);
    const int ok = rc == 0 && out && strncmp(out, "ok", 2) == 0;
    if (!ok) fprintf(stderr, PRE "hyprctl no ha devuelto %s: «%.200s»\n", g_info.nombre, out ? out : "");
    free(out);
    return ok;
}

/* Al guardián: «R» (restaura y contesta) o «S» (sal sin tocar nada); lo recoge y suelta el canal. Devuelve 1 si contestó «K»,
 * -1 si «F» (no pudo), 0 si no contestó (no está). */
static int hablar_guardian(char orden) {
    int hecho = 0;
    if (g_canal >= 0) {
        char c = 0;
        if (send(g_canal, &orden, 1, MSG_NOSIGNAL) == 1) {
            struct pollfd p = {g_canal, POLLIN, 0};
            int r;
            while ((r = poll(&p, 1, TOPE_RESTAURAR_MS + 2000)) < 0 && errno == EINTR) {}
            if (r == 1 && recv(g_canal, &c, 1, 0) == 1) hecho = c == 'K' ? 1 : -1;
        }
        close(g_canal);
        g_canal = -1;
    }
    if (g_guardian > 0) { /* recogerlo (sale en cuanto contesta); si se queda colgado, fuera */
        int st;
        const int64_t tope = ahora_ms() + 2000;
        while (waitpid(g_guardian, &st, WNOHANG) == 0) {
            if (ahora_ms() > tope) {
                kill(g_guardian, SIGKILL);
                waitpid(g_guardian, &st, 0);
                break;
            }
            dormir_ms(5);
        }
        g_guardian = 0;
    }
    return hecho;
}

void mon_restaurar(void) {
    int hecho;
    if (!g_cambiado) return;
    g_cambiado = 0;
    hecho = hablar_guardian('R');
    if (hecho == 0) {
        fprintf(stderr, PRE "el guardián no está: restauro %s desde aquí\n", g_info.nombre);
        hecho = restaurar_aqui() ? 1 : -1;
    }
    if (hecho > 0) fprintf(stderr, PRE "%s vuelve a como estaba («%s»)\n", g_info.nombre, g_regla_antes);
    else
        fprintf(stderr, PRE "¡NO SE HA PODIDO devolver %s! A mano: hyprctl keyword monitor %s (o hyprctl reload)\n", g_info.nombre,
                g_regla_antes);
    if (g_cerrojo >= 0) close(g_cerrojo), g_cerrojo = -1;
}

/* ------------------------------------------------------------------ activar ---- */
static int leer_json(const char* a1, Json* j, char** txt) {
    *txt = NULL;
    if (hyprctl(a1, "-j", NULL, txt) != 0 || !*txt || jv_leer(j, *txt) != 0) {
        fprintf(stderr, PRE "`hyprctl %s -j` no da un JSON%s%.200s\n", a1, *txt && **txt ? ": " : "", *txt ? *txt : "");
        free(*txt);
        *txt = NULL;
        return -1;
    }
    return 0;
}

/* El refresco que da monitors -j para el monitor del nombre (-1 si no está o hyprctl falla) */
static double refresco_de(const char* nombre) {
    char* txt;
    Json j;
    Mon m[MON_MAX];
    double hz = -1;
    if (leer_json("monitors", &j, &txt) != 0) return -1;
    for (int i = 0, n = leer_monitores(&j, m); i < n; i++)
        if (strcmp(m[i].nombre, nombre) == 0) hz = m[i].hz;
    jv_soltar(&j);
    free(txt);
    return hz;
}

/* Elegir monitor y modo, preparar las reglas (g_info, g_regla_antes) y lo del guardián. Con el cerrojo ya tomado. MON_CAMBIADO aquí
 * quiere decir «listo para cambiar»; el cambio lo hace mon_activar. */
static MonResultado preparar(double hz, double* hz_modo, char* hz_txt, size_t cap) {
    char *txt = NULL, hz_antes_txt[32];
    Json j;
    Mon m[MON_MAX];
    const Mon* e = NULL;
    int n, id_ventana;
    double hz_antes_modo = 0;
    MonResultado res = MON_NADA;

    /* el monitor: el de la ventana si ya la lista, si no el enfocado (ahí abre Hyprland la nueva), si no el único */
    id_ventana = monitor_de_ventana();
    if (leer_json("monitors", &j, &txt) != 0) return MON_NADA;
    n = leer_monitores(&j, m);
    for (int i = 0; i < n && !e; i++)
        if (id_ventana >= 0 ? m[i].id == id_ventana : m[i].enfocado) e = &m[i];
    if (!e && n == 1) e = &m[0];
    if (!e) {
        fprintf(stderr, PRE "no sé en qué monitor va la ventana (%d monitores, ninguno enfocado): sigo sin cambiar nada\n", n);
        goto fin;
    }
    snprintf(g_info.nombre, sizeof g_info.nombre, "%s", e->nombre);
    g_info.id = e->id, g_info.ancho = e->ancho, g_info.alto = e->alto, g_info.hz_antes = g_info.hz = e->hz;
    if (e->apagado || (e->espejo[0] && strcmp(e->espejo, "none") != 0)) {
        fprintf(stderr, PRE "%s está %s: no lo toco\n", e->nombre, e->apagado ? "apagado" : "duplicando otro");
        goto fin;
    }
    if (buscar_modo(&j, e, hz, TOL_HZ, hz_modo, hz_txt, cap) != 0) {
        fprintf(stderr, PRE "%s no tiene un modo de %.2f Hz a %dx%d (los suyos: ", e->nombre, hz, e->ancho, e->alto);
        if (e->modos >= 0)
            for (int h = j.v[e->modos].hijo, k = 0; h >= 0; h = j.v[h].sig) {
                char s[64];
                int w, a;
                jv_txt(&j, h, s, sizeof s);
                if (sscanf(s, "%dx%d", &w, &a) == 2 && w == e->ancho && a == e->alto) fprintf(stderr, "%s%s", k++ ? ", " : "", s);
            }
        fprintf(stderr, "): sigo sin cambiar nada\n");
        goto fin;
    }
    if (fabs(e->hz - *hz_modo) <= TOL_HZ) {
        fprintf(stderr, PRE "%s ya está a %s Hz: no hay nada que cambiar ni que devolver\n", e->nombre, hz_txt);
        res = MON_YA;
        goto fin;
    }
    if (buscar_modo(&j, e, e->hz, 0.01, &hz_antes_modo, hz_antes_txt, sizeof hz_antes_txt) != 0)
        snprintf(hz_antes_txt, sizeof hz_antes_txt, "%.3f", e->hz);
    hacer_regla(g_regla_antes, sizeof g_regla_antes, e, hz_antes_txt);
    hacer_regla(g_info.regla, sizeof g_info.regla, e, hz_txt);
    snprintf(g_info.regla_antes, sizeof g_info.regla_antes, "%s", g_regla_antes);
    /* lo que necesitará el guardián, ya escrito */
    g_argv_rest[0] = (char*)"hyprctl", g_argv_rest[1] = (char*)"keyword", g_argv_rest[2] = (char*)"monitor";
    g_argv_rest[3] = g_regla_antes, g_argv_rest[4] = NULL;
    g_msg_muerto_n = (size_t)snprintf(g_msg_muerto, sizeof g_msg_muerto,
                                      PRE "el juego ha terminado sin pasar por la salida (señal o caída): el guardián devuelve %s a como estaba («%s»)\n",
                                      g_info.nombre, g_regla_antes);
    g_msg_fallo_n = (size_t)snprintf(g_msg_fallo, sizeof g_msg_fallo,
                                     PRE "¡el guardián NO HA PODIDO devolver %s! A mano: hyprctl keyword monitor %s (o hyprctl reload)\n",
                                     g_info.nombre, g_regla_antes);
    if (g_msg_muerto_n >= sizeof g_msg_muerto) g_msg_muerto_n = sizeof g_msg_muerto - 1;
    if (g_msg_fallo_n >= sizeof g_msg_fallo) g_msg_fallo_n = sizeof g_msg_fallo - 1;
    res = MON_CAMBIADO;
fin:
    jv_soltar(&j);
    free(txt);
    return res;
}

MonResultado mon_activar(double hz, MonInfo* info) {
    const char* firma = getenv("HYPRLAND_INSTANCE_SIGNATURE");
    char* out = NULL;
    char hz_txt[32] = "";
    double hz_modo = 0, ahora = -1;
    MonResultado res;
    int rc;

    if (info) memset(info, 0, sizeof *info);
    if (g_activado) {
        fprintf(stderr, PRE "mon_activar solo una vez por proceso\n");
        return MON_NADA;
    }
    g_activado = 1;
    if (!(hz > 0)) return MON_NADA;
    if (!firma || !*firma) {
        fprintf(stderr, PRE "no es Hyprland (falta HYPRLAND_INSTANCE_SIGNATURE): sigo sin cambiar el monitor\n");
        return MON_NADA;
    }
    if (resolver_hyprctl() != 0) {
        fprintf(stderr, PRE "no encuentro %s: sigo sin cambiar el monitor\n", getenv("SCON4_HYPRCTL") ? getenv("SCON4_HYPRCTL") : "hyprctl");
        return MON_NADA;
    }
    /* el cerrojo ANTES de leer la configuración «de antes»: si lo tiene otro, puede estar a medio restaurar */
    if ((g_cerrojo = tomar_cerrojo(firma)) < 0) {
        fprintf(stderr, PRE "otro scon4-core sigue con un monitor cambiado tras 5 s: no toco nada\n");
        return MON_NADA;
    }
    res = preparar(hz, &hz_modo, hz_txt, sizeof hz_txt);
    if (res != MON_CAMBIADO) goto suelta;
    if (crear_guardian() != 0) {
        fprintf(stderr, PRE "no puedo crear el guardián (%s): sin él no cambio el monitor\n", strerror(errno));
        res = MON_NADA;
        goto suelta;
    }
    g_cambiado = 1; /* desde aquí, cualquier salida restaura: el guardián ya espera */
    rc = hyprctl("keyword", "monitor", g_info.regla, &out);
    if (rc != 0 || !out || strncmp(out, "ok", 2) != 0) {
        fprintf(stderr, PRE "`hyprctl keyword monitor %s` no ha ido (%d): «%.200s»\n", g_info.regla, rc, out ? out : "");
        free(out);
        ahora = refresco_de(g_info.nombre);
        if (ahora > 0 && fabs(ahora - g_info.hz_antes) <= TOL_HZ) { /* no ha cambiado nada: el guardián sale sin tocar */
            g_cambiado = 0;
            hablar_guardian('S');
            fprintf(stderr, PRE "%s sigue como estaba: sigo sin cambiar nada\n", g_info.nombre);
        } else {
            mon_restaurar(); /* por si se aplicó a medias */
        }
        res = MON_NADA;
        goto suelta;
    }
    free(out);
    /* comprobarlo: el refresco nuevo en monitors -j (Hyprland lo aplica al momento; hasta 2 s) */
    for (int i = 0; i < 20; i++) {
        ahora = refresco_de(g_info.nombre);
        if (ahora > 0 && fabs(ahora - hz_modo) <= TOL_HZ) break;
        dormir_ms(100);
    }
    g_info.hz = ahora;
    if (!(ahora > 0 && fabs(ahora - hz_modo) <= TOL_HZ)) {
        fprintf(stderr, PRE "tras el cambio, %s sigue a %.3f Hz (no a %s): lo devuelvo y sigo sin cambiar nada\n", g_info.nombre, ahora,
                hz_txt);
        mon_restaurar();
        res = MON_NADA;
        goto suelta;
    }
    fprintf(stderr, PRE "%s pasa de %.2f Hz a %s Hz mientras dure el juego («%s»; se devuelve al salir; guardián %d)\n", g_info.nombre,
            g_info.hz_antes, hz_txt, g_info.regla, (int)g_guardian);
    if (info) *info = g_info;
    return MON_CAMBIADO;
suelta:
    if (g_cerrojo >= 0) close(g_cerrojo), g_cerrojo = -1;
    if (info) *info = g_info;
    return res;
}

int mon_comprobar_ventana(void) {
    int id;
    if (!g_hyprctl[0] || !g_info.nombre[0]) return -1;
    id = monitor_de_ventana();
    if (id < 0) {
        fprintf(stderr, PRE "hyprctl aún no lista la ventana: no sé en qué monitor está\n");
        return -1;
    }
    if (id != g_info.id) {
        fprintf(stderr, PRE "¡la ventana está en el monitor %d, no en %s (el cambiado a %.2f Hz)! El vsync irá a destiempo: muévela "
                        "a %s o cierra y lanza con %s enfocado\n", id, g_info.nombre, g_info.hz, g_info.nombre, g_info.nombre);
        return 0;
    }
    fprintf(stderr, PRE "la ventana está en %s (%.2f Hz)\n", g_info.nombre, g_info.hz);
    return 1;
}

int mon_guardian(void) { return (int)g_guardian; }
