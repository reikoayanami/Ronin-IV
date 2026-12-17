/* RKO (22/10/26 20:24) — T7.3: la fuente «vivo» con SDL3 del sistema (entrada_sdl.h; ADR 006, puntos 9-14).
 *
 * Una vez por frame lógico (en el gancho de HSD_PadRenewMasterStatus, en la pila del host): limitador a 59,94 Hz (sin
 * ventana), SDL_PumpEvents + SDL_UpdateJoysticks (entrada_sdl_bombear), altas y bajas de dispositivos, estado de cada
 * uno, atajos del port, «el primero que pulse START», pausa del port, el perfil de cada puerto → GcPad, vibración y la
 * fila. Los eventos de joystick y gamepad de SDL están apagados (SDL_SetJoystickEventsEnabled(false),
 * SDL_HINT_AUTO_UPDATE_JOYSTICKS=0): el estado solo cambia en SDL_UpdateJoysticks, que se llama aquí y en ningún otro
 * sitio. SDL_PumpEvents hace falta por las altas en caliente (T7.4); sin ventana, la cola se vacía al bombear.
 *
 * Puertos: [jugador.N] dispositivo = … los fija; el resto, el primero que pulse START (el START con el que se une no
 * llega al juego). El puerto 1 va siempre conectado (como PADRead), con mando o en reposo. Un mando que se desconecta deja
 * su puerto conectado y en reposo (lo que ve el juego no cambia) y pausa el port con un aviso hasta que vuelve (o hasta
 * el atajo de pausa: toque de Back desde T7.4). Teclado: solo si hay una ventana de SDL (sin ventana, SDL no da teclas). */
#include "entrada_sdl.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "guion.h"

/* los números de mandos.h son los de SDL3 */
_Static_assert((int)SDL_GAMEPAD_BUTTON_SOUTH == GPB_SUR && (int)SDL_GAMEPAD_BUTTON_EAST == GPB_ESTE &&
                   (int)SDL_GAMEPAD_BUTTON_WEST == GPB_OESTE && (int)SDL_GAMEPAD_BUTTON_NORTH == GPB_NORTE &&
                   (int)SDL_GAMEPAD_BUTTON_BACK == GPB_BACK && (int)SDL_GAMEPAD_BUTTON_START == GPB_START &&
                   (int)SDL_GAMEPAD_BUTTON_LEFT_SHOULDER == GPB_LB && (int)SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER == GPB_RB &&
                   (int)SDL_GAMEPAD_BUTTON_DPAD_UP == GPB_CRUCETA_ARRIBA && (int)SDL_GAMEPAD_BUTTON_DPAD_RIGHT == GPB_CRUCETA_DERECHA &&
                   (int)SDL_GAMEPAD_BUTTON_MISC1 == GPB_MISC1 && (int)SDL_GAMEPAD_BUTTON_RIGHT_PADDLE1 == GPB_PALA1 &&
                   (int)SDL_GAMEPAD_BUTTON_LEFT_PADDLE2 == GPB_PALA4 && (int)SDL_GAMEPAD_BUTTON_MISC6 == GPB_MISC6 &&
                   (int)SDL_GAMEPAD_BUTTON_COUNT == GPB_NUM,
               "mandos.h: GPB_* tiene que seguir a SDL_GamepadButton");
_Static_assert((int)SDL_GAMEPAD_AXIS_LEFTX == GPE_IZQ_X && (int)SDL_GAMEPAD_AXIS_RIGHTY == GPE_DER_Y &&
                   (int)SDL_GAMEPAD_AXIS_LEFT_TRIGGER == GPE_LT && (int)SDL_GAMEPAD_AXIS_COUNT == GPE_NUM,
               "mandos.h: GPE_* tiene que seguir a SDL_GamepadAxis");
_Static_assert(SDL_HAT_UP == 1 && SDL_HAT_RIGHT == 2 && SDL_HAT_DOWN == 4 && SDL_HAT_LEFT == 8, "hats de SDL");
_Static_assert(sizeof(bool) == 1, "SDL_GetKeyboardState devuelve bool[]: se lee como uint8_t[]");

#define MAX_DISP 16
#define VIRTUAL_VID 0x5343u /* «SC» */
#define PERIODO_NS 16683333ULL /* 1001/60000 s; la fracción (1/3 ns por frame) va aparte */

typedef struct Disp {
    int usado;
    SDL_JoystickID id; /* 0 = el teclado */
    SDL_Joystick* js;
    SDL_Gamepad* gp;
    Identidad ident;
    const Perfil* perfil;
    int puerto;        /* 1-4; 0 = sin puerto */
    int start_prev;
    int tragar_start;  /* se unió con START (o START fue parte de un atajo): no llega al juego hasta soltarlo */
    int start_espera;  /* T7.4: frames que lleva retenido un START nuevo (E.m.acorde) */
    int start_dado;    /* T7.4: este START ya llegó al juego */
    Entrada trag[8];   /* T7.4: entradas de atajos «en_pausa:» usadas en la pausa: no llegan al juego hasta soltarlas */
    int ntrag;
    uint32_t atajos;   /* atajos activos en este frame */
    Entrada sup[16];   /* entradas que no van al juego (compañeras del modificador pulsado) */
    int nsup;
    EstadoPerfil ep;
    EstadoToques toq;  /* T7.4: atajos «toque:» (pausa = toque de Back) */
    EstadoDisp est;
    int vibrando, vib_frames;
    int asistente;     /* RKO (12/11/26 18:39) — T7.21b (B): 1 = lo tiene el asistente de asignar; 2 = lo ha soltado: tragado hasta soltarlo todo */
    uint64_t salir_t0; /* RKO (24/11/26 19:29) — T8.27 (A): SDL_GetTicks() + 1 desde que «salir» (Back+Start) está pulsado en este mando; 0 = no */
    int salir_dado;    /* T8.27 (A): ya lleva SALIR_MS: el atajo cuenta (un flanco) hasta soltarlo */
} Disp;

typedef struct Puerto {
    int disp;          /* índice en E.d o -1 */
    int conectado;     /* err = 0 en la fila */
    int esperando;     /* su mando se fue: conectado en reposo hasta que vuelva */
    Identidad ultimo;
} Puerto;

static struct {
    int listo;
    EntradaConfig cfg;
    Mandos m;
    Disp d[MAX_DISP];
    Puerto p[4];
    uint32_t atajos_prev;
    int pausa_pendiente; /* 1 = atajo o avance; 2 = desconexión */
    uint32_t esperan_pausa; /* T7.3 (rev-entrada): puertos cuya desconexión tiene el port en pausa (bit k = puerto k+1) */
    int pausado;
    uint32_t avisados;
    int video;
    int anclado;
    uint64_t ancla, nfr;
    Guion virt;
    int nvirt;
    SDL_Joystick* vjs[4];
    int salir_reanuda; /* RKO (24/11/26 19:29) — T8.27 (A): la pausa la puso «salir»: si la pregunta se cierra sin salir, el juego sigue */
    /* RKO (12/12/26 14:29) — T10.10 (sesión con el usuario): SCON4_MANDO_SOLO=N (--mando-solo N): este proceso solo usa el N-ésimo mando conectado (en el orden de SDL) y no ve
     * los demás, ni en el menú. Para probar la red con dos ventanas en el mismo PC, cada una con su mando, como dos PC. 0 = todos */
    int solo;
    SDL_JoystickID solo_id; /* el elegido, fijo mientras siga conectado */
} E;

/* RKO (24/10/26 21:13) — T7.11 (V2): el visor 2D registrado (entrada_sdl_registrar_visor); NULL = sin visor, como antes */
/* RKO (11/11/26 19:48) — T7.21a (B): varios oyentes (el visor 2D y la capa de interfaz de la ventana del juego), en orden de registro */
#define MAX_OYENTES 4
static const EntradaSdlVisor* oyentes[MAX_OYENTES];
static uint32_t oyentes_suyos[MAX_OYENTES]; /* los atajos (1 << A_*) que atiende cada uno */
static int noyentes;
void entrada_sdl_registrar_oyente(const EntradaSdlVisor* v, uint32_t suyos) {
    if (!v) {
        noyentes = 0;
        return;
    }
    for (int i = 0; i < noyentes; i++)
        if (oyentes[i] == v) return;
    if (noyentes < MAX_OYENTES) oyentes[noyentes] = v, oyentes_suyos[noyentes++] = suyos;
}
void entrada_sdl_registrar_visor(const EntradaSdlVisor* v) {
    entrada_sdl_registrar_oyente(v, (1u << A_VISOR) | (1u << A_DATOS) | (1u << A_ENTRADA) | (1u << A_VOLCADO));
}

/* RKO (24/10/26 21:18) — T7.11 (V2): SCON4_MANDO_ATAJOS="F:acción,…" (SOLO PRUEBAS, como SCON4_MANDO_VIRTUAL): atajos que «se
 * pulsan solos» en el frame F (el de entrada_sdl_fila), con los nombres de [atajos] (pausa, avance, visor, datos, entrada…).
 * Una «pausa» del frame entra como flanco del frame (si no hay ya una pausa pendiente); lo demás del mismo frame, una acción por
 * vuelta del bucle de la pausa. Así se prueba con un mando virtual que pausar y avanzar con el visor no cambia el juego (el toque
 * de Back en sí lo prueba entrada_sdl_toque). Sin la variable, nada cambia.
 * RKO (11/11/26 19:48) — T7.21a (B): + «nada»: no pulsa ningún atajo; gasta una vuelta del bucle de la pausa (los oyentes repintan una
 * vez más), para probar pausas de varias vueltas: «100:pausa,100:nada,100:nada,100:pausa». Fuera de la pausa no se consume. */
