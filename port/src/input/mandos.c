/* RKO (22/10/26 20:18) — T7.3: mandos.ini y perfiles (mandos.h). C puro, sin SDL ni libm. */
#include "mandos.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#if defined(__vita__)
#include <unistd.h> /* RKO (10/12/26 07:59) — T9.16b (B): fsync en mandos_reescribir_seccion (solo la Vita; el PC no cambia) */
int fileno(FILE* f); /* (newlib solo la declara fuera de C99 estricto) */
#endif

const char* const mandos_destino_nombre[D_NUM] = {
    "A", "B", "X", "Y", "Z", "L", "R", "START",
    "cruceta.arriba", "cruceta.abajo", "cruceta.izquierda", "cruceta.derecha",
    "stick.arriba", "stick.abajo", "stick.izquierda", "stick.derecha",
    "c.arriba", "c.abajo", "c.izquierda", "c.derecha",
    "stick", "c", "L.analogico", "R.analogico",
};
const char* const mandos_atajo_nombre[A_NUM] = {
    "pausa", "avance", "visor", "datos", "entrada", "grabar", "volcado", "asignar", "pantalla",
    "menu", /* RKO (12/11/26 18:42) — T7.21b (A) */
    "salir", /* RKO (24/11/26 19:28) — T8.27 (A) */
};

static const char* const gpb_nombre[GPB_NUM] = {
    "sur", "este", "oeste", "norte", "back", "guide", "start", "l3", "r3", "lb", "rb",
    "cruceta.arriba", "cruceta.abajo", "cruceta.izquierda", "cruceta.derecha", "misc1",
    "pala1", "pala2", "pala3", "pala4", "touchpad", "misc2", "misc3", "misc4", "misc5", "misc6",
};

/* ------------------------------------------------------------------ utilidades de texto ---- */
static int minus(int c) { return c >= 'A' && c <= 'Z' ? c - 'A' + 'a' : c; }
static int igual_ci(const char* a, const char* b) {
    while (*a && *b && minus((unsigned char)*a) == minus((unsigned char)*b)) a++, b++;
    return *a == 0 && *b == 0;
}
static int contiene_ci(const char* pajar, const char* aguja) {
    size_t n = strlen(aguja);
    for (; *pajar; pajar++) {
        size_t i = 0;
        while (i < n && pajar[i] && minus((unsigned char)pajar[i]) == minus((unsigned char)aguja[i])) i++;
        if (i == n) return 1;
    }
    return n == 0;
}
static char* recorta(char* s) {
    char* e;
    while (*s == ' ' || *s == '\t') s++;
    e = s + strlen(s);
    while (e > s && (e[-1] == ' ' || e[-1] == '\t' || e[-1] == '\r' || e[-1] == '\n')) *--e = 0;
    return s;
}
static void copia(char* dst, size_t n, const char* src) {
    size_t l = strlen(src);
    if (l >= n) l = n - 1;
    memcpy(dst, src, l);
    dst[l] = 0;
}
/* «# …» a partir de un # al principio o tras un blanco.
 * RKO (22/10/26 21:10) — T7.3 (rev-entrada): fuera de comillas. El asistente nombra el perfil con el nombre del
 * dispositivo («[perfil "Pad #2"]»); sin esto, la cabecera quedaba cortada y el fichero recién escrito no se podía leer. */
static void quita_comentario(char* s) {
    int comillas = 0;
    for (char* p = s; *p; p++) {
        if (*p == '"') comillas = !comillas;
        else if (!comillas && *p == '#' && (p == s || p[-1] == ' ' || p[-1] == '\t')) {
            *p = 0;
            return;
        }
    }
}
/* «analógico» → «analogico» (la ó en UTF-8) */
static void sin_acentos(char* s) {
    char* o = s;
    for (char* p = s; *p; p++) {
        unsigned char c = (unsigned char)*p, d = (unsigned char)p[1];
        if (c == 0xC3 && (d == 0xB3 || d == 0xA1 || d == 0xA9 || d == 0xAD || d == 0xBA)) {
            *o++ = d == 0xB3 ? 'o' : d == 0xA1 ? 'a' : d == 0xA9 ? 'e' : d == 0xAD ? 'i' : 'u';
            p++;
        } else {
            *o++ = *p;
        }
    }
    *o = 0;
}
static int es_si(const char* v, int* out) {
    if (igual_ci(v, "si") || igual_ci(v, "sí") || igual_ci(v, "1") || igual_ci(v, "on")) return *out = 1, 1;
    if (igual_ci(v, "no") || igual_ci(v, "0") || igual_ci(v, "off")) return *out = 0, 1;
    return 0;
}
/* «5%», «0.05», «0,05» o «5» (> 1 = porcentaje) → fracción */
static int fraccion(const char* v, double* out) {
    char tmp[32], *e;
    double x;
    copia(tmp, sizeof tmp, v);
    for (char* p = tmp; *p; p++)
        if (*p == ',') *p = '.';
    x = strtod(tmp, &e);
    if (e == tmp) return 0;
    while (*e == ' ') e++;
    if (*e == '%') x /= 100.0, e++;
    else if (x > 1.0) x /= 100.0;
    /* RKO (22/10/26 21:10) — T7.3 (rev-entrada): !(0 ≤ x ≤ 1) también rechaza «nan» (strtod lo acepta): con
     * zona_muerta = nan cualquier ruido del stick daba la inclinación completa (101,0) sin ningún error */
    if (*e || !(x >= 0.0 && x <= 1.0)) return 0;
    *out = x;
    return 1;
}
static int hex4(const char* s, uint16_t* out) {
    unsigned v = 0;
    for (int i = 0; i < 4; i++) {
        int c = minus((unsigned char)s[i]);
        if (c >= '0' && c <= '9') v = v * 16 + (unsigned)(c - '0');
        else if (c >= 'a' && c <= 'f') v = v * 16 + (unsigned)(c - 'a' + 10);
        else return 0;
    }
    *out = (uint16_t)v;
    return 1;
}

/* ------------------------------------------------------------------ entradas ---- */
static int numero(const char** p, int max) {
    int v = 0, n = 0;
    while (**p >= '0' && **p <= '9' && n < 3) v = v * 10 + (*(*p)++ - '0'), n++;
    return n && v < max ? v : -1;
}