#define AG_NADA 31 /* bit que no es de ningún atajo (A_NUM < 31) */
/* RKO (12/11/26 18:44) — T7.21b (A): + la navegación del menú de entrenamiento, una por vuelta de la pausa: «m.arriba», «m.abajo», «m.izq»,
 * «m.der», «m.aceptar», «m.volver», «m.ant», «m.sig» (ENTRADA_SDL_NAV_*; abrirlo y cerrarlo, con «menu» y «asignar»). */
#define AG_NAV 32 /* a = AG_NAV + k: el bit k de ENTRADA_SDL_NAV_* */
static const char* const ag_nav_nombre[8] = {"m.arriba", "m.abajo", "m.izq", "m.der", "m.aceptar", "m.volver", "m.ant", "m.sig"};
static uint32_t ag_nav; /* la navegación del guion de esta vuelta (la recoge el menú) */
typedef struct AtajoGuion {
    uint32_t frame;
    int a;
} AtajoGuion;
static AtajoGuion ag[256]; /* T7.21b (A): 256 (antes 64): los guiones del menú son largos */
static int nag, iag, ag_leido;
static const EntradaSdlMenu* menu; /* T7.21b (A): el menú de entrenamiento (bloque «T7.21b (A)» del final) */

static void ag_leer(void) {
    const char* s = getenv("SCON4_MANDO_ATAJOS");
    ag_leido = 1;
    while (s && *s && nag < (int)(sizeof ag / sizeof ag[0])) {
        char* e;
        char nom[16];
        int k = 0, a;
        unsigned long fr = strtoul(s, &e, 10);
        if (e == s || *e != ':') break;
        for (e++; *e && *e != ',' && k < 15;) nom[k++] = *e++;
        nom[k] = 0;
        for (a = 0; a < A_NUM && strcmp(nom, mandos_atajo_nombre[a]); a++) {}
        if (a == A_NUM && !strcmp(nom, "nada")) a = AG_NADA; /* T7.21a (B) */
        for (int k = 0; a == A_NUM && k < 8; k++) /* T7.21b (A) */
            if (!strcmp(nom, ag_nav_nombre[k])) a = AG_NAV + k;
        if (a < A_NUM || a == AG_NADA || a >= AG_NAV) ag[nag].frame = (uint32_t)fr, ag[nag++].a = a;
        else fprintf(stderr, "scon4: SCON4_MANDO_ATAJOS: atajo desconocido «%s»\n", nom);
        s = *e == ',' ? e + 1 : e;
    }
}

/* el siguiente atajo del guion para este frame (solo «pausa» si solo_pausa; T7.21b (A): y «menu» y «asignar» con menú, que pausan),
 * como flanco; 0 si no hay */
static uint32_t ag_flanco(uint32_t frame, int solo_pausa) {
    if (!ag_leido) ag_leer();
    while (iag < nag && ag[iag].frame < frame) iag++;
    if (iag < nag && ag[iag].frame == frame &&
        (!solo_pausa || ag[iag].a == A_PAUSA || ((ag[iag].a == A_MENU || ag[iag].a == A_ASIGNAR || ag[iag].a == A_SALIR /* T8.27 (A) */) && menu))) {
        const int a = ag[iag++].a;
        if (a >= AG_NAV) { /* T7.21b (A): navegación del menú */
            ag_nav |= 1u << (a - AG_NAV);
            return 0;
        }
        return 1u << a;
    }
    return 0;
}

static Mandos tmp_mandos; /* para construir el perfil de los virtuales */
static Perfil perfil_virtual;
static int perfil_virtual_hecho;

#define AVISO(...)                                    \
    do {                                              \
        if (!E.cfg.silencio) fprintf(stderr, __VA_ARGS__); \
    } while (0)

/* ------------------------------------------------------------------ SDL ---- */
int entrada_sdl_sdl(int en_segundo_plano, int solo_virtuales) {
    SDL_SetHint(SDL_HINT_NO_SIGNAL_HANDLERS, "1"); /* scon4-core tiene los suyos (SIGINT/SIGTERM → informe de UNIMPL) */
    SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS, en_segundo_plano ? "1" : "0");
    SDL_SetHint(SDL_HINT_AUTO_UPDATE_JOYSTICKS, "0"); /* el estado solo cambia en nuestro SDL_UpdateJoysticks */
    if (solo_virtuales) SDL_SetHint(SDL_HINT_JOYSTICK_HIDAPI, "0"); /* pruebas: ni un paquete a los mandos reales */
    if (!SDL_InitSubSystem(SDL_INIT_GAMEPAD)) {
        fprintf(stderr, "scon4: SDL_InitSubSystem(SDL_INIT_GAMEPAD): %s\n", SDL_GetError());
        return -1;
    }
    SDL_SetJoystickEventsEnabled(false);
    SDL_SetGamepadEventsEnabled(false);
    return 0;
}

/* RKO (23/10/26 15:55) — T7.4: con SDL 3.4.18, SDL_UpdateJoysticks actualiza los mandos abiertos y nota las bajas, pero
 * las ALTAS en caliente (el monitor de udev) solo se leen en SDL_PumpEvents: el 8BitDo desenchufado y vuelto a enchufar no
 * volvía y el port se quedaba en pausa para siempre (los virtuales de los tests sí aparecen al momento). Medido con un
 * mando de uinput (build/t74/hotplug): sin PumpEvents, 0 altas; con PumpEvents, la alta en < 100 ms, con o sin
 * AUTO_UPDATE y eventos de mando. Con AUTO_UPDATE_JOYSTICKS=0, PumpEvents no toca el estado de los mandos (eso sigue
 * siendo solo de SDL_UpdateJoysticks). Sin ventana nadie lee la cola de eventos: se vacía aquí. */
void entrada_sdl_bombear(void) {
    SDL_PumpEvents();
    if (!SDL_WasInit(SDL_INIT_VIDEO)) SDL_FlushEvents(SDL_EVENT_FIRST, SDL_EVENT_LAST);
    SDL_UpdateJoysticks();
}

void entrada_sdl_identidad(SDL_JoystickID id, SDL_Joystick* js, Identidad* o) {
    const char* s;
    memset(o, 0, sizeof(*o));
    o->vid = SDL_GetJoystickVendorForID(id);
    o->pid = SDL_GetJoystickProductForID(id);
    SDL_GUIDToString(SDL_GetJoystickGUIDForID(id), o->guid, (int)sizeof o->guid);
    s = SDL_GetJoystickNameForID(id);
    snprintf(o->nombre, sizeof o->nombre, "%s", s ? s : "?");
    s = js ? SDL_GetJoystickSerial(js) : NULL;
    snprintf(o->serie, sizeof o->serie, "%s", s ? s : "");
    o->tipo = SDL_IsGamepad(id) ? TIPO_GAMEPAD : TIPO_JOYSTICK;
}

static void reposo(SDL_Joystick* js, EstadoDisp* s) {
    int n = SDL_GetNumJoystickAxes(js);
    for (int a = 0; a < n && a < 16; a++) {
        Sint16 v = 0;
        s->js_reposo[a] = SDL_GetJoystickAxisInitialState(js, a, &v) ? v : 0;
    }
}

void entrada_sdl_estado(SDL_Joystick* js, SDL_Gamepad* gp, EstadoDisp* s) {
    s->gamepad = gp != NULL;
    if (gp) {
        for (int b = 0; b < GPB_NUM; b++) s->gp_boton[b] = SDL_GetGamepadButton(gp, (SDL_GamepadButton)b);
        for (int a = 0; a < GPE_NUM; a++) s->gp_eje[a] = SDL_GetGamepadAxis(gp, (SDL_GamepadAxis)a);
    }
    if (js) {
        s->nbotones = SDL_GetNumJoystickButtons(js);
        s->nejes = SDL_GetNumJoystickAxes(js);
        s->nhats = SDL_GetNumJoystickHats(js);
        if (s->nbotones > 64) s->nbotones = 64;
        if (s->nejes > 16) s->nejes = 16;
        if (s->nhats > 8) s->nhats = 8;
        for (int b = 0; b < s->nbotones; b++) s->js_boton[b] = SDL_GetJoystickButton(js, b);
        for (int h = 0; h < s->nhats; h++) s->js_hat[h] = SDL_GetJoystickHat(js, h);
        for (int a = 0; a < s->nejes; a++) s->js_eje[a] = SDL_GetJoystickAxis(js, a);
    }
}

static int codigo_tecla(const char* nombre) {
    SDL_Scancode sc = SDL_GetScancodeFromName(nombre);
    return sc == SDL_SCANCODE_UNKNOWN ? -1 : (int)sc;
}
void entrada_sdl_resolver_teclas(Mandos* m) { (void)mandos_resolver_teclas(m, codigo_tecla); }

/* ------------------------------------------------------------------ mandos virtuales ---- */
const Perfil* entrada_sdl_perfil_virtual(void) {
    if (!perfil_virtual_hecho) {
        static const char* txt =
            "[perfil \"virtual\"]\n"
            "dispositivo = 5343:0001\n"
            "tipo = gamepad\n"
            "A = sur\nB = oeste\nX = este\nY = norte\nZ = rb\nSTART = start\nL = lt\nR = rt\n"
            "cruceta.arriba = cruceta.arriba\ncruceta.abajo = cruceta.abajo\n"
            "cruceta.izquierda = cruceta.izquierda\ncruceta.derecha = cruceta.derecha\n"
            "stick = izq\nc = der\nL.analogico = lt\nR.analogico = rt\n";
        mandos_defecto(&tmp_mandos);
        mandos_leer_texto(&tmp_mandos, "(perfil virtual)", txt, stderr);
        perfil_virtual = tmp_mandos.perfiles[0];
        perfil_virtual.filtro.tiene_vidpid = 0; /* vale para los cuatro */
        perfil_virtual_hecho = 1;
    }
    return &perfil_virtual;
}

SDL_JoystickID entrada_sdl_virtual_nuevo(int n, SDL_Joystick** js) {
    static char nombres[4][40];
    SDL_VirtualJoystickDesc d;
    SDL_JoystickID id;

    SDL_INIT_INTERFACE(&d);
    d.type = SDL_JOYSTICK_TYPE_GAMEPAD;
    d.vendor_id = VIRTUAL_VID;
    d.product_id = (Uint16)(1 + n);
    d.naxes = SDL_GAMEPAD_AXIS_COUNT;
    d.nbuttons = SDL_GAMEPAD_BUTTON_DPAD_RIGHT + 1; /* el número de botón = SDL_GamepadButton */
    d.button_mask = (1u << d.nbuttons) - 1u;
    d.axis_mask = (1u << SDL_GAMEPAD_AXIS_COUNT) - 1u;
    snprintf(nombres[n & 3], sizeof nombres[0], "scon4 mando virtual %d", n + 1);
    d.name = nombres[n & 3];
    id = SDL_AttachVirtualJoystick(&d);
    if (!id) return 0;
    *js = SDL_OpenJoystick(id);
    if (!*js) return 0;
    SDL_SetJoystickVirtualAxis(*js, SDL_GAMEPAD_AXIS_LEFT_TRIGGER, -32768); /* gatillos en reposo */
    SDL_SetJoystickVirtualAxis(*js, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER, -32768);
    return id;
}

/* valor del gatillo de gamepad (0…32767) → eje en crudo del virtual (SDL lleva −32768…32767 a 0…32767) */
static Sint16 gatillo_crudo(int t) {
    int v = t * 2 - 32768;
    return (Sint16)(v > 32767 ? 32767 : v < -32768 ? -32768 : v);
}

void entrada_sdl_virtual_poner(SDL_Joystick* js, const GcPad* p, const Perfil* perfil) {
    static const struct { uint16_t gc; int b; } bot[] = {
        {GC_A, SDL_GAMEPAD_BUTTON_SOUTH}, {GC_B, SDL_GAMEPAD_BUTTON_WEST}, {GC_X, SDL_GAMEPAD_BUTTON_EAST},
        {GC_Y, SDL_GAMEPAD_BUTTON_NORTH}, {GC_Z, SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER}, {GC_START, SDL_GAMEPAD_BUTTON_START},
        {GC_ARRIBA, SDL_GAMEPAD_BUTTON_DPAD_UP}, {GC_ABAJO, SDL_GAMEPAD_BUTTON_DPAD_DOWN},
        {GC_IZQUIERDA, SDL_GAMEPAD_BUTTON_DPAD_LEFT}, {GC_DERECHA, SDL_GAMEPAD_BUTTON_DPAD_RIGHT},
    };
    int octo = perfil->octogono >= 0 ? perfil->octogono : E.listo ? E.m.octogono : 1;
    GcAjusteStick st = {perfil->zona_muerta, perfil->saturacion, GC_RADIO_STICK, octo};
    GcAjusteStick cs = {perfil->c_zona_muerta, perfil->c_saturacion, GC_RADIO_C, octo};
    int16_t x, y;

    for (int b = 0; b <= SDL_GAMEPAD_BUTTON_DPAD_RIGHT; b++) SDL_SetJoystickVirtualButton(js, b, false);
    for (unsigned i = 0; i < sizeof bot / sizeof bot[0]; i++)
        if (p->boton & bot[i].gc) SDL_SetJoystickVirtualButton(js, bot[i].b, true);
    gc_stick_inverso(p->sx, p->sy, &st, &x, &y);
    SDL_SetJoystickVirtualAxis(js, SDL_GAMEPAD_AXIS_LEFTX, x);
    SDL_SetJoystickVirtualAxis(js, SDL_GAMEPAD_AXIS_LEFTY, y);
    gc_stick_inverso(p->cx, p->cy, &cs, &x, &y);
    SDL_SetJoystickVirtualAxis(js, SDL_GAMEPAD_AXIS_RIGHTX, x);
    SDL_SetJoystickVirtualAxis(js, SDL_GAMEPAD_AXIS_RIGHTY, y);
    SDL_SetJoystickVirtualAxis(js, SDL_GAMEPAD_AXIS_LEFT_TRIGGER,
                               gatillo_crudo(p->boton & GC_L ? 32767 : p->tl * 32767 / 255));
    SDL_SetJoystickVirtualAxis(js, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER,
                               gatillo_crudo(p->boton & GC_R ? 32767 : p->tr * 32767 / 255));
}

static Disp* disp_de_id(SDL_JoystickID id) {
    for (int i = 0; i < MAX_DISP; i++)
        if (E.d[i].usado && E.d[i].id == id && id) return &E.d[i];
    return NULL;
}

static void aplicar_virtual(uint32_t frame) {
    const EntradaFila* f = guion_buscar(&E.virt, frame);
    EntradaFila neutra;
    GcPad pads[4];

    if (!f) {
        memset(&neutra, 0, sizeof neutra);
        f = &neutra;
    }
    gc_de_fila(f, pads);
    for (int i = 0; i < E.nvirt; i++) {
        Disp* d = disp_de_id(SDL_GetJoystickID(E.vjs[i]));
        entrada_sdl_virtual_poner(E.vjs[i], &pads[i], d && d->perfil ? d->perfil : entrada_sdl_perfil_virtual());
    }
}

/* ------------------------------------------------------------------ dispositivos y puertos ---- */
static const Perfil* perfil_para(const Disp* d, int puerto) {
    const Perfil* p = mandos_perfil_de(&E.m, &d->ident, puerto);
    if (d->ident.vid == VIRTUAL_VID && d->ident.pid >= 1 && d->ident.pid <= 4 && p == mandos_perfil_defecto(TIPO_GAMEPAD))
        return entrada_sdl_perfil_virtual();
    return p;
}

static void abrir_gamepad(Disp* d) {
    int quiere = d->id && SDL_IsGamepad(d->id) && d->perfil && d->perfil->tipo != TIPO_JOYSTICK;
    if (quiere && !d->gp) d->gp = SDL_OpenGamepad(d->id);
    if (!quiere && d->gp) SDL_CloseGamepad(d->gp), d->gp = NULL;
    if (!d->gp) memset(d->est.gp_boton, 0, sizeof d->est.gp_boton), memset(d->est.gp_eje, 0, sizeof d->est.gp_eje);
}

static void asignar(int i, int puerto) {
    Disp* d = &E.d[i];
    Puerto* p = &E.p[puerto - 1];

    d->puerto = puerto;
    p->disp = i, p->conectado = 1, p->esperando = 0;
    d->perfil = perfil_para(d, puerto);
    abrir_gamepad(d);
    memset(&d->ep, 0, sizeof d->ep);
    AVISO("scon4: jugador %d: «%s» (perfil «%s»)\n", puerto, d->ident.nombre, d->perfil ? d->perfil->nombre : "ninguno");
}

static int misma_identidad(const Identidad* a, const Identidad* b) {
    return a->tipo == b->tipo && a->vid == b->vid && a->pid == b->pid && !strcmp(a->guid, b->guid) &&
           !strcmp(a->serie, b->serie);
}

/* RKO (22/10/26 21:10) — T7.3 (rev-entrada): ¿sigue esperando a su mando alguno de los puertos de `mascara`? La pausa por
 * desconexión sigue sola cuando vuelven los mandos que la causaron (E.esperan_pausa), no cuando vuelven TODOS: un puerto
 * que se quedó esperando antes (atajo de pausa, «sigue sin él») no debe dejar la pausa siguiente sin salida automática. */
static int esperando_de(uint32_t mascara) {
    for (int k = 0; k < 4; k++)
        if ((mascara & (1u << k)) && E.p[k].esperando) return 1;
    return 0;
}