int mandos_entrada_de_txt(const char* txt, Entrada* e) {
    char t[64];
    const char* p;
    int i;

    memset(e, 0, sizeof(*e));
    e->tecla = -1;
    copia(t, sizeof t, txt);
    p = recorta(t);
    if (!*p) return -1;
    if (!strncmp(p, "tecla:", 6) || !strncmp(p, "TECLA:", 6)) {
        if (!p[6] || strlen(p + 6) >= sizeof(e->nombre)) return -1;
        e->tipo = E_TECLA;
        copia(e->nombre, sizeof e->nombre, p + 6);
        return 0;
    }
    for (i = 0; i < GPB_NUM; i++)
        if (igual_ci(p, gpb_nombre[i])) {
            e->tipo = E_GP_BOTON, e->idx = (uint8_t)i;
            return 0;
        }
    if (igual_ci(p, "lt") || igual_ci(p, "rt")) {
        e->tipo = E_GP_GATILLO, e->idx = minus(p[0]) == 'l' ? GPE_LT : GPE_RT;
        return 0;
    }
    if (igual_ci(p, "izq") || igual_ci(p, "der")) {
        e->tipo = E_GP_STICK, e->idx = minus(p[0]) == 'i' ? 0 : 1;
        return 0;
    }
    if ((!strncmp(p, "izq.", 4) || !strncmp(p, "der.", 4))) {
        int base = p[0] == 'i' ? GPE_IZQ_X : GPE_DER_X;
        const char* d = p + 4;
        e->tipo = E_GP_EJE;
        if (igual_ci(d, "arriba")) e->idx = (uint8_t)(base + 1), e->signo = -1;
        else if (igual_ci(d, "abajo")) e->idx = (uint8_t)(base + 1), e->signo = 1;
        else if (igual_ci(d, "izquierda")) e->idx = (uint8_t)base, e->signo = -1;
        else if (igual_ci(d, "derecha")) e->idx = (uint8_t)base, e->signo = 1;
        else return -1;
        return 0;
    }
    if (p[0] == 'b' && p[1] >= '0' && p[1] <= '9') {
        const char* q = p + 1;
        int n = numero(&q, 64);
        if (n < 0 || *q) return -1;
        e->tipo = E_JS_BOTON, e->idx = (uint8_t)n;
        return 0;
    }
    if (p[0] == 'h' && p[1] >= '0' && p[1] <= '9') {
        const char* q = p + 1;
        int n = numero(&q, 8);
        if (n < 0 || *q++ != '.') return -1;
        e->tipo = E_JS_HAT, e->idx = (uint8_t)n;
        if (igual_ci(q, "arriba")) e->idx2 = 1;
        else if (igual_ci(q, "derecha")) e->idx2 = 2;
        else if (igual_ci(q, "abajo")) e->idx2 = 4;
        else if (igual_ci(q, "izquierda")) e->idx2 = 8;
        else return -1;
        return 0;
    }
    if (p[0] == 'a' && p[1] >= '0' && p[1] <= '9') {
        const char* q = p + 1;
        int n = numero(&q, 16), m;
        if (n < 0) return -1;
        e->idx = (uint8_t)n;
        if (!*q) return e->tipo = E_JS_EJE_ENTERO, 0;
        if ((*q == '+' || *q == '-') && !q[1]) return e->tipo = E_JS_EJE, e->signo = *q == '+' ? 1 : -1, 0;
        e->tipo = E_JS_STICK;
        if (*q == '~') e->signo |= 1, q++;
        if (*q++ != ',' || *q++ != 'a') return -1;
        m = numero(&q, 16);
        if (m < 0) return -1;
        e->idx2 = (uint8_t)m;
        if (*q == '~') e->signo |= 2, q++;
        return *q ? -1 : 0;
    }
    return -1;
}

const char* mandos_entrada_txt(const Entrada* e, char* buf, size_t n) {
    static const char* dir[] = {"arriba", "abajo", "izquierda", "derecha"};
    switch (e->tipo) {
    case E_GP_BOTON: snprintf(buf, n, "%s", e->idx < GPB_NUM ? gpb_nombre[e->idx] : "?"); break;
    case E_GP_GATILLO: snprintf(buf, n, "%s", e->idx == GPE_LT ? "lt" : "rt"); break;
    case E_GP_STICK: snprintf(buf, n, "%s", e->idx ? "der" : "izq"); break;
    case E_GP_EJE: {
        int y = (e->idx & 1) != 0;
        snprintf(buf, n, "%s.%s", e->idx >= GPE_DER_X ? "der" : "izq", dir[y ? (e->signo < 0 ? 0 : 1) : (e->signo < 0 ? 2 : 3)]);
        break;
    }
    case E_JS_BOTON: snprintf(buf, n, "b%u", e->idx); break;
    case E_JS_HAT:
        snprintf(buf, n, "h%u.%s", e->idx, e->idx2 == 1 ? "arriba" : e->idx2 == 2 ? "derecha" : e->idx2 == 4 ? "abajo" : "izquierda");
        break;
    case E_JS_EJE: snprintf(buf, n, "a%u%c", e->idx, e->signo > 0 ? '+' : '-'); break;
    case E_JS_EJE_ENTERO: snprintf(buf, n, "a%u", e->idx); break;
    case E_JS_STICK: snprintf(buf, n, "a%u%s,a%u%s", e->idx, e->signo & 1 ? "~" : "", e->idx2, e->signo & 2 ? "~" : ""); break;
    case E_TECLA: snprintf(buf, n, "tecla:%s", e->nombre); break;
    default: snprintf(buf, n, "-"); break;
    }
    return buf;
}

static int misma_entrada(const Entrada* a, const Entrada* b) {
    if (a->tipo != b->tipo) return 0;
    if (a->tipo == E_TECLA) return a->tecla >= 0 ? a->tecla == b->tecla : igual_ci(a->nombre, b->nombre);
    return a->idx == b->idx && a->idx2 == b->idx2 && a->signo == b->signo;
}

/* ¿vale la entrada para ese destino? */
static int encaja(int d, const Entrada* e) {
    if (d == D_STICK || d == D_C) return e->tipo == E_GP_STICK || e->tipo == E_JS_STICK;
    if (d == D_L_ANALOGICO || d == D_R_ANALOGICO)
        return e->tipo == E_GP_GATILLO || e->tipo == E_JS_EJE || e->tipo == E_JS_EJE_ENTERO;
    return e->tipo != E_GP_STICK && e->tipo != E_JS_STICK && e->tipo != E_JS_EJE_ENTERO && e->tipo != E_NADA;
}

/* ------------------------------------------------------------------ valores por defecto ---- */
void mandos_perfil_vacio(Perfil* p, const char* nombre, int tipo) {
    memset(p, 0, sizeof(*p));
    copia(p->nombre, sizeof p->nombre, nombre);
    p->tipo = tipo;
    p->zona_muerta = 0.05, p->saturacion = 0.95;
    p->c_zona_muerta = 0.05, p->c_saturacion = 0.95;
    p->gatillo_click = 0.85, p->umbral = 0.50;
    p->socd = -1, p->octogono = -1;
}

static void pon(Perfil* p, int d, const char* alts) {
    char t[128], *s, *sig;
    copia(t, sizeof t, alts);
    for (s = t; s; s = sig) {
        sig = strchr(s, '|');
        if (sig) *sig++ = 0;
        if (p->nasig[d] < MANDOS_MAX_ALT && mandos_entrada_de_txt(s, &p->asig[d][p->nasig[d]]) == 0) p->nasig[d]++;
    }
}

static Perfil defecto_gamepad, defecto_teclado;
static Perfil defecto_deck; /* RKO (24/11/26 19:29) — T8.27 (C): el mando de la Steam Deck (mandos_es_deck) */
static int defectos_hechos;

static void hacer_defectos(void) {
    Perfil* g = &defecto_gamepad;
    Perfil* k = &defecto_teclado;

    if (defectos_hechos) return;
    defectos_hechos = 1;
    /* el GCPadNew.ini del usuario (Dolphin), por posición */
    mandos_perfil_vacio(g, "gamepad (de serie)", TIPO_GAMEPAD);
    pon(g, D_A, "sur"), pon(g, D_B, "oeste"), pon(g, D_X, "este"), pon(g, D_Y, "norte"), pon(g, D_Z, "rb");
    pon(g, D_L, "lt | lb"), pon(g, D_R, "rt"), pon(g, D_START, "start");
    pon(g, D_STICK, "izq"), pon(g, D_C, "der");
    pon(g, D_STICK_ARRIBA, "cruceta.arriba"), pon(g, D_STICK_ABAJO, "cruceta.abajo");
    pon(g, D_STICK_IZQUIERDA, "cruceta.izquierda"), pon(g, D_STICK_DERECHA, "cruceta.derecha");
    pon(g, D_L_ANALOGICO, "lt"), pon(g, D_R_ANALOGICO, "rt");

    /* RKO (24/11/26 19:29) — T8.27 (C): el mando de la Steam Deck. Con Steam (modo Juego, o lanzado desde Steam) llega como «Steam Virtual
     * Gamepad», un XInput (28de:11ff) que SDL presenta con el VID:PID y el nombre del mando real (28de:1205, «Steam Deck»: el fichero de
     * SteamVirtualGamepadInfo); sin Steam, SDL abre el mando real por HIDAPI (28de:1205). Las dos vías dan la disposición Xbox por posición
     * (A abajo, B a la derecha, X a la izquierda, Y arriba; View = back, Menu = start; los botones Steam y «…» no llegan al juego: son de
     * Steam), así que el perfil es el de serie de gamepad con su nombre, para que la tarjeta diga qué mando es. Los 4 botones traseros
     * (L4/L5/R4/R5 = pala1-4) y el panel táctil (touchpad) quedan SIN asignar: el XInput de Steam no los trae y por HIDAPI, aunque llegan,
     * no van a nada ni entran en los atajos. El toque de Back abre el menú y Back + Start mantenidos, «¿Salir del port?» (atajos de serie,
     * iguales para todos los mandos). Un perfil del usuario en mandos.ini (por dispositivo, por nombre o el genérico de gamepad) manda
     * sobre este. */
    defecto_deck = defecto_gamepad;
    copia(defecto_deck.nombre, sizeof defecto_deck.nombre, "Steam Deck (de serie)");

    mandos_perfil_vacio(k, "teclado (de serie)", TIPO_TECLADO);
    k->filtro.teclado = 1;
    pon(k, D_STICK_ARRIBA, "tecla:W"), pon(k, D_STICK_ABAJO, "tecla:S");
    pon(k, D_STICK_IZQUIERDA, "tecla:A"), pon(k, D_STICK_DERECHA, "tecla:D");
    pon(k, D_A, "tecla:J"), pon(k, D_B, "tecla:U"), pon(k, D_X, "tecla:K"), pon(k, D_Y, "tecla:I");
    pon(k, D_Z, "tecla:L"), pon(k, D_L, "tecla:O"), pon(k, D_R, "tecla:P"), pon(k, D_START, "tecla:Return");
    pon(k, D_C_ARRIBA, "tecla:Up"), pon(k, D_C_ABAJO, "tecla:Down");
    pon(k, D_C_IZQUIERDA, "tecla:Left"), pon(k, D_C_DERECHA, "tecla:Right");
}