static void colocar(int i) {
    Disp* d = &E.d[i];
    int k;

    for (k = 0; k < 4; k++) /* puerto fijo ([jugador.N]) */
        if (E.m.jugador[k].fijo && E.p[k].disp < 0 && mandos_filtro_casa(&E.m.jugador[k].filtro, &d->ident)) {
            asignar(i, k + 1);
            return;
        }
    for (k = 0; k < 4; k++) /* vuelve el que se fue */
        if (E.p[k].esperando && misma_identidad(&E.p[k].ultimo, &d->ident)) {
            AVISO("scon4: jugador %d: el mando ha vuelto\n", k + 1);
            asignar(i, k + 1);
            return;
        }
    /* los virtuales de las pruebas, a su puerto (PID 1-4) si está libre */
    if (E.cfg.virtual_tabla && d->ident.vid == VIRTUAL_VID && d->ident.pid >= 1 && d->ident.pid <= 4 &&
        E.p[d->ident.pid - 1].disp < 0 && !E.m.jugador[d->ident.pid - 1].fijo) {
        asignar(i, d->ident.pid);
        return;
    }
    if (!d->perfil) AVISO("scon4: «%s» no tiene perfil (joystick en crudo): crea uno con `scon4-mando asignar`\n", d->ident.nombre);
    else AVISO("scon4: «%s»: pulsa START para jugar\n", d->ident.nombre);
}

static SDL_JoystickID fallidos[16]; /* no se pudieron abrir: no se reintenta cada frame (ni se avisa cada frame) */
static int nfallidos;

static void anadir(SDL_JoystickID id) {
    int i;
    Disp* d;

    for (i = 0; i < nfallidos; i++)
        if (fallidos[i] == id) return;
    for (i = 0; i < MAX_DISP && E.d[i].usado; i++) {}
    if (i == MAX_DISP) return;
    d = &E.d[i];
    memset(d, 0, sizeof(*d));
    d->id = id;
    d->js = SDL_OpenJoystick(id);
    if (!d->js) {
        AVISO("scon4: no se puede abrir el mando %u: %s\n", (unsigned)id, SDL_GetError());
        d->id = 0;
        if (nfallidos < 16) fallidos[nfallidos++] = id;
        return;
    }
    d->usado = 1;
    entrada_sdl_identidad(id, d->js, &d->ident);
    d->perfil = perfil_para(d, 0);
    abrir_gamepad(d);
    reposo(d->js, &d->est);
    AVISO("scon4: mando conectado: «%s» %04x:%04x (%s%s) → perfil «%s»\n", d->ident.nombre, d->ident.vid, d->ident.pid,
          d->gp ? "gamepad" : "en crudo", SDL_IsJoystickVirtual(id) ? ", virtual" : "", d->perfil ? d->perfil->nombre : "ninguno");
    colocar(i);
}

static void quitar(int i) {
    Disp* d = &E.d[i];

    if (d->puerto) {
        Puerto* p = &E.p[d->puerto - 1];
        p->disp = -1, p->esperando = 1, p->ultimo = d->ident; /* sigue conectado, en reposo */
        if (E.cfg.pausa && E.m.pausa_al_desconectar) {
            AVISO("scon4: jugador %d: «%s» desconectado. El puerto sigue conectado y en reposo y el port se pausa: vuelve a "
                  "conectarlo (o pulsa START en otro mando para darle ese puerto; F1 sigue sin él)\n",
                  d->puerto, d->ident.nombre);
            E.pausa_pendiente = 2;
            E.esperan_pausa |= 1u << (d->puerto - 1); /* T7.3 (rev-entrada) */
        } else {
            AVISO("scon4: jugador %d: «%s» desconectado; el puerto sigue conectado y en reposo\n", d->puerto, d->ident.nombre);
        }
    } else {
        AVISO("scon4: mando desconectado: «%s»\n", d->ident.nombre);
    }
    if (d->gp) SDL_CloseGamepad(d->gp);
    if (d->js) SDL_CloseJoystick(d->js);
    memset(d, 0, sizeof(*d));
}

static void escanear(void) {
    int n = 0;
    SDL_JoystickID* ids = SDL_GetJoysticks(&n);

    for (int i = 0; i < MAX_DISP; i++) {
        int sigue = 0;
        if (!E.d[i].usado || !E.d[i].id) continue; /* el teclado no se va */
        for (int k = 0; k < n && !sigue; k++) sigue = ids[k] == E.d[i].id;
        if (!sigue) quitar(i);
    }
    if (E.solo) { /* T10.10: SCON4_MANDO_SOLO: el elegido sigue mientras esté; si se ha ido, el N-ésimo de ahora */
        int esta = 0;
        for (int k = 0; k < n; k++) esta |= E.solo_id && ids[k] == E.solo_id;
        if (!esta) E.solo_id = E.solo <= n ? ids[E.solo - 1] : 0;
    }
    for (int k = 0; k < n; k++) {
        if (disp_de_id(ids[k])) continue;
        if (E.cfg.solo_virtuales && !SDL_IsJoystickVirtual(ids[k])) continue;
        if (E.solo && ids[k] != E.solo_id) continue; /* T10.10 */
        anadir(ids[k]);
    }
    SDL_free(ids);
}

static int puerto_libre(void) {
    for (int k = 0; k < 4; k++) /* primero, el de un mando que se fue */
        if (E.p[k].esperando && E.p[k].disp < 0) return k + 1;
    for (int k = 0; k < 4; k++)
        if (E.p[k].disp < 0 && !E.m.jugador[k].fijo) return k + 1;
    return 0;
}

/* RKO (12/11/26 18:44) — T7.21b (A): el menú de entrenamiento (bloque «T7.21b (A)» del final) */
static uint32_t menu_pedido; /* fuera de la pausa, «menu» o «asignar»: abrirlo al entrar en la pausa */
static int menu_abierto_ahora(void);
/* RKO (24/11/26 19:29) — T8.27 (A): «salir» (de serie Back+Start) cuenta solo MANTENIDO SALIR_MS (≈ 2 s; un toque corto no hace nada): el atajo activo
 * se cronometra por mando (salir_t0) y atajos_activos() no lo da hasta entonces (salir_dado), así que su flanco llega una vez, a los 2 s, y
 * no vuelve hasta soltarlo. Mientras se mantiene, el atajo sigue en d->atajos (el toque de Back no salta y el START no llega al juego) y su START
 * se traga hasta soltarlo (tragar_start: ni al juego ni como «en_pausa:start», que abriría o cerraría el menú, o diría que no a la pregunta,
 * al soltar Back antes que Start). */
#define SALIR_MS 2000u
static void salir_cronometro(Disp* d) {
    if (d->atajos & (1u << A_SALIR)) {
        const uint64_t t = SDL_GetTicks() + 1;
        if (!d->salir_t0) d->salir_t0 = t;
        d->tragar_start = 1;
        if (t - d->salir_t0 >= SALIR_MS) d->salir_dado = 1;
    } else {
        d->salir_t0 = 0, d->salir_dado = 0;
    }
}
static void menu_pausa_empieza(void);
static uint32_t menu_vuelta(uint32_t f);
static void menu_mascara(int k, GcPad* p);

/* SDL_UpdateJoysticks, altas y bajas, estado, atajos y «el primero que pulse START» */
static void actualizar(void) {
    int nteclas = 0;
    const uint8_t* teclas = NULL;

    entrada_sdl_bombear();
    escanear();
    if (E.video) teclas = (const uint8_t*)SDL_GetKeyboardState(&nteclas);
    for (int i = 0; i < MAX_DISP; i++) {
        Disp* d = &E.d[i];
        int s;
        if (!d->usado) continue;
        if (d->id) entrada_sdl_estado(d->js, d->gp, &d->est);
        else d->est.teclas = teclas, d->est.nteclas = nteclas;
        if (d->asistente == 2 && !mandos_algo_activo(&d->est, 0.3)) d->asistente = 0; /* T7.21b (B): ya lo ha soltado todo */
        if (d->asistente) { /* T7.21b (B): del asistente: ni atajos (ni toques de Back), ni START para unirse */
            d->atajos = 0, d->nsup = 0, d->ntrag = 0, d->start_prev = 0;
            d->salir_t0 = 0, d->salir_dado = 0; /* T8.27 (A) */
            memset(&d->toq, 0, sizeof d->toq);
            continue;
        }
        d->atajos = mandos_atajos(&E.m, &d->est, d->sup, &d->nsup, 16);
        d->atajos |= mandos_toques(&E.m, &d->est, d->atajos, &d->toq); /* T7.4: un frame, al soltar */
        salir_cronometro(d); /* RKO (24/11/26 19:29) — T8.27 (A) */
        if (E.pausado) { /* T7.4: «en_pausa:rb» (avance) y «en_pausa:lb» (grabar), sin modificador */
            Entrada pul[8];
            int np = 0;
            d->atajos |= mandos_atajos_en_pausa(&E.m, &d->est, pul, &np, 8);
            for (int j = 0; j < np; j++) {
                int ya = 0;
                for (int q = 0; q < d->ntrag; q++) ya |= !memcmp(&d->trag[q], &pul[j], sizeof pul[j]);
                if (!ya && d->ntrag < 8) d->trag[d->ntrag++] = pul[j];
            }
        }
        for (int q = 0; q < d->ntrag;) { /* tragadas: al juego no van hasta soltarlas */
            if (!mandos_entrada_activa(&d->trag[q], &d->est, 0.5, 0.5)) {
                d->trag[q] = d->trag[--d->ntrag];
                continue;
            }
            if (d->nsup < 16) d->sup[d->nsup++] = d->trag[q];
            q++;
        }
        s = d->perfil ? mandos_start(d->perfil, &d->est) : 0;
        if (!d->puerto && s && !d->start_prev && !menu_abierto_ahora()) { /* T7.21b (A): con el menú abierto, START no une */
            int k = puerto_libre();
            if (k) {
                asignar(i, k);
                d->tragar_start = 1;
            } else {
                AVISO("scon4: «%s» ha pulsado START, pero no queda ningún puerto libre\n", d->ident.nombre);
            }
        }
        if (d->tragar_start && !s) d->tragar_start = 0;
        if (d->tragar_start) d->atajos &= ~(1u << A_MENU); /* T7.21b (A): el START con el que se une no abre el menú */
        d->start_prev = s;
    }
}

static uint32_t atajos_activos(void) {
    uint32_t a = 0;
    for (int i = 0; i < MAX_DISP; i++) /* T8.27 (A): «salir», solo desde que lleva SALIR_MS (salir_dado) */
        if (E.d[i].usado) a |= (E.d[i].atajos & ~(1u << A_SALIR)) | (E.d[i].salir_dado ? 1u << A_SALIR : 0u);
    return a;
}

static uint32_t flancos(void) {
    uint32_t a = atajos_activos(), f = a & ~E.atajos_prev;
    E.atajos_prev = a;
    /* RKO (12/11/26 20:27) — T7.21b (sesión con el usuario): el toque de Back es ahora «menu» (mandos.c). Sin menú (sin la ventana del juego:
     * --mando solo o con el visor 2D), «menu» hace lo de antes, la pausa del port */
    if (!menu && (f & (1u << A_MENU))) f = (f & ~(1u << A_MENU)) | (1u << A_PAUSA);
    return f;
}

/* ------------------------------------------------------------------ ritmo y pausa ---- */
static void esperar_ritmo(void) {
    uint64_t t = SDL_GetTicksNS(), lim;

    if (!E.anclado) {
        E.anclado = 1, E.ancla = t, E.nfr = 0;
        return;
    }
    E.nfr++;
    lim = E.ancla + E.nfr * PERIODO_NS + E.nfr / 3;
    if (t < lim) SDL_DelayPrecise(lim - t);
    else if (t - lim > 2 * PERIODO_NS) E.ancla = t, E.nfr = 0; /* carga larga: reanclar, no recuperar a ráfagas */
}

static int asistente_capturando(void); /* T7.21b (B) */
/* T7.21b (B): ¿la siguiente entrada del guion de este frame es de navegación del menú («m.*»)? */
static int ag_siguiente_nav(uint32_t frame) { return iag < nag && ag[iag].frame == frame && ag[iag].a >= AG_NAV; }

static void pausa(uint32_t frame) {
    /* T7.3 (rev-entrada): tras un avance (Back+RB) en una pausa por desconexión, la siguiente también sigue sola */
    int por_desconexion = E.pausa_pendiente == 2 || E.esperan_pausa != 0;

    E.pausa_pendiente = 0;
    E.pausado = 1;
    entrada_vaciar(); /* T7.4: por si se sale con Ctrl+C durante la pausa */
    /* T7.4: lo que ya está pulsado al entrar (el RB del avance anterior) no cuenta hasta soltarlo: un avance por pulsación */
    actualizar();
    E.atajos_prev = atajos_activos();
    if (menu) menu_pausa_empieza(); /* T7.21b (A) */
    AVISO("scon4: port en pausa en el frame %u%s. Seguir: F1; un frame: RB (F2); guardar: LB; menú: toque de Back, START o F10\n",
          frame,
          por_desconexion ? " (mando desconectado)" : "");
    for (;;) {
        uint32_t f;
        SDL_DelayPrecise(5000000);
        actualizar(); /* bombea: teclado de la ventana y mandos que vuelven */
        f = flancos();
        /* T7.11 (V2): SCON4_MANDO_ATAJOS (pruebas); T7.21b (B): mientras el asistente captura, solo la navegación («m.*»: saltar, deshacer,
         * cancelar); lo demás («nada», «menu»…) espera a que acabe */
        if ((nag || !ag_leido) && (!asistente_capturando() || ag_siguiente_nav(frame))) f |= ag_flanco(frame, 0);
        if (menu) f = menu_vuelta(f); /* T7.21b (A): el menú navega (y se queda con Back, RB y LB mientras está abierto) */
        for (int i = 0; i < noyentes; i++) { /* T7.11 (V2): el visor repinta y atiende su ventana durante la pausa; T7.21a (B): varios */
            oyentes[i]->atajos(f, 1);
            oyentes[i]->pausa(frame);
        }
        if (f & (1u << A_PAUSA)) {
            AVISO("scon4: sigue\n");
            E.esperan_pausa = 0; /* sigue sin ellos */
            break;
        }
        if (f & (1u << A_AVANCE)) {
            E.pausa_pendiente = 1;
            break;
        }
        if (f & (1u << A_GRABAR)) entrada_atajo_grabar_ya(E.m.carpeta_grabaciones); /* T7.4: LB en la pausa */
        if (por_desconexion && !esperando_de(E.esperan_pausa) && !menu_abierto_ahora()) { /* T7.21b (A): no con el menú abierto */
            AVISO("scon4: los mandos desconectados han vuelto (o tienen otro): sigue\n");
            E.esperan_pausa = 0;
            break;
        }
        if (E.pausa_pendiente == 2) por_desconexion = 1, E.pausa_pendiente = 0; /* otra desconexión durante la pausa */
    }
    E.salir_reanuda = 0; /* T8.27 (A) */
    E.pausado = 0;
    E.anclado = 0;
}

/* RKO (23/10/26 15:55) — T7.4: Back+Start pulsados «a la vez» llegaron con START 8 y 17 ms antes que Back (8BitDo): ese
 * frame el juego veía un START suelto y abría su pausa además de pausarse el port. Ahora un START nuevo espera hasta
 * E.m.acorde frames (3 = 50 ms) por si llega el modificador: si en ese tiempo hay un atajo activo en el mismo mando, el
 * START se traga hasta soltarlo (tampoco llega al soltar Back antes que Start). Si se suelta antes de acabar la espera,
 * llega en ese frame: un toque corto no se pierde. Solo START: retrasar A, B, L o Z costaría frames en combate.
 * Con 117 y 200 ms de adelanto (Start claramente antes) se seguía colando, y la pausa pasó a ser un toque de Back: la
 * espera solo se aplica si mandos.ini pone START en un atajo con modificador (back+start). */
static void retener_start(Disp* d, GcPad* p) {
    int fisico = d->perfil ? mandos_start(d->perfil, &d->est) : 0;

    if (d->atajos && fisico) d->tragar_start = 1;
    if (d->tragar_start) {
        p->boton &= (uint16_t)~GC_START;
        d->start_espera = 0;
        return;
    }
    if (!mandos_start_en_atajo(&E.m, d->perfil)) return;
    if (p->boton & GC_START) {
        if (d->start_dado) return;
        if (d->start_espera < E.m.acorde) {
            d->start_espera++;
            p->boton &= (uint16_t)~GC_START;
            return;
        }
        d->start_espera = 0, d->start_dado = 1;
    } else if (d->start_espera) { /* toque más corto que la espera: llega ahora */
        p->boton |= GC_START;
        d->start_espera = 0, d->start_dado = 1;
    } else {
        d->start_dado = 0;
    }
}