const Perfil* mandos_perfil_defecto(int tipo) {
    hacer_defectos();
    return tipo == TIPO_GAMEPAD ? &defecto_gamepad : tipo == TIPO_TECLADO ? &defecto_teclado : NULL;
}

static void pon_atajo(Mandos* m, int a, const char* alts);

void mandos_defecto(Mandos* m) {
    memset(m, 0, sizeof(*m));
    m->socd_ultimo = 0;
    m->octogono = 1;
    m->vibracion = 1;
    m->en_segundo_plano = 1;
    m->pausa_al_desconectar = 1;
    m->acorde = 3; /* T7.4: 50 ms (en el 8BitDo, START llegó 8 y 17 ms antes que Back); solo con un atajo back+start */
    /* RKO (12/11/26 20:26) — T7.21b (sesión con el usuario): el toque de Back abre y cierra el MENÚ (pausa + menú; al cerrarlo, sigue), no la
     * pausa sola; la pausa sin menú y el avance de un frame quedan en F1/F2 (y back+rb). */
    pon_atajo(m, A_PAUSA, "tecla:F1"); /* T7.4: antes back+start (un Start adelantado llegaba al juego); hasta T7.21b, también toque:back */
    pon_atajo(m, A_AVANCE, "tecla:F2 | back+rb | en_pausa:rb"); /* T7.4: en_pausa, para el Obsidian */
    pon_atajo(m, A_VISOR, "tecla:F3 | back+norte");
    pon_atajo(m, A_DATOS, "tecla:F4 | back+oeste");
    pon_atajo(m, A_ENTRADA, "tecla:F5 | back+este");
    pon_atajo(m, A_GRABAR, "tecla:F6 | back+lb | en_pausa:lb");
    pon_atajo(m, A_VOLCADO, "tecla:F7");
    pon_atajo(m, A_ASIGNAR, "tecla:F8");
    pon_atajo(m, A_PANTALLA, "tecla:F11");
    pon_atajo(m, A_MENU, "tecla:F10 | en_pausa:start | toque:back"); /* RKO (12/11/26 18:42) — T7.21b (A): el menú de entrenamiento (en la pausa, START) */
    /* RKO (24/11/26 19:28) — T8.27 (A): «¿Salir del port?» con Back+Start MANTENIDOS ≈ 2 s (petición del usuario, 24/11/26: salir desde el mando en la Deck y la
     * Vita). El toque de Back no salta (Start va con él: otro_boton) y START no llega al juego mientras Back está pulsado (es compañero del
     * modificador: sup); en la pausa, «en_pausa:start» tampoco (entrada_sdl.c). Sin tecla: con teclado está F10 → la fila «Salir del port». */
    pon_atajo(m, A_SALIR, "back+start");
}

/* «tecla:F1 | back+start | toque:back» → atajos. Devuelve el número de alternativas que no se entienden. */
static int lee_atajo(Mandos* m, int a, const char* alts) {
    char t[256], *s, *sig;
    int malas = 0;
    m->natajos[a] = 0;
    copia(t, sizeof t, alts);
    for (s = t; s; s = sig) {
        Atajo at;
        char* mas;
        sig = strchr(s, '|');
        if (sig) *sig++ = 0;
        memset(&at, 0, sizeof at);
        s = recorta(s);
        /* T7.4: «toque:» (al soltar, sin combinar) y «en_pausa:» (sola, con el port en pausa): sin modificador */
        if (!strncmp(s, "toque:", 6) || !strncmp(s, "en_pausa:", 9)) {
            if (s[0] == 't') at.toque = 1, s += 6;
            else at.en_pausa = 1, s += 9;
            if (strchr(s, '+') && strncmp(recorta(s), "tecla:", 6) != 0 && s[strlen(s) - 1] != '+') {
                malas++;
                continue;
            }
        }
        mas = at.toque || at.en_pausa ? NULL : strchr(s, '+');
        /* «a1+» es un medio eje, no una combinación: solo cuenta un + seguido de algo */
        while (mas && !mas[1 + strspn(mas + 1, " \t")]) mas = strchr(mas + 1, '+');
        if (mas && strncmp(recorta(s), "tecla:", 6) != 0) {
            *mas = 0;
            if (mandos_entrada_de_txt(s, &at.mod) != 0 || mandos_entrada_de_txt(mas + 1, &at.e) != 0) {
                malas++;
                continue;
            }
        } else if (mandos_entrada_de_txt(s, &at.e) != 0) {
            malas++;
            continue;
        }
        if (at.e.tipo == E_GP_STICK || at.e.tipo == E_JS_STICK || at.e.tipo == E_JS_EJE_ENTERO) {
            malas++;
            continue;
        }
        if (m->natajos[a] < MANDOS_MAX_ALT) m->atajos[a][m->natajos[a]++] = at;
    }
    return malas;
}
static void pon_atajo(Mandos* m, int a, const char* alts) { (void)lee_atajo(m, a, alts); }

/* ------------------------------------------------------------------ lectura del fichero ---- */
enum { SEC_NADA, SEC_GENERAL, SEC_ATAJOS, SEC_PERFIL, SEC_JUGADOR, SEC_DESCONOCIDA };

/* «[perfil "X"]» → SEC_PERFIL y X; «[jugador.2]» → SEC_JUGADOR y "2" */
static int seccion_de(const char* linea, char* nombre, size_t n) {
    char t[256], *s, *e;
    copia(t, sizeof t, linea);
    s = recorta(t);
    nombre[0] = 0;
    if (*s != '[') return SEC_NADA;
    e = strrchr(s, ']');
    if (!e) return SEC_DESCONOCIDA;
    *e = 0;
    s = recorta(s + 1);
    if (igual_ci(s, "general")) return SEC_GENERAL;
    if (igual_ci(s, "atajos")) return SEC_ATAJOS;
    if (!strncmp(s, "jugador.", 8)) {
        copia(nombre, n, recorta(s + 8));
        return SEC_JUGADOR;
    }
    if (!strncmp(s, "perfil", 6) && (s[6] == ' ' || s[6] == '\t' || s[6] == '"')) {
        char* q = recorta(s + 6);
        size_t l = strlen(q);
        if (l >= 2 && q[0] == '"' && q[l - 1] == '"') {
            q[l - 1] = 0;
            q++;
        }
        copia(nombre, n, q);
        return SEC_PERFIL;
    }
    return SEC_DESCONOCIDA;
}

static int lee_filtro(Filtro* f, const char* clave, const char* v) {
    if (igual_ci(clave, "dispositivo")) {
        if (igual_ci(v, "teclado")) return f->teclado = 1, 1;
        if (strlen(v) == 9 && v[4] == ':' && hex4(v, &f->vid) && hex4(v + 5, &f->pid)) return f->tiene_vidpid = 1, 1;
        return -1;
    }
    if (igual_ci(clave, "guid")) {
        if (strlen(v) != 32) return -1;
        copia(f->guid, sizeof f->guid, v);
        return 1;
    }
    if (igual_ci(clave, "nombre")) return copia(f->nombre, sizeof f->nombre, v), 1;
    if (igual_ci(clave, "serie")) return copia(f->serie, sizeof f->serie, v), 1;
    return 0;
}

static void quita_comillas(char* v) {
    size_t l = strlen(v);
    if (l >= 2 && v[0] == '"' && v[l - 1] == '"') {
        memmove(v, v + 1, l - 2);
        v[l - 2] = 0;
    }
}

int mandos_leer_texto(Mandos* m, const char* nombre_fichero, const char* texto, void* errv) {
    FILE* err = errv ? (FILE*)errv : stderr;
    int sec = SEC_NADA, nlinea = 0;
    Perfil* perfil = NULL;
    Jugador* jug = NULL;
    const char* p = texto;

#define MALA(...)                                                                \
    do {                                                                         \
        fprintf(err, "%s:%d: ", nombre_fichero, nlinea);                         \
        fprintf(err, __VA_ARGS__);                                               \
        fputc('\n', err);                                                        \
        m->nerrores++;                                                           \
    } while (0)

    if ((unsigned char)p[0] == 0xEF && (unsigned char)p[1] == 0xBB && (unsigned char)p[2] == 0xBF) p += 3; /* BOM */
    while (*p) {
        char ln[1024], *s, *igual, *clave, *v;
        size_t l = strcspn(p, "\n");
        char nombre[128];

        if (l >= sizeof ln) l = sizeof ln - 1;
        memcpy(ln, p, l);
        ln[l] = 0;
        p += strcspn(p, "\n");
        if (*p == '\n') p++;
        nlinea++;
        quita_comentario(ln);
        s = recorta(ln);
        if (!*s) continue;
        if (*s == '[') {
            perfil = NULL, jug = NULL;
            sec = seccion_de(s, nombre, sizeof nombre);
            if (sec == SEC_PERFIL) {
                if (m->nperfiles >= MANDOS_MAX_PERFILES) {
                    MALA("demasiados perfiles (máximo %d): se ignora «%s»", MANDOS_MAX_PERFILES, nombre);
                    sec = SEC_DESCONOCIDA;
                } else {
                    perfil = &m->perfiles[m->nperfiles++];
                    mandos_perfil_vacio(perfil, nombre, TIPO_CUALQUIERA);
                    perfil->linea = nlinea;
                }
            } else if (sec == SEC_JUGADOR) {
                int n = atoi(nombre);
                if (n < 1 || n > 4 || nombre[1]) {
                    MALA("jugador «%s»: tiene que ser 1, 2, 3 o 4", nombre);
                    sec = SEC_DESCONOCIDA;
                } else {
                    jug = &m->jugador[n - 1];
                }
            } else if (sec == SEC_DESCONOCIDA) {
                MALA("sección desconocida «%s» (se ignora hasta la siguiente)", s);
            }
            continue;
        }
        igual = strchr(s, '=');
        if (!igual) {
            MALA("se esperaba «clave = valor»: «%s»", s);
            continue;
        }
        *igual = 0;
        clave = recorta(s);
        v = recorta(igual + 1);
        sin_acentos(clave);
        if (sec == SEC_DESCONOCIDA) continue;
        if (sec == SEC_NADA) {
            MALA("«%s» fuera de sección", clave);
            continue;
        }
        if (sec == SEC_GENERAL) {
            int b;
            sin_acentos(v);
            if (igual_ci(clave, "socd")) {
                if (igual_ci(v, "neutro")) m->socd_ultimo = 0;
                else if (igual_ci(v, "ultimo") || igual_ci(v, "ultima")) m->socd_ultimo = 1;
                else MALA("socd = neutro | ultimo, no «%s»", v);
            } else if (igual_ci(clave, "puerta")) {
                if (igual_ci(v, "octogono")) m->octogono = 1;
                else if (igual_ci(v, "circulo")) m->octogono = 0;
                else MALA("puerta = octogono | circulo, no «%s»", v);
            } else if (igual_ci(clave, "vibracion") || igual_ci(clave, "entrada_en_segundo_plano") ||
                       igual_ci(clave, "pausa_al_desconectar")) {
                if (!es_si(v, &b)) MALA("%s = si | no, no «%s»", clave, v);
                else if (igual_ci(clave, "vibracion")) m->vibracion = b;
                else if (igual_ci(clave, "entrada_en_segundo_plano")) m->en_segundo_plano = b;
                else m->pausa_al_desconectar = b;
            } else if (igual_ci(clave, "jugadores")) {
                if (!igual_ci(v, "fijos_y_start")) MALA("jugadores = fijos_y_start (de momento el único modo), no «%s»", v);
            } else if (igual_ci(clave, "acorde")) { /* RKO (23/10/26 15:55) — T7.4 */
                const char* q = recorta(v);
                int n = numero(&q, 11);
                if (n < 0 || *q) MALA("acorde = 0-10 (frames), no «%s»", v);
                else m->acorde = n;
            } else if (igual_ci(clave, "carpeta_grabaciones")) {
                quita_comillas(v);
                copia(m->carpeta_grabaciones, sizeof m->carpeta_grabaciones, v);
            } else {
                MALA("clave desconocida en [general]: «%s»", clave);
            }
            continue;
        }
        if (sec == SEC_ATAJOS) {
            int a, malas;
            for (a = 0; a < A_NUM && !igual_ci(clave, mandos_atajo_nombre[a]); a++) {}
            if (a == A_NUM) {
                MALA("atajo desconocido «%s» (pausa avance visor datos entrada grabar volcado asignar pantalla menu salir)", clave);
                continue;
            }
            if (!*v) { /* «pausa =» vacío: sin atajo */
                m->natajos[a] = 0;
                continue;
            }
            malas = lee_atajo(m, a, v);
            if (malas) MALA("atajo %s: %d entrada(s) que no se entienden en «%s»", clave, malas, v);
            continue;
        }
        if (sec == SEC_JUGADOR) {
            int r;
            if (igual_ci(clave, "perfil")) {
                quita_comillas(v);
                copia(jug->perfil, sizeof jug->perfil, v);
                continue;
            }
            r = lee_filtro(&jug->filtro, clave, v);
            if (r < 0) MALA("%s: valor no válido «%s» (dispositivo = VVVV:PPPP o teclado; guid de 32 cifras)", clave, v);
            else if (r == 0) MALA("clave desconocida en [jugador.N]: «%s»", clave);
            else jug->fijo = 1;
            continue;
        }
        /* SEC_PERFIL */
        {
            int r = lee_filtro(&perfil->filtro, clave, v), d;
            double f;
            if (r < 0) {
                MALA("%s: valor no válido «%s» (dispositivo = VVVV:PPPP o teclado; guid de 32 cifras)", clave, v);
                continue;
            }
            if (r > 0) {
                if (perfil->filtro.teclado && perfil->tipo == TIPO_CUALQUIERA) perfil->tipo = TIPO_TECLADO;
                continue;
            }
            if (igual_ci(clave, "tipo")) {
                if (igual_ci(v, "gamepad")) perfil->tipo = TIPO_GAMEPAD;
                else if (igual_ci(v, "joystick")) perfil->tipo = TIPO_JOYSTICK;
                else if (igual_ci(v, "teclado")) perfil->tipo = TIPO_TECLADO, perfil->filtro.teclado = 1;
                else MALA("tipo = gamepad | joystick | teclado, no «%s»", v);
                continue;
            }
            if (igual_ci(clave, "jugador")) {
                int n = atoi(v);
                if (n < 1 || n > 4 || v[1]) MALA("jugador = 1…4, no «%s»", v);
                else perfil->jugador = n;
                continue;
            }
            if (igual_ci(clave, "socd")) {
                sin_acentos(v);
                if (igual_ci(v, "neutro")) perfil->socd = 0;
                else if (igual_ci(v, "ultimo") || igual_ci(v, "ultima")) perfil->socd = 1;
                else MALA("socd = neutro | ultimo, no «%s»", v);
                continue;
            }
            if (igual_ci(clave, "puerta")) {
                sin_acentos(v);
                if (igual_ci(v, "octogono")) perfil->octogono = 1;
                else if (igual_ci(v, "circulo")) perfil->octogono = 0;
                else MALA("puerta = octogono | circulo, no «%s»", v);
                continue;
            }
            {
                static const char* const ajustes[] = {"zona_muerta", "saturacion", "c.zona_muerta", "c.saturacion",
                                                      "gatillo.click", "umbral"};
                double* dst[] = {&perfil->zona_muerta, &perfil->saturacion, &perfil->c_zona_muerta,
                                 &perfil->c_saturacion, &perfil->gatillo_click, &perfil->umbral};
                int k;
                for (k = 0; k < 6 && !igual_ci(clave, ajustes[k]); k++) {}
                if (k < 6) {
                    if (!fraccion(v, &f)) MALA("%s: «%s» no es un porcentaje (5%% o 0,05)", clave, v);
                    else *dst[k] = f;
                    continue;
                }
            }
            for (d = 0; d < D_NUM && !igual_ci(clave, mandos_destino_nombre[d]); d++) {}
            if (d == D_NUM) {
                MALA("destino desconocido «%s» (A B X Y Z L R START, stick, stick.arriba…, c, c.arriba…, "
                     "cruceta.arriba…, L.analogico, R.analogico)", clave);
                continue;
            }
            perfil->nasig[d] = 0;
            {
                char t[256], *a, *sig;
                copia(t, sizeof t, v);
                for (a = t; a; a = sig) {
                    Entrada e;
                    sig = strchr(a, '|');
                    if (sig) *sig++ = 0;
                    if (mandos_entrada_de_txt(a, &e) != 0) {
                        MALA("%s: entrada desconocida «%s»", clave, recorta(a));
                        continue;
                    }
                    if (!encaja(d, &e)) {
                        char b[48];
                        MALA("%s: «%s» no sirve para ese destino", clave, mandos_entrada_txt(&e, b, sizeof b));
                        continue;
                    }
                    if (perfil->nasig[d] >= MANDOS_MAX_ALT) {
                        MALA("%s: más de %d entradas", clave, MANDOS_MAX_ALT);
                        break;
                    }
                    perfil->asig[d][perfil->nasig[d]++] = e;
                }
            }
        }
    }
#undef MALA
    /* tipo por defecto de un perfil: el de sus entradas */
    for (int i = 0; i < m->nperfiles; i++) {
        Perfil* q = &m->perfiles[i];
        if (q->tipo != TIPO_CUALQUIERA) continue;
        for (int d = 0; d < D_NUM && q->tipo == TIPO_CUALQUIERA; d++)
            for (int k = 0; k < q->nasig[d]; k++) {
                int t = q->asig[d][k].tipo;
                if (t == E_GP_BOTON || t == E_GP_EJE || t == E_GP_GATILLO || t == E_GP_STICK) q->tipo = TIPO_GAMEPAD;
                else if (t == E_JS_BOTON || t == E_JS_HAT || t == E_JS_EJE || t == E_JS_EJE_ENTERO || t == E_JS_STICK)
                    q->tipo = TIPO_JOYSTICK;
                else if (t == E_TECLA) q->tipo = TIPO_TECLADO;
                if (q->tipo != TIPO_CUALQUIERA) break;
            }
    }
    return 0;
}