/* ------------------------------------------------------------------ el backend ---- */
int entrada_sdl_iniciar(const EntradaConfig* c) {
    char ruta[1024];
    const char* r;
    int lr;

    if (E.listo) return 0;
    memset(&E, 0, sizeof E);
    E.cfg = *c;
    {
        const char* v = getenv("SCON4_MANDO_SOLO"); /* T10.10 */
        E.solo = v && *v ? atoi(v) : 0;
        if (E.solo < 0 || E.solo > 16) E.solo = 0;
        if (E.solo) AVISO("scon4: SCON4_MANDO_SOLO=%d: este proceso solo usa el mando %d de los conectados\n", E.solo, E.solo);
    }
    for (int k = 0; k < 4; k++) E.p[k].disp = -1;
    r = c->mandos && *c->mandos ? c->mandos : mandos_ruta(ruta, sizeof ruta);
    lr = mandos_leer(&E.m, r, stderr);
    if (lr < 0) fprintf(stderr, "scon4: no se puede leer %s: perfiles de serie\n", r);
    if (entrada_sdl_sdl(E.m.en_segundo_plano, c->solo_virtuales) != 0) return -1;
    E.video = SDL_WasInit(SDL_INIT_VIDEO) != 0;
    entrada_sdl_resolver_teclas(&E.m);
    {
        int v = SDL_GetVersion();
        AVISO("scon4: mando en vivo (SDL %d.%d.%d); mandos.ini: %s%s", SDL_VERSIONNUM_MAJOR(v), SDL_VERSIONNUM_MINOR(v),
              SDL_VERSIONNUM_MICRO(v), r, lr == 1 ? " (no existe: perfiles de serie)" : "");
        if (lr == 0) AVISO(" (%d perfiles, %d líneas con errores)", E.m.nperfiles, E.m.nerrores);
        AVISO("%s\n", E.video ? "" : "; sin ventana no hay teclado");
    }
    /* puertos: el 1 siempre conectado (como PADRead); los fijos de [jugador.N], conectados desde el principio */
    E.p[0].conectado = 1;
    for (int k = 0; k < 4; k++)
        if (E.m.jugador[k].fijo || (c->puertos_tabla & (1u << k))) E.p[k].conectado = 1; /* T7.16: los de la tabla */
    if (c->virtual_tabla) {
        GcPad pads[4];
        guion_cargar(&E.virt, c->virtual_tabla, "SCON4_MANDO_VIRTUAL");
        if (E.virt.n) {
            gc_de_fila(&E.virt.filas[0].f, pads);
            for (int k = 0; k < 4; k++)
                if (pads[k].err == 0) E.nvirt = k + 1;
        }
        if (!E.nvirt) E.nvirt = 1;
        for (int k = 0; k < E.nvirt; k++)
            if (!entrada_sdl_virtual_nuevo(k, &E.vjs[k])) {
                fprintf(stderr, "scon4: SDL_AttachVirtualJoystick: %s\n", SDL_GetError());
                return -1;
            }
        AVISO("scon4: %d mando(s) virtual(es) de SDL reproducen %s (%zu filas); los reales no se abren\n", E.nvirt,
              c->virtual_tabla, E.virt.n);
    }
    if (E.video) { /* el teclado como un dispositivo más (solo con ventana) */
        Disp* d = &E.d[0];
        memset(d, 0, sizeof(*d));
        d->usado = 1;
        d->ident.tipo = TIPO_TECLADO;
        snprintf(d->ident.nombre, sizeof d->ident.nombre, "teclado");
        d->perfil = perfil_para(d, 0);
        colocar(0);
    }
    E.listo = 1;
    entrada_sdl_bombear();
    escanear();
    {
        int n = 0;
        for (int i = 0; i < MAX_DISP; i++) n += E.d[i].usado && E.d[i].id;
        if (!n) AVISO("scon4: ningún mando conectado: el puerto 1 va conectado y en reposo; conecta uno y pulsa START\n");
    }
    return 0;
}

uint32_t entrada_sdl_fila(uint32_t frame, const uint32_t motor[4], EntradaFila* out) {
    /* RKO (24/10/26 21:13) — T7.11 (V2): «visor», «datos», «entrada» y «volcado» son del visor 2D (--visor); sin él, se avisa.
     * RKO (11/11/26 19:48) — T7.21a (B): «visor», «datos», «entrada» y «pantalla» los atiende también la capa de interfaz de la ventana del
     * juego (--ventana): se avisa de los que no atiende ningún oyente registrado (entrada_sdl_registrar_oyente). */
    static const char* const queda[A_NUM] = {
        [A_VISOR] = "solo con la ventana del juego (--ventana) o con el visor 2D (--visor)",
        [A_DATOS] = "solo con la ventana del juego (--ventana) o con el visor 2D (--visor)",
        [A_ENTRADA] = "solo con la ventana del juego (--ventana) o con el visor 2D (--visor)",
        [A_VOLCADO] = "solo con el visor 2D: scon4-core --visor",
        [A_ASIGNAR] = "solo con la ventana del juego (--ventana); sin ella, `scon4-mando asignar`", /* T7.21b (A) */
        [A_PANTALLA] = "solo con la ventana del juego (--ventana)",
        [A_MENU] = "solo con la ventana del juego (--ventana)", /* T7.21b (A) */
        [A_SALIR] = "solo con la ventana del juego (--ventana)", /* RKO (24/11/26 19:29) — T8.27 (A) */
    };
    uint32_t f, atendidos = 0;
    GcPad pads[4];

    if (E.cfg.ritmo) esperar_ritmo();
    if (E.nvirt) aplicar_virtual(frame);
    actualizar();
    f = flancos();
    if ((nag || !ag_leido) && !E.pausa_pendiente) f |= ag_flanco(frame, 1); /* T7.11 (V2): SCON4_MANDO_ATAJOS (pruebas) */
    for (int i = 0; i < noyentes; i++) { /* T7.11 (V2): antes de la pausa, por si llegan en el mismo frame; T7.21a (B): varios */
        oyentes[i]->atajos(f, 0);
        atendidos |= oyentes_suyos[i];
    }
    if ((f & (1u << A_PAUSA)) && E.cfg.pausa) E.pausa_pendiente = 1;
    if (menu) { /* T7.21b (A): «menu» (F10) y «asignar» (F8) fuera de la pausa: pausa y abre el menú */
        atendidos |= (1u << A_MENU) | (1u << A_ASIGNAR) | (1u << A_SALIR);
        if ((f & ((1u << A_MENU) | (1u << A_ASIGNAR))) && E.cfg.pausa) {
            menu_pedido = f & (1u << A_ASIGNAR) ? ENTRADA_SDL_NAV_ASIGNAR : ENTRADA_SDL_NAV_ABRIR;
            E.pausa_pendiente = 1;
        }
        /* RKO (24/11/26 19:29) — T8.27 (A): «salir» (Back+Start mantenidos ≈ 2 s): pausa con la pregunta sola; si se contesta que no, sigue */
        if ((f & (1u << A_SALIR)) && E.cfg.pausa) {
            menu_pedido = ENTRADA_SDL_NAV_SALIR;
            E.pausa_pendiente = 1;
            E.salir_reanuda = 1;
        }
        /* RKO (12/12/26 12:53) — T10.10: en red no hay pausa ni pregunta (congelaría un solo PC): Back+Start mantenidos salen del port ya. exit(0): atexit manda la
         * despedida al otro (red_terminar), que ve «el otro jugador ha cerrado la partida» */
        if ((f & (1u << A_SALIR)) && E.cfg.red) {
            fprintf(stderr, "scon4: salir del port en la partida en red (Back+Start, frame lógico %u)\n", (unsigned)frame);
            exit(0);
        }
    }
    if (E.pausa_pendiente && E.cfg.pausa) {
        pausa(frame);
        actualizar(); /* el estado de los mandos al seguir */
        E.atajos_prev = atajos_activos();
    } else {
        E.pausa_pendiente = 0;
    }
    for (int a = 0; a < A_NUM; a++)
        if ((f & (1u << a)) && queda[a] && !(E.avisados & (1u << a)) && !(atendidos & (1u << a))) {
            E.avisados |= 1u << a;
            AVISO("scon4: atajo «%s»: todavía no hace nada (%s)\n", mandos_atajo_nombre[a], queda[a]);
        }
    if (f & (1u << A_GRABAR)) entrada_atajo_grabar(E.m.carpeta_grabaciones);
    for (int k = 0; k < 4; k++) {
        Puerto* p = &E.p[k];
        if (p->disp >= 0) {
            Disp* d = &E.d[p->disp];
            if (d->asistente) gc_reposo(&pads[k], 1); /* T7.21b (B): lo pulsado en el asistente, tragado hasta soltarlo todo */
            else if (d->perfil) mandos_evaluar(&E.m, d->perfil, &d->est, &d->ep, d->sup, d->nsup, &pads[k]);
            else gc_reposo(&pads[k], 1);
            retener_start(d, &pads[k]); /* T7.4: también el START de unirse (tragar_start) */
            menu_mascara(k, &pads[k]);  /* T7.21b (A): lo pulsado con el menú abierto, hasta soltarlo */
            /* vibración (solo salida: no vuelve al juego) */
            if (d->js) {
                int quiere = E.m.vibracion && motor && motor[k] == 1;
                if (quiere && (!d->vibrando || ++d->vib_frames >= 10)) {
                    SDL_RumbleJoystick(d->js, 0xA000, 0xA000, 250);
                    d->vib_frames = 0;
                } else if (!quiere && d->vibrando) {
                    SDL_RumbleJoystick(d->js, 0, 0, 0);
                }
                d->vibrando = quiere;
            }
        } else {
            gc_reposo(&pads[k], p->conectado);
        }
    }
    gc_fila(pads, out);
    return f;
}

const Mandos* entrada_sdl_mandos(void) { return &E.m; }
int entrada_sdl_pausado(void) { return E.pausado; }
const Identidad* entrada_sdl_puerto(int puerto, const Perfil** perfil) {
    const Puerto* p;
    if (puerto < 1 || puerto > 4) return NULL;
    p = &E.p[puerto - 1];
    if (p->disp < 0) {
        if (perfil) *perfil = NULL;
        return NULL;
    }
    if (perfil) *perfil = E.d[p->disp].perfil;
    return &E.d[p->disp].ident;
}

/* RKO (11/11/26 19:48) — T7.21a (B): las tarjetas del mando de la ventana (entrada_sdl.h). Solo lee E. */
static void tarjeta_de(EntradaSdlTarjeta* t, int estado, const Identidad* id, const Perfil* perfil) {
    t->estado = estado;
    t->tipo = id->tipo;
    snprintf(t->perfil, sizeof t->perfil, "%s", perfil ? perfil->nombre : "");
    snprintf(t->dispositivo, sizeof t->dispositivo, "%s", id->nombre);
}