int mandos_leer(Mandos* m, const char* ruta, void* err) {
    FILE* f;
    char* buf;
    long n;
    int r;

    mandos_defecto(m);
    copia(m->ruta, sizeof m->ruta, ruta);
    f = fopen(ruta, "rb");
    if (!f) return 1;
    if (fseek(f, 0, SEEK_END) != 0 || (n = ftell(f)) < 0 || fseek(f, 0, SEEK_SET) != 0 || n > (1 << 20)) {
        fclose(f);
        return -1;
    }
    buf = malloc((size_t)n + 1);
    if (!buf || fread(buf, 1, (size_t)n, f) != (size_t)n) {
        free(buf);
        fclose(f);
        return -1;
    }
    fclose(f);
    buf[n] = 0;
    m->existe = 1;
    r = mandos_leer_texto(m, ruta, buf, err);
    free(buf);
    return r;
}

const char* mandos_ruta(char* buf, size_t n) {
    const char* e = getenv("SCON4_MANDOS");
    if (e && *e) {
        copia(buf, n, e);
        return buf;
    }
#if defined(_WIN32)
    e = getenv("APPDATA");
    snprintf(buf, n, "%s\\scon4\\mandos.ini", e && *e ? e : ".");
#elif defined(__vita__)
    snprintf(buf, n, "ux0:data/scon4/mandos.ini");
#else
    e = getenv("XDG_CONFIG_HOME");
    if (e && *e) snprintf(buf, n, "%s/scon4/mandos.ini", e);
    else snprintf(buf, n, "%s/.config/scon4/mandos.ini", getenv("HOME") ? getenv("HOME") : ".");
#endif
    return buf;
}

/* ------------------------------------------------------------------ perfiles ---- */
int mandos_filtro_casa(const Filtro* f, const Identidad* id) {
    if (f->teclado) return id->tipo == TIPO_TECLADO;
    if (id->tipo == TIPO_TECLADO) return 0;
    if (f->tiene_vidpid && (f->vid != id->vid || f->pid != id->pid)) return 0;
    if (f->guid[0] && !igual_ci(f->guid, id->guid)) return 0;
    if (f->serie[0] && strcmp(f->serie, id->serie) != 0) return 0;
    if (f->nombre[0] && !contiene_ci(id->nombre, f->nombre)) return 0;
    return f->tiene_vidpid || f->guid[0] || f->serie[0] || f->nombre[0];
}

static int filtro_vacio(const Filtro* f) {
    return !f->tiene_vidpid && !f->guid[0] && !f->nombre[0] && !f->serie[0] && !f->teclado;
}

const Perfil* mandos_perfil_de(const Mandos* m, const Identidad* id, int puerto) {
    const Perfil* mejor = NULL;
    int nota = 0;

    if (puerto >= 1 && puerto <= 4 && m->jugador[puerto - 1].perfil[0]) {
        const char* nm = m->jugador[puerto - 1].perfil;
        for (int i = 0; i < m->nperfiles; i++)
            if (!strcmp(m->perfiles[i].nombre, nm)) return &m->perfiles[i];
    }
    for (int i = 0; i < m->nperfiles; i++) {
        const Perfil* p = &m->perfiles[i];
        int n = 0;
        if (p->jugador && p->jugador != puerto) continue;
        if (filtro_vacio(&p->filtro)) {
            if (p->tipo == id->tipo) n = 1; /* perfil genérico de ese tipo */
        } else if (mandos_filtro_casa(&p->filtro, id)) {
            if (p->filtro.guid[0]) n = 6;
            else if (p->filtro.tiene_vidpid || p->filtro.serie[0] || p->filtro.teclado) n = p->jugador ? 5 : 4;
            else n = 3; /* solo nombre */
        }
        if (n > nota) nota = n, mejor = p;
    }
    if (mejor) return mejor;
    if (id->tipo == TIPO_GAMEPAD && mandos_es_deck(id)) return mandos_perfil_deck(); /* RKO (24/11/26 19:29) — T8.27 (C) */
    return mandos_perfil_defecto(id->tipo);
}

/* RKO (24/11/26 19:29) — T8.27 (C): ¿es el mando de la Steam Deck (el real o el «Steam Virtual Gamepad» de Steam Input)? */
int mandos_es_deck(const Identidad* id) {
    if (id->tipo == TIPO_TECLADO) return 0;
    if (id->vid == 0x28de && (id->pid == 0x1205 || id->pid == 0x11ff)) return 1;
    return contiene_ci(id->nombre, "steam deck") || contiene_ci(id->nombre, "steam virtual gamepad");
}

const Perfil* mandos_perfil_deck(void) {
    hacer_defectos();
    return &defecto_deck;
}

/* ------------------------------------------------------------------ evaluación ---- */
static int rango_eje(int reposo, int signo) { return signo > 0 ? 32767 - reposo : reposo + 32768; }

int mandos_entrada_activa(const Entrada* e, const EstadoDisp* s, double umbral, double click) {
    switch (e->tipo) {
    case E_GP_BOTON: return s->gamepad && e->idx < GPB_NUM && s->gp_boton[e->idx];
    case E_GP_EJE: return s->gamepad && (double)s->gp_eje[e->idx] * e->signo > umbral * 32767.0;
    case E_GP_GATILLO: return s->gamepad && (double)s->gp_eje[e->idx] > click * 32767.0;
    case E_JS_BOTON: return e->idx < 64 && s->js_boton[e->idx];
    case E_JS_HAT: return e->idx < 8 && (s->js_hat[e->idx] & e->idx2) != 0;
    case E_JS_EJE:
    case E_JS_EJE_ENTERO: {
        int sg = e->tipo == E_JS_EJE ? e->signo : 1, r = s->js_reposo[e->idx & 15], d = s->js_eje[e->idx & 15] - r;
        int rg = rango_eje(r, sg);
        return rg > 0 && (double)d * sg > umbral * rg;
    }
    case E_TECLA: return s->teclas && e->tecla >= 0 && e->tecla < s->nteclas && s->teclas[e->tecla];
    default: return 0;
    }
}

static int suprimida(const Entrada* e, const Entrada* sup, int n) {
    for (int i = 0; i < n; i++)
        if (misma_entrada(e, &sup[i])) return 1;
    return 0;
}

uint32_t mandos_atajos(const Mandos* m, const EstadoDisp* s, Entrada* sup, int* nsup, int max) {
    uint32_t act = 0;
    int n = 0;
    for (int a = 0; a < A_NUM; a++)
        for (int k = 0; k < m->natajos[a]; k++) {
            const Atajo* at = &m->atajos[a][k];
            if (at->toque || at->en_pausa) continue; /* mandos_toques, mandos_atajos_en_pausa */
            if (at->mod.tipo != E_NADA) {
                if (!mandos_entrada_activa(&at->mod, s, 0.5, 0.5)) continue;
                if (sup && n < max && !suprimida(&at->e, sup, n)) sup[n++] = at->e;
            }
            if (mandos_entrada_activa(&at->e, s, 0.5, 0.5)) act |= 1u << a;
        }
    if (nsup) *nsup = n;
    return act;
}

/* RKO (23/10/26 16:21) — T7.4: ¿hay pulsado algún botón que no sea e? (un toque con otro botón a la vez no cuenta) */
static int otro_boton(const Entrada* e, const EstadoDisp* s) {
    if (s->gamepad)
        for (int b = 0; b < GPB_NUM; b++)
            if (s->gp_boton[b] && !(e->tipo == E_GP_BOTON && e->idx == b)) return 1;
    if (!s->gamepad)
        for (int b = 0; b < s->nbotones; b++)
            if (s->js_boton[b] && !(e->tipo == E_JS_BOTON && e->idx == b)) return 1;
    return 0;
}

uint32_t mandos_toques(const Mandos* m, const EstadoDisp* s, uint32_t act, EstadoToques* t) {
    uint32_t r = 0, combinados = 0;
    for (int a = 0; a < A_NUM; a++)
        for (int k = 0; k < m->natajos[a]; k++) {
            const Atajo* at = &m->atajos[a][k];
            if (!at->toque) continue;
            combinados = 0;
            for (int b = 0; b < A_NUM; b++) /* atajos activos con esta entrada de modificador */
                for (int j = 0; j < m->natajos[b]; j++)
                    if (!m->atajos[b][j].toque && misma_entrada(&m->atajos[b][j].mod, &at->e)) combinados |= 1u << b;
            if (mandos_entrada_activa(&at->e, s, 0.5, 0.5)) {
                if (!t->abajo[a][k]) t->abajo[a][k] = 1, t->roto[a][k] = 0;
                if ((act & combinados) || otro_boton(&at->e, s)) t->roto[a][k] = 1;
            } else if (t->abajo[a][k]) {
                if (!t->roto[a][k]) r |= 1u << a;
                t->abajo[a][k] = 0;
            }
        }
    return r;
}

uint32_t mandos_atajos_en_pausa(const Mandos* m, const EstadoDisp* s, Entrada* pulsadas, int* npulsadas, int max) {
    uint32_t act = 0;
    int n = 0;
    for (int a = 0; a < A_NUM; a++)
        for (int k = 0; k < m->natajos[a]; k++) {
            const Atajo* at = &m->atajos[a][k];
            if (!at->en_pausa || !mandos_entrada_activa(&at->e, s, 0.5, 0.5)) continue;
            act |= 1u << a;
            if (pulsadas && n < max && !suprimida(&at->e, pulsadas, n)) pulsadas[n++] = at->e;
        }
    if (npulsadas) *npulsadas = n;
    return act;
}

int mandos_start_en_atajo(const Mandos* m, const Perfil* p) {
    if (!p) return 0;
    for (int a = 0; a < A_NUM; a++)
        for (int k = 0; k < m->natajos[a] && a != A_SALIR; k++) /* RKO (24/11/26 19:28) — T8.27 (A): «salir» se mantiene 2 s: sin la espera de START (acorde) */
            if (m->atajos[a][k].mod.tipo != E_NADA)
                for (int j = 0; j < p->nasig[D_START]; j++)
                    if (misma_entrada(&m->atajos[a][k].e, &p->asig[D_START][j])) return 1;
    return 0;
}

static int digital(const Perfil* p, int d, const EstadoDisp* s, const Entrada* sup, int nsup) {
    for (int k = 0; k < p->nasig[d]; k++)
        if (!suprimida(&p->asig[d][k], sup, nsup) && mandos_entrada_activa(&p->asig[d][k], s, p->umbral, p->gatillo_click))
            return 1;
    return 0;
}

static double norma(int v) {
    double x = v / 32767.0;
    return x > 1.0 ? 1.0 : x < -1.0 ? -1.0 : x;
}

/* stick entero (D_STICK o D_C): el de mayor módulo de sus entradas */
static void analogico(const Perfil* p, int d, const EstadoDisp* s, double* ox, double* oy) {
    double best = -1.0;
    *ox = *oy = 0.0;
    for (int k = 0; k < p->nasig[d]; k++) {
        const Entrada* e = &p->asig[d][k];
        double x, y, r;
        if (e->tipo == E_GP_STICK) {
            if (!s->gamepad) continue;
            x = norma(s->gp_eje[e->idx ? GPE_DER_X : GPE_IZQ_X]);
            y = -norma(s->gp_eje[e->idx ? GPE_DER_Y : GPE_IZQ_Y]);
        } else if (e->tipo == E_JS_STICK) {
            x = norma(s->js_eje[e->idx & 15] - s->js_reposo[e->idx & 15]);
            y = -norma(s->js_eje[e->idx2 & 15] - s->js_reposo[e->idx2 & 15]);
            if (e->signo & 1) x = -x;
            if (e->signo & 2) y = -y;
        } else {
            continue;
        }
        r = x * x + y * y;
        if (r > best) best = r, *ox = x, *oy = y;
    }
}