void entrada_sdl_tarjetas(EntradaSdlTarjeta t[4]) {
    int libre = 0;

    memset(t, 0, 4 * sizeof *t);
    if (!E.listo) return;
    for (int k = 0; k < 4; k++) {
        const Puerto* p = &E.p[k];
        if (p->disp >= 0) {
            tarjeta_de(&t[k], ENTRADA_SDL_TARJETA_MANDO, &E.d[p->disp].ident, E.d[p->disp].perfil);
        } else if (p->esperando) {
            tarjeta_de(&t[k], ENTRADA_SDL_TARJETA_DESCONECTADO, &p->ultimo, mandos_perfil_de(&E.m, &p->ultimo, k + 1));
        }
    }
    /* los que esperan START: a los puertos libres, en orden (los de un mando que se fue enseñan «desconectado») */
    for (int i = 0; i < MAX_DISP; i++) {
        const Disp* d = &E.d[i];
        if (!d->usado || d->puerto || !d->perfil) continue;
        if (!d->id) continue; /* el teclado, nunca (RKO (12/11/26 20:47) — T7.21b, sesión: confundía; antes, si no jugaba nadie) */
        while (libre < 4 && (t[libre].estado != ENTRADA_SDL_TARJETA_NADA || E.m.jugador[libre].fijo)) libre++;
        if (libre == 4) break;
        tarjeta_de(&t[libre], ENTRADA_SDL_TARJETA_ESPERA, &d->ident, d->perfil);
    }
}

void entrada_usar_sdl(void) {
    static const EntradaVivo v = {entrada_sdl_iniciar, entrada_sdl_fila};
    entrada_registrar_vivo(&v);
}

/* ------------------------------------------------------------------ T7.21b (A): el menú de entrenamiento ---- */
/* RKO (12/11/26 18:44) — T7.21b (A): entrada_sdl.h (entrada_sdl_registrar_menu). La navegación sale del estado de cada mando (el de la última
 * vuelta, el mismo que ven los atajos), nunca de la fila del juego:
 *   - mando con API de gamepad: cruceta o stick izquierdo (pasada la mitad), sur = aceptar, este = volver, LB / RB = pestaña
 *     (por posición, como el ImGui de serie: A y B de un mando de Xbox);
 *   - joystick en crudo: lo que dice su perfil (cruceta o stick de GameCube, A, B, L y R/Z; START abre o cierra);
 *   - teclado (con ventana): flechas, Intro / Espacio = aceptar, Esc / Retroceso = volver, RePág / Q y AvPág / E / Tab = pestaña.
 * Las direcciones se repiten al mantenerlas (NAV_REPITE_MS tras NAV_ESPERA_MS). Los mandos del asistente (d->asistente) no navegan.
 * LO QUE NO LLEGA AL JUEGO: al entrar en la pausa se apunta lo que da cada puerto (botones de GameCube y, por separado, stick,
 * stick C y gatillos analógicos); en cada vuelta, lo que se suelta deja de estar apuntado y, con el menú abierto, lo que se
 * activa sin estar apuntado se traga en ese puerto (menu_mascara, en cada fila) hasta que se suelte. Así, lo que se mantenía
 * desde antes de la pausa sigue llegando (las tablas de los mandos virtuales de las pruebas) y lo del menú, nunca. */
#define NAV_DIRS (ENTRADA_SDL_NAV_ARRIBA | ENTRADA_SDL_NAV_ABAJO | ENTRADA_SDL_NAV_IZQ | ENTRADA_SDL_NAV_DER)
#define NAV_ESPERA_MS 380
#define NAV_REPITE_MS 90
static uint32_t nav_prev;      /* el nivel de la vuelta anterior */
static uint32_t nav_viejo;     /* lo que ya estaba pulsado al entrar en la pausa: no navega (ni se repite) hasta soltarlo */
static uint64_t nav_repite;    /* cuándo se repite la dirección mantenida */
static uint16_t mt_base[4], mt_trag[4]; /* botones de GameCube por puerto: apuntados al entrar en la pausa / tragados */
static uint8_t mt_ejes_base[4], mt_ejes_trag[4]; /* 1 stick, 2 stick C, 4 gatillo L, 8 gatillo R */

void entrada_sdl_registrar_menu(const EntradaSdlMenu* m) { menu = m; }

static int menu_abierto_ahora(void) { return menu && E.pausado && menu->abierto(); }

static uint8_t ejes_activos(const GcPad* p) {
    uint8_t e = 0;
    if (abs(p->sx) > GC_RADIO_STICK / 2 || abs(p->sy) > GC_RADIO_STICK / 2) e |= 1;
    if (abs(p->cx) > GC_RADIO_C / 2 || abs(p->cy) > GC_RADIO_C / 2) e |= 2;
    if (p->tl > 128) e |= 4;
    if (p->tr > 128) e |= 8;
    return e;
}

/* lo que daría ahora el puerto k al juego (sin tocar el estado SOCD del perfil); 0 si no tiene mando con perfil */
static int pad_de_puerto(int k, GcPad* p) {
    const Puerto* pp = &E.p[k];
    const Disp* d;
    EstadoPerfil ep;
    if (pp->disp < 0) return 0;
    d = &E.d[pp->disp];
    if (!d->perfil || d->asistente) return 0;
    ep = d->ep;
    mandos_evaluar(&E.m, d->perfil, &d->est, &ep, d->sup, d->nsup, p);
    return 1;
}

static uint32_t nav_de(const Disp* d) {
    const EstadoDisp* s = &d->est;
    uint32_t n = 0;
    if (!d->id) { /* el teclado */
#define T(sc) ((int)(sc) < s->nteclas && s->teclas[sc])
        if (!s->teclas) return 0;
        if (T(SDL_SCANCODE_UP)) n |= ENTRADA_SDL_NAV_ARRIBA;
        if (T(SDL_SCANCODE_DOWN)) n |= ENTRADA_SDL_NAV_ABAJO;
        if (T(SDL_SCANCODE_LEFT)) n |= ENTRADA_SDL_NAV_IZQ;
        if (T(SDL_SCANCODE_RIGHT)) n |= ENTRADA_SDL_NAV_DER;
        if (T(SDL_SCANCODE_RETURN) || T(SDL_SCANCODE_KP_ENTER) || T(SDL_SCANCODE_SPACE)) n |= ENTRADA_SDL_NAV_ACEPTAR;
        if (T(SDL_SCANCODE_ESCAPE) || T(SDL_SCANCODE_BACKSPACE)) n |= ENTRADA_SDL_NAV_VOLVER;
        if (T(SDL_SCANCODE_PAGEUP) || T(SDL_SCANCODE_Q)) n |= ENTRADA_SDL_NAV_PESTANA_ANT;
        if (T(SDL_SCANCODE_PAGEDOWN) || T(SDL_SCANCODE_E) || T(SDL_SCANCODE_TAB)) n |= ENTRADA_SDL_NAV_PESTANA_SIG;
#undef T
        return n;
    }
    if (d->gp && s->gamepad) { /* por posición */
        const int16_t u = 16384;
        if (s->gp_boton[GPB_CRUCETA_ARRIBA] || s->gp_eje[GPE_IZQ_Y] < -u) n |= ENTRADA_SDL_NAV_ARRIBA;
        if (s->gp_boton[GPB_CRUCETA_ABAJO] || s->gp_eje[GPE_IZQ_Y] > u) n |= ENTRADA_SDL_NAV_ABAJO;
        if (s->gp_boton[GPB_CRUCETA_IZQUIERDA] || s->gp_eje[GPE_IZQ_X] < -u) n |= ENTRADA_SDL_NAV_IZQ;
        if (s->gp_boton[GPB_CRUCETA_DERECHA] || s->gp_eje[GPE_IZQ_X] > u) n |= ENTRADA_SDL_NAV_DER;
        if (s->gp_boton[GPB_SUR]) n |= ENTRADA_SDL_NAV_ACEPTAR;
        if (s->gp_boton[GPB_ESTE]) n |= ENTRADA_SDL_NAV_VOLVER;
        if (s->gp_boton[GPB_LB]) n |= ENTRADA_SDL_NAV_PESTANA_ANT;
        if (s->gp_boton[GPB_RB]) n |= ENTRADA_SDL_NAV_PESTANA_SIG;
        return n;
    }
    if (d->perfil) { /* en crudo: por su perfil */
        GcPad p;
        EstadoPerfil ep = d->ep;
        mandos_evaluar(&E.m, d->perfil, s, &ep, NULL, 0, &p);
        if ((p.boton & GC_ARRIBA) || p.sy > GC_RADIO_STICK / 2) n |= ENTRADA_SDL_NAV_ARRIBA;
        if ((p.boton & GC_ABAJO) || p.sy < -GC_RADIO_STICK / 2) n |= ENTRADA_SDL_NAV_ABAJO;
        if ((p.boton & GC_IZQUIERDA) || p.sx < -GC_RADIO_STICK / 2) n |= ENTRADA_SDL_NAV_IZQ;
        if ((p.boton & GC_DERECHA) || p.sx > GC_RADIO_STICK / 2) n |= ENTRADA_SDL_NAV_DER;
        if (p.boton & GC_A) n |= ENTRADA_SDL_NAV_ACEPTAR;
        if (p.boton & GC_B) n |= ENTRADA_SDL_NAV_VOLVER;
        if (p.boton & GC_L) n |= ENTRADA_SDL_NAV_PESTANA_ANT;
        if (p.boton & (GC_R | GC_Z)) n |= ENTRADA_SDL_NAV_PESTANA_SIG;
        if ((p.boton & GC_START) && d->puerto) n |= ENTRADA_SDL_NAV_ABRIR; /* «en_pausa:start» es del START de gamepad */
    }
    return n;
}