static int gatillo(const Perfil* p, int d, const EstadoDisp* s) {
    int best = 0;
    for (int k = 0; k < p->nasig[d]; k++) {
        const Entrada* e = &p->asig[d][k];
        long v = 0;
        if (e->tipo == E_GP_GATILLO) {
            if (s->gamepad) v = (long)s->gp_eje[e->idx] * 255 / 32767;
        } else if (e->tipo == E_JS_EJE || e->tipo == E_JS_EJE_ENTERO) {
            int sg = e->tipo == E_JS_EJE ? e->signo : 1, r = s->js_reposo[e->idx & 15];
            int rg = rango_eje(r, sg);
            if (rg > 0) v = (long)(s->js_eje[e->idx & 15] - r) * sg * 255 / rg;
        }
        if (v > 255) v = 255;
        if (v > best) best = (int)v;
    }
    return best;
}

void mandos_evaluar(const Mandos* m, const Perfil* p, const EstadoDisp* s, EstadoPerfil* ep, const Entrada* sup, int nsup,
                    GcPad* out) {
    static const uint16_t bit[8] = {GC_A, GC_B, GC_X, GC_Y, GC_Z, GC_L, GC_R, GC_START};
    int ultima = p->socd >= 0 ? p->socd : m->socd_ultimo;
    int octo = p->octogono >= 0 ? p->octogono : m->octogono;
    GcAjusteStick st = {p->zona_muerta, p->saturacion, GC_RADIO_STICK, octo};
    GcAjusteStick cs = {p->c_zona_muerta, p->c_saturacion, GC_RADIO_C, octo};
    int l, r, u, d, h, v;

    gc_reposo(out, 1);
    for (int i = 0; i < 8; i++)
        if (digital(p, D_A + i, s, sup, nsup)) out->boton |= bit[i];
    /* cruceta de GameCube */
    l = digital(p, D_CRUCETA_IZQUIERDA, s, sup, nsup), r = digital(p, D_CRUCETA_DERECHA, s, sup, nsup);
    u = digital(p, D_CRUCETA_ARRIBA, s, sup, nsup), d = digital(p, D_CRUCETA_ABAJO, s, sup, nsup);
    h = gc_socd(&ep->cru_h, l, r, ultima), v = gc_socd(&ep->cru_v, d, u, ultima);
    out->boton |= (uint16_t)((h < 0 ? GC_IZQUIERDA : h > 0 ? GC_DERECHA : 0) | (v < 0 ? GC_ABAJO : v > 0 ? GC_ARRIBA : 0));
    /* stick: si hay alguna dirección digital pulsada, manda el vector digital (con SOCD); si no, el analógico */
    l = digital(p, D_STICK_IZQUIERDA, s, sup, nsup), r = digital(p, D_STICK_DERECHA, s, sup, nsup);
    u = digital(p, D_STICK_ARRIBA, s, sup, nsup), d = digital(p, D_STICK_ABAJO, s, sup, nsup);
    h = gc_socd(&ep->stick_h, l, r, ultima), v = gc_socd(&ep->stick_v, d, u, ultima);
    if (l || r || u || d) {
        gc_stick_digital(h, v, &st, &out->sx, &out->sy);
    } else {
        double x, y;
        analogico(p, D_STICK, s, &x, &y);
        gc_stick_analogico(x, y, &st, &out->sx, &out->sy);
    }
    l = digital(p, D_C_IZQUIERDA, s, sup, nsup), r = digital(p, D_C_DERECHA, s, sup, nsup);
    u = digital(p, D_C_ARRIBA, s, sup, nsup), d = digital(p, D_C_ABAJO, s, sup, nsup);
    h = gc_socd(&ep->c_h, l, r, ultima), v = gc_socd(&ep->c_v, d, u, ultima);
    if (l || r || u || d) {
        gc_stick_digital(h, v, &cs, &out->cx, &out->cy);
    } else {
        double x, y;
        analogico(p, D_C, s, &x, &y);
        gc_stick_analogico(x, y, &cs, &out->cx, &out->cy);
    }
    /* gatillos: L/R digitales → analógico a 255, como Dolphin */
    out->tl = (uint8_t)gatillo(p, D_L_ANALOGICO, s);
    out->tr = (uint8_t)gatillo(p, D_R_ANALOGICO, s);
    if (out->boton & GC_L) out->tl = 255;
    if (out->boton & GC_R) out->tr = 255;
}

int mandos_start(const Perfil* p, const EstadoDisp* s) { return digital(p, D_START, s, NULL, 0); }

int mandos_algo_activo(const EstadoDisp* s, double umbral) {
    if (s->gamepad) {
        for (int i = 0; i < GPB_NUM; i++)
            if (s->gp_boton[i]) return 1;
        for (int i = 0; i < GPE_NUM; i++) {
            int v = s->gp_eje[i] < 0 ? -s->gp_eje[i] : s->gp_eje[i];
            if (v > umbral * 32767.0) return 1;
        }
    }
    for (int i = 0; i < s->nbotones && i < 64; i++)
        if (s->js_boton[i]) return 1;
    for (int i = 0; i < s->nhats && i < 8; i++)
        if (s->js_hat[i]) return 1;
    for (int i = 0; i < s->nejes && i < 16; i++) {
        int d = s->js_eje[i] - s->js_reposo[i];
        if (d < 0) d = -d;
        if (d > umbral * 32767.0) return 1;
    }
    for (int i = 0; s->teclas && i < s->nteclas; i++)
        if (s->teclas[i]) return 1;
    return 0;
}

/* ------------------------------------------------------------------ teclas ---- */
static int resolver(Entrada* e, int (*codigo)(const char*), const char* donde) {
    char t[sizeof e->nombre];
    if (e->tipo != E_TECLA) return 0;
    copia(t, sizeof t, e->nombre);
    for (char* p = t; *p; p++)
        if (*p == '_') *p = ' ';
    e->tecla = (int16_t)codigo(t);
    if (e->tecla < 0) {
        fprintf(stderr, "scon4: mandos.ini: %s: tecla desconocida «%s» (nombres de SDL_GetScancodeName)\n", donde, e->nombre);
        return 1;
    }
    return 0;
}

static int resolver_perfil(Perfil* p, int (*codigo)(const char*)) {
    int malas = 0;
    for (int d = 0; d < D_NUM; d++)
        for (int k = 0; k < p->nasig[d]; k++) malas += resolver(&p->asig[d][k], codigo, p->nombre);
    return malas;
}

int mandos_resolver_teclas(Mandos* m, int (*codigo)(const char* nombre)) {
    int malas = 0;
    hacer_defectos();
    malas += resolver_perfil(&defecto_teclado, codigo);
    for (int i = 0; i < m->nperfiles; i++) malas += resolver_perfil(&m->perfiles[i], codigo);
    for (int a = 0; a < A_NUM; a++)
        for (int k = 0; k < m->natajos[a]; k++) {
            malas += resolver(&m->atajos[a][k].mod, codigo, "atajos");
            malas += resolver(&m->atajos[a][k].e, codigo, "atajos");
        }
    return malas;
}

/* ------------------------------------------------------------------ escritura ---- */
static size_t anade(char* buf, size_t n, size_t pos, const char* fmt, const char* a, const char* b) {
    int k = snprintf(pos < n ? buf + pos : NULL, pos < n ? n - pos : 0, fmt, a, b);
    return pos + (k > 0 ? (size_t)k : 0);
}

static void pct(char* b, size_t n, double f) {
    int x = (int)(f * 1000.0 + 0.5); /* décimas de punto */
    if (x % 10) snprintf(b, n, "%d,%d%%", x / 10, x % 10);
    else snprintf(b, n, "%d%%", x / 10);
}

size_t mandos_perfil_txt(const Perfil* p, char* buf, size_t n) {
    size_t pos = 0;
    char t[64], u[64];
    static const char* const tipos[] = {"", "gamepad", "joystick", "teclado"};

    if (n) buf[0] = 0;
    if (p->filtro.teclado) pos = anade(buf, n, pos, "dispositivo = teclado%s%s\n", "", "");
    else if (p->filtro.tiene_vidpid) {
        snprintf(t, sizeof t, "%04x:%04x", p->filtro.vid, p->filtro.pid);
        pos = anade(buf, n, pos, "dispositivo = %s%s\n", t, "");
    }
    if (p->filtro.guid[0]) pos = anade(buf, n, pos, "guid = %s%s\n", p->filtro.guid, "");
    if (p->filtro.serie[0]) pos = anade(buf, n, pos, "serie = %s%s\n", p->filtro.serie, "");
    if (p->filtro.nombre[0]) pos = anade(buf, n, pos, "nombre = %s%s\n", p->filtro.nombre, "");
    if (p->tipo > 0 && p->tipo < 4) pos = anade(buf, n, pos, "tipo = %s%s\n", tipos[p->tipo], "");
    if (p->jugador) {
        snprintf(t, sizeof t, "%d", p->jugador);
        pos = anade(buf, n, pos, "jugador = %s%s\n", t, "");
    }
    for (int d = 0; d < D_NUM; d++) {
        char linea[256];
        size_t l = 0;
        if (!p->nasig[d]) continue;
        linea[0] = 0;
        for (int k = 0; k < p->nasig[d]; k++)
            l += (size_t)snprintf(linea + l, l < sizeof linea ? sizeof linea - l : 0, "%s%s", k ? " | " : "",
                                  mandos_entrada_txt(&p->asig[d][k], u, sizeof u));
        pos = anade(buf, n, pos, "%s = %s\n", mandos_destino_nombre[d], linea);
    }
    pct(t, sizeof t, p->zona_muerta), pos = anade(buf, n, pos, "zona_muerta = %s%s\n", t, "");
    pct(t, sizeof t, p->saturacion), pos = anade(buf, n, pos, "saturacion = %s%s\n", t, "");
    pct(t, sizeof t, p->c_zona_muerta), pos = anade(buf, n, pos, "c.zona_muerta = %s%s\n", t, "");
    pct(t, sizeof t, p->c_saturacion), pos = anade(buf, n, pos, "c.saturacion = %s%s\n", t, "");
    pct(t, sizeof t, p->gatillo_click), pos = anade(buf, n, pos, "gatillo.click = %s%s\n", t, "");
    pct(t, sizeof t, p->umbral), pos = anade(buf, n, pos, "umbral = %s%s\n", t, "");
    if (p->socd >= 0) pos = anade(buf, n, pos, "socd = %s%s\n", p->socd ? "ultimo" : "neutro", "");
    if (p->octogono >= 0) pos = anade(buf, n, pos, "puerta = %s%s\n", p->octogono ? "octogono" : "circulo", "");
    return pos;
}

/* línea i (sin el \n) de un texto partido en líneas */
typedef struct Lineas {
    char** l;
    int n;
} Lineas;

static int partir(char* texto, Lineas* L) {
    int cap = 64;
    L->n = 0;
    L->l = malloc(sizeof(char*) * (size_t)cap);
    if (!L->l) return -1;
    for (char* p = texto; *p;) {
        char* e = strchr(p, '\n');
        if (L->n == cap) {
            char** q = realloc(L->l, sizeof(char*) * (size_t)(cap *= 2));
            if (!q) return -1;
            L->l = q;
        }
        L->l[L->n++] = p;
        if (!e) break;
        *e = 0;
        p = e + 1;
    }
    return 0;
}

static int es_blanca_o_comentario(const char* s) {
    while (*s == ' ' || *s == '\t' || *s == '\r') s++;
    return *s == 0 || *s == '#';
}

int mandos_reescribir_seccion(const char* ruta, const char* cabecera, const char* cuerpo) {
    char nombre_c[128], nombre_l[128], tmp[1100];
    int sec_c = seccion_de(cabecera, nombre_c, sizeof nombre_c);
    char* texto = NULL;
    long n = 0;
    FILE* f = fopen(ruta, "rb");
    Lineas L = {NULL, 0};
    int ini = -1, fin = -1, ok, termina_nl = 0;

    if (sec_c == SEC_NADA || sec_c == SEC_DESCONOCIDA) return -1;
    if (f) {
        if (fseek(f, 0, SEEK_END) != 0 || (n = ftell(f)) < 0 || fseek(f, 0, SEEK_SET) != 0) n = -1;
        texto = n >= 0 ? malloc((size_t)n + 1) : NULL;
        if (!texto || fread(texto, 1, (size_t)n, f) != (size_t)n) {
            fclose(f);
            free(texto);
            return -1;
        }
        fclose(f);
        texto[n] = 0;
        termina_nl = n > 0 && texto[n - 1] == '\n';
        if (partir(texto, &L) != 0) {
            free(texto);
            return -1;
        }
        for (int i = 0; i < L.n; i++) {
            char c[1024];
            copia(c, sizeof c, L.l[i]);
            quita_comentario(c);
            if (*recorta(c) != '[') continue;
            if (ini >= 0) {
                fin = i;
                break;
            }
            if (seccion_de(c, nombre_l, sizeof nombre_l) == sec_c && !strcmp(nombre_l, nombre_c)) ini = i;
        }
        if (ini >= 0 && fin < 0) fin = L.n;
        /* los comentarios y líneas en blanco del final de la sección vieja se quedan (suelen ser de la siguiente) */
        if (ini >= 0)
            while (fin - 1 > ini && es_blanca_o_comentario(L.l[fin - 1])) fin--;
    }
    snprintf(tmp, sizeof tmp, "%s.tmp", ruta);
    f = fopen(tmp, "wb");
    if (!f) {
        free(L.l);
        free(texto);
        return -1;
    }
    if (!texto)
        fputs("# mandos.ini del port de SCON4 (GNT4): controles del mando. Formato y ejemplos en docs/f7/mando-uso.md.\n"
              "# El asistente (scon4-mando asignar) reescribe solo la sección que asigna; el resto se conserva.\n",
              f);
    for (int i = 0; i < L.n; i++) {
        if (i == ini) {
            /* RKO (12/11/26 20:30) — T7.21b (sesión con el usuario): el comentario de la cabecera vieja («[perfil "8BitDo XInput"]   # T7.4: …»)
             * se conserva si la nueva no trae uno; antes el asistente lo borraba */
            char c[1024];
            const char* com;
            copia(c, sizeof c, L.l[ini]);
            quita_comentario(c);
            com = L.l[ini] + strlen(c);
            if (*com == '#' && !strchr(cabecera, '#')) fprintf(f, "%s   %s\n%s", cabecera, com, cuerpo);
            else fprintf(f, "%s\n%s", cabecera, cuerpo);
            if (*cuerpo && cuerpo[strlen(cuerpo) - 1] != '\n') fputc('\n', f);
            i = fin - 1;
            continue;
        }
        fputs(L.l[i], f);
        if (i + 1 < L.n || termina_nl) fputc('\n', f);
    }
    if (ini < 0) { /* sección nueva al final, tras una línea en blanco */
        if (L.n && !termina_nl) fputc('\n', f);
        fprintf(f, "\n%s\n%s", cabecera, cuerpo);
        if (*cuerpo && cuerpo[strlen(cuerpo) - 1] != '\n') fputc('\n', f);
    }
#if defined(__vita__)
    /* RKO (10/12/26 07:59) — T9.16b (B): en la Vita fflush no llega al almacenamiento (fsync de newlib = sceIoSyncByFd) y sceIoRename NO pisa un destino que
     * existe (lo de entreno_opciones.cpp en T9.16a, R2): fsync aquí y el remove de abajo, como en Windows */
    ok = fflush(f) == 0 && fsync(fileno(f)) == 0;
    ok = (fclose(f) == 0) && ok;
#else
    ok = fclose(f) == 0;
#endif
    free(L.l);
    free(texto);
#if defined(_WIN32) || defined(__vita__)
    if (ok) remove(ruta); /* en Windows, rename no pisa un fichero que ya existe (T9.16b: en la Vita tampoco) */
#endif
    if (!ok || rename(tmp, ruta) != 0) {
        remove(tmp);
        return -1;
    }
    return 0;
}