static uint32_t nav_nivel(void) {
    uint32_t n = 0;
    for (int i = 0; i < MAX_DISP; i++)
        if (E.d[i].usado && !E.d[i].asistente) n |= nav_de(&E.d[i]);
    return n;
}

/* los flancos de esta vuelta, con la repetición de las direcciones mantenidas */
static uint32_t nav_flancos(void) {
    uint32_t n = nav_nivel();
    const uint64_t t = SDL_GetTicks();
    nav_viejo &= n;
    n &= ~nav_viejo;
    uint32_t f = n & ~nav_prev;
    if (f & NAV_DIRS) nav_repite = t + NAV_ESPERA_MS;
    else if ((n & NAV_DIRS) && t >= nav_repite) f |= n & NAV_DIRS, nav_repite = t + NAV_REPITE_MS;
    nav_prev = n;
    return f;
}

static void menu_pausa_empieza(void) {
    for (int k = 0; k < 4; k++) {
        GcPad p;
        if (pad_de_puerto(k, &p)) mt_base[k] = p.boton, mt_ejes_base[k] = ejes_activos(&p);
        else mt_base[k] = 0, mt_ejes_base[k] = 0;
    }
    nav_prev = nav_viejo = nav_nivel(); /* lo que ya está pulsado al entrar no navega */
    nav_repite = SDL_GetTicks() + NAV_ESPERA_MS;
    ag_nav = 0;
    if (menu_pedido) {
        menu->nav(menu_pedido);
        menu_pedido = 0;
    }
}

static uint32_t menu_vuelta(uint32_t f) {
    const uint32_t propios = (1u << A_PAUSA) | (1u << A_AVANCE) | (1u << A_GRABAR);
    const int abierto = menu->abierto();
    uint32_t nav = nav_flancos() | ag_nav;
    ag_nav = 0;
    if (f & (1u << A_MENU)) nav |= ENTRADA_SDL_NAV_ABRIR;
    if (f & (1u << A_ASIGNAR)) nav |= ENTRADA_SDL_NAV_ASIGNAR;
    if (f & (1u << A_SALIR)) nav |= ENTRADA_SDL_NAV_SALIR; /* RKO (24/11/26 19:29) — T8.27 (A) */
    if (abierto) {
        /* RKO (12/11/26 20:16) — T7.21b (sesión con el usuario): «menu» (F10) y «asignar» (F8) son un interruptor: si cierran el menú, el juego
         * también sigue (no hace falta otro F1). Cerrar con B/Esc o con F1 deja el port en pausa, como antes. RKO (12/11/26 20:27): desde la sesión, el
         * toque de Back es también «menu» (mandos.c), así que abre el menú y, al cerrarlo, sigue. */
        const uint32_t conmuta = f & ((1u << A_MENU) | (1u << A_ASIGNAR));
        if (f & (1u << A_PAUSA)) nav |= ENTRADA_SDL_NAV_ABRIR; /* toque de Back / F1: cierra el menú (el port sigue en pausa) */
        f &= ~propios;
        menu->nav(nav); /* en cada vuelta: el asistente avanza con el reloj */
        if ((conmuta || E.salir_reanuda) && !menu->abierto()) f |= 1u << A_PAUSA; /* T8.27 (A): la pregunta de «salir», contestada que no */
    } else if (nav & (ENTRADA_SDL_NAV_ABRIR | ENTRADA_SDL_NAV_ASIGNAR | ENTRADA_SDL_NAV_SALIR)) {
        menu->nav(nav & (ENTRADA_SDL_NAV_ABRIR | ENTRADA_SDL_NAV_ASIGNAR | ENTRADA_SDL_NAV_SALIR));
    }
    f &= ~((1u << A_MENU) | (1u << A_ASIGNAR) | (1u << A_SALIR));
    /* lo que no llega al juego (cabecera del bloque) */
    for (int k = 0; k < 4; k++) {
        GcPad p;
        uint8_t e;
        if (!pad_de_puerto(k, &p)) continue;
        e = ejes_activos(&p);
        mt_base[k] &= p.boton, mt_ejes_base[k] &= e;
        if (abierto || menu->abierto()) mt_trag[k] |= p.boton & ~mt_base[k], mt_ejes_trag[k] |= e & ~mt_ejes_base[k];
    }
    return f;
}

static void menu_mascara(int k, GcPad* p) {
    uint8_t e;
    if (!mt_trag[k] && !mt_ejes_trag[k]) return;
    e = ejes_activos(p);
    if (mt_trag[k]) {
        const uint16_t crudo = p->boton;
        p->boton &= (uint16_t)~mt_trag[k];
        mt_trag[k] &= crudo; /* lo soltado ya no se traga */
    }
    if (mt_ejes_trag[k] & e & 1) p->sx = 0, p->sy = 0;
    if (mt_ejes_trag[k] & e & 2) p->cx = 0, p->cy = 0;
    if (mt_ejes_trag[k] & e & 4) p->tl = 0;
    if (mt_ejes_trag[k] & e & 8) p->tr = 0;
    mt_ejes_trag[k] &= e;
}

/* ------------------------------------------------------------------ T7.21b (B): el asistente en pantalla ---- */
/* RKO (12/11/26 18:39) — T7.21b (B): entrada_sdl.h. Solo lo usa el asistente de asignar botones del menú de entrenamiento (y sus pruebas). */
static int asistente_capturando(void) {
    for (int i = 0; i < MAX_DISP; i++)
        if (E.d[i].usado && E.d[i].asistente == 1) return 1;
    return 0;
}

static int perfil_del_fichero(const Perfil* p) { return p && p >= E.m.perfiles && p < E.m.perfiles + E.m.nperfiles; }

int entrada_sdl_dispositivos(EntradaSdlDisp* out, int max) {
    int n = 0;
    for (int i = 0; i < MAX_DISP && n < max; i++) {
        const Disp* d = &E.d[i];
        EntradaSdlDisp* o = &out[n];
        if (!d->usado || !d->id) continue;
        memset(o, 0, sizeof(*o));
        o->id = d->id;
        o->ident = d->ident;
        snprintf(o->perfil, sizeof o->perfil, "%s", d->perfil ? d->perfil->nombre : "");
        o->perfil_fichero = perfil_del_fichero(d->perfil);
        o->puerto = d->puerto;
        o->gamepad = d->gp != NULL;
        o->virtual_ = SDL_IsJoystickVirtual(d->id);
        n++;
    }
    return n;
}

int entrada_sdl_estado_de(SDL_JoystickID id, EstadoDisp* out, Perfil* perfil) {
    const Disp* d = disp_de_id(id);
    if (!d) return 0;
    *out = d->est;
    if (perfil) {
        if (d->perfil) *perfil = *d->perfil;
        else memset(perfil, 0, sizeof(*perfil));
    }
    return 1;
}

void entrada_sdl_capturar(SDL_JoystickID id) {
    for (int i = 0; i < MAX_DISP; i++) {
        Disp* d = &E.d[i];
        if (!d->usado || !d->id) continue;
        if (id && d->id == id) d->asistente = 1;
        else if (d->asistente == 1) d->asistente = 2;
    }
}

int entrada_sdl_del_asistente_id(SDL_JoystickID id) {
    const Disp* d = disp_de_id(id);
    return d && d->asistente;
}

int entrada_sdl_recargar_mandos(void) {
    Mandos* m = (Mandos*)malloc(sizeof(Mandos)); /* ~100 KiB: fuera de la pila */
    char ruta[sizeof E.m.ruta];
    int lr;

    if (!m) return -1;
    snprintf(ruta, sizeof ruta, "%s", E.m.ruta);
    lr = mandos_leer(m, ruta, stderr);
    if (lr < 0) {
        fprintf(stderr, "scon4: no se puede volver a leer %s: siguen los perfiles de antes\n", ruta);
        free(m);
        return -1;
    }
    entrada_sdl_resolver_teclas(m);
    E.m = *m; /* los perfiles de los mandos apuntaban a E.m: se vuelven a buscar todos ahora */
    free(m);
    AVISO("scon4: mandos.ini releído: %s (%d perfiles, %d líneas con errores)\n", ruta, E.m.nperfiles, E.m.nerrores);
    for (int i = 0; i < MAX_DISP; i++) {
        Disp* d = &E.d[i];
        if (!d->usado) continue;
        d->perfil = perfil_para(d, d->puerto);
        abrir_gamepad(d);
        memset(&d->ep, 0, sizeof d->ep);
        if (d->id && d->puerto)
            AVISO("scon4: jugador %d: «%s» → perfil «%s»\n", d->puerto, d->ident.nombre, d->perfil ? d->perfil->nombre : "ninguno");
        else if (d->id)
            AVISO("scon4: «%s» (sin puerto) → perfil «%s»\n", d->ident.nombre, d->perfil ? d->perfil->nombre : "ninguno");
    }
    return 0;
}

SDL_Joystick* entrada_sdl_virtual_js(int k) { return k >= 0 && k < E.nvirt ? E.vjs[k] : NULL; }
