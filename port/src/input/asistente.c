/* RKO (22/10/26 20:28) — T7.3: el asistente del mando en terminal (ADR 006, punto 11), a partir del prototipo
 * build/t574/mando/sonda/padprobe.c. Es `scon4-mando ORDEN …` y también `scon4-core mando ORDEN …`:
 *   lista                 dispositivos que ve SDL: nombre, VID:PID, GUID, serie, gamepad o en crudo, mapeo, ejes en
 *                         reposo (1 s) y el perfil de mandos.ini que les toca
 *   ver [S]               durante S s (30), lo que llega de cada dispositivo: en crudo y en unidades de GameCube con su
 *                         perfil (stick, lo que ve el juego /72 e «inclinado»)
 *   asignar               paso a paso («pulsa A…»), escribe el perfil en mandos.ini (solo esa sección) y lo comprueba
 *   probar [S]            el mandos.ini por la misma ruta que el juego (fuente «vivo»): puertos, START, atajos y la fila
 *                         de cada puerto a 59,94 Hz
 * Opciones: --fichero RUTA (mandos.ini; por defecto SCON4_MANDOS o ~/.config/scon4/mandos.ini), --perfil NOMBRE,
 * --mando N (el N.º de `lista`), --jugador N (escribe también [jugador.N]), --paso S (segundos por paso, 8), --crudo
 * (asignar con la API de joystick aunque SDL lo vea como gamepad), --virtual (un mando virtual de SDL que pulsa solo:
 * para probar el asistente sin mando; no abre los reales).
 * Sin ventana: solo mandos (SDL no da teclas sin una ventana con foco). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "entrada_sdl.h"
#include "asignacion.h"
#include "gcpad.h"
#include "mandos.h"

#if defined(__unix__)
#include <poll.h>
#include <unistd.h>
/* Intro en la terminal = saltar el paso */
static int intro_pulsado(void) {
    struct pollfd p = {0, POLLIN, 0};
    char b[256];
    if (!isatty(0) || poll(&p, 1, 0) <= 0 || !(p.revents & POLLIN)) return 0;
    return fgets(b, sizeof b, stdin) != NULL;
}
#else
static int intro_pulsado(void) { return 0; }
#endif

typedef struct Opciones {
    const char* orden;
    const char* fichero;
    const char* perfil;
    int mando, jugador, crudo, virtual_;
    double paso, segundos;
} Opciones;

typedef struct Dev {
    SDL_JoystickID id;
    SDL_Joystick* js;
    SDL_Gamepad* gp;
    Identidad ident;
    EstadoDisp est;
    EstadoPerfil ep;
    EstadoToques toq; /* T7.4: atajos «toque:» (pausa = toque de Back) */
    const Perfil* perfil;
    char ultima[512];
} Dev;

static Mandos M;
static char ruta_m[1024];
static SDL_Joystick* vjs; /* --virtual */

static void cargar_mandos(const Opciones* o) {
    const char* r = o->fichero ? o->fichero : mandos_ruta(ruta_m, sizeof ruta_m);
    int lr = mandos_leer(&M, r, stderr);
    snprintf(ruta_m, sizeof ruta_m, "%s", r);
    if (lr == 1) printf("mandos.ini: %s (no existe: perfiles de serie)\n", r);
    else if (lr < 0) printf("mandos.ini: %s (no se puede leer: perfiles de serie)\n", r);
    else printf("mandos.ini: %s (%d perfiles, %d líneas con errores)\n", r, M.nperfiles, M.nerrores);
}

static int iniciar(const Opciones* o) {
    if (entrada_sdl_sdl(1, o->virtual_) != 0) return -1;
    entrada_sdl_resolver_teclas(&M);
    if (o->virtual_ && !entrada_sdl_virtual_nuevo(0, &vjs)) {
        fprintf(stderr, "SDL_AttachVirtualJoystick: %s\n", SDL_GetError());
        return -1;
    }
    for (int i = 0; i < 40; i++) entrada_sdl_bombear(), SDL_Delay(10); /* que termine la detección (HIDAPI tarda algo) */
    return 0;
}

static int abrir(SDL_JoystickID id, Dev* d, int crudo) {
    memset(d, 0, sizeof(*d));
    d->id = id;
    d->js = SDL_OpenJoystick(id);
    if (!d->js) return -1;
    entrada_sdl_identidad(id, d->js, &d->ident);
    d->perfil = mandos_perfil_de(&M, &d->ident, 0);
    if (d->ident.vid == 0x5343 && d->perfil == mandos_perfil_defecto(TIPO_GAMEPAD)) d->perfil = entrada_sdl_perfil_virtual();
    if (SDL_IsGamepad(id) && !crudo && (!d->perfil || d->perfil->tipo != TIPO_JOYSTICK)) d->gp = SDL_OpenGamepad(id);
    {
        int n = SDL_GetNumJoystickAxes(d->js);
        for (int a = 0; a < n && a < 16; a++) {
            Sint16 v = 0;
            d->est.js_reposo[a] = SDL_GetJoystickAxisInitialState(d->js, a, &v) ? v : 0;
        }
    }
    return 0;
}

static void cerrar(Dev* d) {
    if (d->gp) SDL_CloseGamepad(d->gp);
    if (d->js) SDL_CloseJoystick(d->js);
    memset(d, 0, sizeof(*d));
}

static int incluir(const Opciones* o, SDL_JoystickID id) { return !o->virtual_ || SDL_IsJoystickVirtual(id); }

static const char* tipo_sdl(SDL_JoystickType t) {
    static const char* n[] = {"desconocido", "gamepad", "volante", "arcade stick", "flight stick", "alfombra de baile",
                              "guitarra", "batería", "arcade pad", "acelerador"};
    return (unsigned)t < sizeof n / sizeof n[0] ? n[t] : "?";
}

static void linea_gc(const Dev* d, const GcPad* p, char* b, size_t n) {
    double nm, mg;
    gc_vista_juego(p->sx, p->sy, &nm, &mg);
    snprintf(b, n, "GC %-14s stick %4d,%4d (juego %.2f%s) C %4d,%4d L %3u R %3u", gc_botones_txt(p->boton), p->sx, p->sy,
             nm, mg > 69.0 ? " inclinado" : "", p->cx, p->cy, p->tl, p->tr);
    (void)d;
}

/* ------------------------------------------------------------------ lista ---- */
static int cmd_lista(const Opciones* o) {
    int n = 0, v;
    SDL_JoystickID* ids;

    cargar_mandos(o);
    if (iniciar(o) != 0) return 1;
    ids = SDL_GetJoysticks(&n);
    v = SDL_GetVersion();
    printf("SDL %d.%d.%d: %d dispositivo(s)%s\n", SDL_VERSIONNUM_MAJOR(v), SDL_VERSIONNUM_MINOR(v), SDL_VERSIONNUM_MICRO(v), n,
           o->virtual_ ? " (con --virtual solo se miran los virtuales)" : "");
    for (int i = 0, k = 0; i < n; i++) {
        Dev d;
        char* map;
        int na, nb, nh;
        Sint16 mn[16], mx[16];
        GcPad p;

        if (!incluir(o, ids[i])) continue;
        k++;
        printf("\n[%d] «%s»\n", k, SDL_GetJoystickNameForID(ids[i]));
        printf("  ruta %s\n", SDL_GetJoystickPathForID(ids[i]) ? SDL_GetJoystickPathForID(ids[i]) : "-");
        if (abrir(ids[i], &d, o->crudo) != 0) {
            printf("  no se puede abrir: %s\n", SDL_GetError());
            continue;
        }
        printf("  VID:PID %04x:%04x versión %04x · GUID %s · serie %s\n", d.ident.vid, d.ident.pid,
               SDL_GetJoystickProductVersionForID(ids[i]), d.ident.guid, d.ident.serie[0] ? d.ident.serie : "-");
        printf("  tipo de SDL: %s; gamepad: %s", tipo_sdl(SDL_GetJoystickTypeForID(ids[i])), SDL_IsGamepad(ids[i]) ? "sí" : "no");
        if (SDL_IsGamepad(ids[i]))
            printf(" (%s)", SDL_GetGamepadStringForType(SDL_GetGamepadTypeForID(ids[i])) ? SDL_GetGamepadStringForType(SDL_GetGamepadTypeForID(ids[i])) : "?");
        printf("%s\n", SDL_IsJoystickVirtual(ids[i]) ? "; virtual" : "");
        map = SDL_GetGamepadMappingForID(ids[i]);
        printf("  mapeo: %s\n", map ? map : "- (sin mapeo de gamepad: se asigna en crudo)");
        SDL_free(map);
        na = SDL_GetNumJoystickAxes(d.js), nb = SDL_GetNumJoystickButtons(d.js), nh = SDL_GetNumJoystickHats(d.js);
        printf("  en crudo: %d ejes, %d botones, %d hats\n", na, nb, nh);
        if (na > 16) na = 16;
        for (int a = 0; a < na; a++) mn[a] = 32767, mx[a] = -32768;
        for (int t = 0; t < (int)(o->segundos * 100); t++) { /* reposo: ruido de cada eje */
            entrada_sdl_bombear();
            for (int a = 0; a < na; a++) {
                Sint16 x = SDL_GetJoystickAxis(d.js, a);
                if (x < mn[a]) mn[a] = x;
                if (x > mx[a]) mx[a] = x;
            }
            SDL_Delay(10);
        }
        printf("  reposo (%.0f s):", o->segundos);
        for (int a = 0; a < na; a++) printf(" a%d=[%d,%d]", a, mn[a], mx[a]);
        printf("\n  perfil: «%s»%s\n", d.perfil ? d.perfil->nombre : "ninguno",
               d.perfil ? "" : " (en crudo y sin perfil: `scon4-mando asignar`)");
        if (d.perfil) {
            char b[256];
            entrada_sdl_estado(d.js, d.gp, &d.est);
            mandos_evaluar(&M, d.perfil, &d.est, &d.ep, NULL, 0, &p);
            linea_gc(&d, &p, b, sizeof b);
            printf("  ahora: %s\n", b);
        }
        cerrar(&d);
    }
    SDL_free(ids);
    SDL_Quit();
    return 0;
}

/* ------------------------------------------------------------------ ver ---- */
static void linea_cruda(const Dev* d, char* b, size_t n) {
    size_t l = 0;
    const EstadoDisp* s = &d->est;
#define PON(...) l += (size_t)snprintf(b + l, l < n ? n - l : 0, __VA_ARGS__)
    b[0] = 0;
    for (int i = 0; i < s->nbotones; i++)
        if (s->js_boton[i]) PON("b%d ", i);
    for (int i = 0; i < s->nhats; i++)
        if (s->js_hat[i]) PON("h%d=%d ", i, s->js_hat[i]);
    for (int i = 0; i < s->nejes; i++) {
        int dd = s->js_eje[i] - s->js_reposo[i];
        if (dd > 8000 || dd < -8000) PON("a%d=%d ", i, s->js_eje[i]);
    }
    if (!l) PON("(reposo)");
#undef PON
}

static int cmd_ver(const Opciones* o) {
    Dev ds[8];
    int nd = 0;
    Uint64 t0, fin;

    cargar_mandos(o);
    if (iniciar(o) != 0) return 1;
    memset(ds, 0, sizeof ds);
    t0 = SDL_GetTicks();
    fin = t0 + (Uint64)(o->segundos * 1000.0);
    printf("Mirando %.0f s: mueve y pulsa (también se ven las conexiones). Ctrl-C para salir.\n", o->segundos);
    while (SDL_GetTicks() < fin) {
        int n = 0;
        SDL_JoystickID* ids;
        entrada_sdl_bombear();
        ids = SDL_GetJoysticks(&n);
        for (int i = 0; i < nd; i++) { /* bajas */
            int sigue = 0;
            for (int k = 0; k < n; k++) sigue |= ids[k] == ds[i].id;
            if (!sigue) {
                printf("[%6llu] - «%s»\n", (unsigned long long)(SDL_GetTicks() - t0), ds[i].ident.nombre);
                cerrar(&ds[i]);
                ds[i] = ds[--nd];
                i--;
            }
        }
        for (int k = 0; k < n; k++) { /* altas */
            int esta = 0;
            for (int i = 0; i < nd; i++) esta |= ds[i].id == ids[k];
            if (esta || nd == 8 || !incluir(o, ids[k])) continue;
            if (abrir(ids[k], &ds[nd], o->crudo) == 0) {
                printf("[%6llu] + «%s» %04x:%04x (%s) → perfil «%s»\n", (unsigned long long)(SDL_GetTicks() - t0),
                       ds[nd].ident.nombre, ds[nd].ident.vid, ds[nd].ident.pid, ds[nd].gp ? "gamepad" : "en crudo",
                       ds[nd].perfil ? ds[nd].perfil->nombre : "ninguno");
                nd++;
            }
        }
        SDL_free(ids);
        for (int i = 0; i < nd; i++) {
            Dev* d = &ds[i];
            char cr[200], gc[200], todo[512];
            uint32_t at;
            entrada_sdl_estado(d->js, d->gp, &d->est);
            linea_cruda(d, cr, sizeof cr);
            gc[0] = 0;
            if (d->perfil) {
                GcPad p;
                Entrada sup[16];
                int ns = 0;
                at = mandos_atajos(&M, &d->est, sup, &ns, 16);
                at |= mandos_toques(&M, &d->est, at, &d->toq);
                mandos_evaluar(&M, d->perfil, &d->est, &d->ep, sup, ns, &p);
                linea_gc(d, &p, gc, sizeof gc);
                for (int a = 0; a < A_NUM; a++)
                    if (at & (1u << a))
                        snprintf(gc + strlen(gc), sizeof gc - strlen(gc), " [atajo %s]", mandos_atajo_nombre[a]);
            }
            snprintf(todo, sizeof todo, "%s | %s", cr, gc);
            if (strcmp(todo, d->ultima) != 0) {
                printf("[%6llu] %d «%.24s»: %s\n", (unsigned long long)(SDL_GetTicks() - t0), i + 1, d->ident.nombre, todo);
                snprintf(d->ultima, sizeof d->ultima, "%s", todo);
            }
        }
        fflush(stdout);
        SDL_Delay(8);
    }
    for (int i = 0; i < nd; i++) cerrar(&ds[i]);
    SDL_Quit();
    return 0;
}

/* ------------------------------------------------------------------ asignar ---- */
/* RKO (12/11/26 18:38) — T7.21b (B): la máquina de estados (los pasos, la espera de reposo, la captura, el perfil, la escritura y la
 * comprobación) está ahora en asignacion.c, compartida con el asistente en pantalla; aquí queda la terminal: elegir el mando,
 * el bucle con el reloj de SDL, Intro para saltar, el mando virtual de --virtual y los mismos mensajes que en T7.3. */
static void actor(int paso, int pulsar) { asig_virtual_actuar(vjs, paso, pulsar); }

static int cmd_asignar(const Opciones* o) {
    Dev d;
    Perfil p;
    Asignacion a;
    int usa_gp, n = 0, elegido = -1;
    SDL_JoystickID* ids;
    char nombre[64], cab[96], cuerpo[4096];

    cargar_mandos(o);
    if (iniciar(o) != 0) return 1;
    ids = SDL_GetJoysticks(&n);
    {
        int k = 0;
        for (int i = 0; i < n; i++)
            if (incluir(o, ids[i]) && ++k == o->mando) elegido = i;
        if (o->mando && elegido < 0) {
            fprintf(stderr, "no hay mando %d (mira `scon4-mando lista`)\n", o->mando);
            return 2;
        }
        if (!o->mando && o->virtual_)
            for (int i = 0; i < n && elegido < 0; i++)
                if (incluir(o, ids[i])) elegido = i;
    }
    if (elegido < 0) { /* el primero en el que se pulse algo */
        Dev c[8];
        int nc = 0;
        for (int i = 0; i < n && nc < 8; i++)
            if (incluir(o, ids[i]) && abrir(ids[i], &c[nc], o->crudo) == 0) nc++;
        /* RKO (22/10/26 21:13) — T7.3 (rev-entrada): sin ningún mando que abrir, el bucle de abajo esperaba para siempre
         * (la lista no se refresca: tampoco veía uno enchufado después). Pasa con el 8BitDo en modo 6013 (SDL no lo ve). */
        if (nc == 0) {
            printf("SDL no ve ningún mando que se pueda abrir (mira `scon4-mando lista`; el 8BitDo en modo 6013 no "
                   "sale). Conecta uno y vuelve a lanzar `asignar`.\n");
            SDL_free(ids);
            SDL_Quit();
            return 2;
        }
        printf("Pulsa un botón del mando que quieres asignar…\n");
        fflush(stdout);
        while (elegido < 0) {
            entrada_sdl_bombear();
            for (int i = 0; i < nc && elegido < 0; i++) {
                entrada_sdl_estado(c[i].js, c[i].gp, &c[i].est);
                if (mandos_algo_activo(&c[i].est, 0.5))
                    for (int k = 0; k < n; k++)
                        if (ids[k] == c[i].id) elegido = k;
            }
            SDL_Delay(10);
        }
        for (int i = 0; i < nc; i++) cerrar(&c[i]);
    }
    if (abrir(ids[elegido], &d, o->crudo) != 0) {
        fprintf(stderr, "no se puede abrir el mando: %s\n", SDL_GetError());
        return 1;
    }
    SDL_free(ids);
    usa_gp = d.gp != NULL;
    printf("Mando: «%s» %04x:%04x, %s. %.0f s por paso; si no pulsas nada (o pulsas Intro) se deja sin asignar.\n",
           d.ident.nombre, d.ident.vid, d.ident.pid, usa_gp ? "como gamepad (botones por posición)" : "en crudo (botones por número)",
           o->paso);
    asig_empezar(&a, usa_gp, (uint64_t)(o->paso * 1000.0), SDL_GetTicks());
    while (a.fase != ASIG_FIN) {
        const int k = a.paso;
        printf("  %-18s → ", mandos_destino_nombre[asig_destino[k]]);
        fflush(stdout);
        actor(k, 0);
        while (a.paso == k) { /* reposo (150 ms seguidos) → armado → la primera entrada, Intro o el tiempo */
            int ev;
            if (vjs && a.fase == ASIG_ARMADO) actor(k, SDL_GetTicks() - a.t_armado >= ASIG_ACTOR_MS);
            entrada_sdl_bombear();
            entrada_sdl_estado(d.js, d.gp, &d.est);
            ev = asig_avanzar(&a, &d.est, SDL_GetTicks());
            if (ev == ASIG_EV_NADA && a.fase == ASIG_ARMADO && intro_pulsado()) asig_saltar(&a, SDL_GetTicks());
            else if (ev == ASIG_EV_NADA) SDL_Delay(5);
        }
        if (a.tiene[k]) {
            char b[48];
            printf("%s", mandos_entrada_txt(&a.cap[k], b, sizeof b));
            for (int j = 0; j < k; j++)
                if (a.tiene[j] && asig_iguales(&a.cap[j], &a.cap[k]))
                    printf("  (¡ya asignada a %s!)", mandos_destino_nombre[asig_destino[j]]);
            putchar('\n');
        } else {
            printf("(sin asignar)\n");
        }
    }
    actor(-1, 0);
    /* el perfil */
    snprintf(nombre, sizeof nombre, "%.63s", o->perfil ? o->perfil : d.ident.nombre);
    asig_perfil(&a, nombre, &d.ident, NULL, &p);
    mandos_perfil_txt(&p, cuerpo, sizeof cuerpo);
    snprintf(cab, sizeof cab, "[perfil \"%s\"]", nombre);
    printf("\n%s\n%s", cab, cuerpo);
    {
        const char* r = o->fichero ? o->fichero : ruta_m;
        int otro = 0, rc = asig_guardar(r, nombre, cuerpo, o->jugador, &d.ident);
        if (rc == 1) fprintf(stderr, "no se puede escribir %s\n", r);
        if (rc) return 1;
        printf("\nEscrito en %s (solo la sección %s%s).\n", r, cab, o->jugador ? " y la del jugador" : "");
        /* comprobación: el fichero se lee sin errores y da el mismo perfil */
        rc = asig_comprobar(r, nombre, cuerpo, &d.ident, o->jugador, &otro);
        if (rc == 3) return fprintf(stderr, "comprobación: %s no se lee bien\n", r), 3;
        if (rc == 4) return fprintf(stderr, "comprobación: no está el perfil «%s»\n", nombre), 3;
        if (rc == 5) return fprintf(stderr, "comprobación: el perfil leído no es el escrito\n"), 3;
        if (otro) fprintf(stderr, "aviso: a este mando le toca otro perfil (uno anterior con prioridad: guid o jugador)\n");
        printf("Comprobado: el fichero se lee sin errores y da el mismo perfil.\n");
    }
    cerrar(&d);
    SDL_Quit();
    return 0;
}

/* ------------------------------------------------------------------ probar ---- */
static int cmd_probar(const Opciones* o) {
    EntradaConfig c;
    EntradaFila f;
    char ult[4][512] = {{0}};
    uint32_t motor[4] = {0, 0, 0, 0}, frames = (uint32_t)(o->segundos * 59.94);

    memset(&c, 0, sizeof c);
    c.mandos = o->fichero;
    c.ritmo = 1;
    c.pausa = 0;
    c.solo_virtuales = o->virtual_;
    if (entrada_sdl_iniciar(&c) != 0) return 1;
    if (o->virtual_ && !entrada_sdl_virtual_nuevo(0, &vjs)) return fprintf(stderr, "SDL_AttachVirtualJoystick: %s\n", SDL_GetError()), 1;
    printf("Probando %.0f s a 59,94 Hz con la misma ruta que el juego (fuente «vivo»): pulsa START para entrar en un puerto.\n",
           o->segundos);
    for (uint32_t fr = 0; fr < frames; fr++) {
        GcPad p[4];
        uint32_t at = entrada_sdl_fila(fr, motor, &f);
        gc_de_fila(&f, p);
        for (int k = 0; k < 4; k++) {
            char b[512], g[200];
            const Perfil* pf = NULL;
            const Identidad* id = entrada_sdl_puerto(k + 1, &pf);
            if (p[k].err) snprintf(b, sizeof b, "sin mando");
            else {
                linea_gc(NULL, &p[k], g, sizeof g);
                snprintf(b, sizeof b, "%s%s%s%s", id ? "«" : "(en reposo) ", id ? id->nombre : "", id ? "» " : "", g);
            }
            if (strcmp(b, ult[k]) != 0) {
                printf("f%-6u P%d %s\n", fr, k + 1, b);
                snprintf(ult[k], sizeof ult[k], "%s", b);
            }
        }
        for (int a = 0; a < A_NUM; a++)
            if (at & (1u << a)) printf("f%-6u atajo «%s»\n", fr, mandos_atajo_nombre[a]);
        fflush(stdout);
    }
    SDL_Quit();
    return 0;
}

static void uso(void) {
    fprintf(stderr,
            "uso: scon4-mando lista [--segundos S]\n"
            "     scon4-mando ver [S]\n"
            "     scon4-mando asignar [--fichero mandos.ini] [--perfil NOMBRE] [--mando N] [--jugador N] [--paso S] [--crudo]\n"
            "     scon4-mando probar [--fichero mandos.ini] [S]\n"
            "  (también `scon4-core mando …`; --virtual: un mando virtual de SDL, sin abrir los reales; docs/f7/mando-uso.md)\n");
}

int scon4_mando_main(int argc, char** argv) {
    Opciones o;
    memset(&o, 0, sizeof o);
    o.paso = 8.0;
    o.segundos = -1.0;
    if (argc < 2) return uso(), 2;
    o.orden = argv[1];
    for (int i = 2; i < argc; i++) {
        const char* a = argv[i];
        const char* v = i + 1 < argc ? argv[i + 1] : NULL;
        if (!strcmp(a, "--fichero") && v) o.fichero = v, i++;
        else if (!strcmp(a, "--perfil") && v) o.perfil = v, i++;
        else if (!strcmp(a, "--mando") && v) o.mando = atoi(v), i++;
        else if (!strcmp(a, "--jugador") && v) o.jugador = atoi(v), i++;
        else if (!strcmp(a, "--paso") && v) o.paso = atof(v), i++;
        else if (!strcmp(a, "--segundos") && v) o.segundos = atof(v), i++;
        else if (!strcmp(a, "--crudo")) o.crudo = 1;
        else if (!strcmp(a, "--virtual")) o.virtual_ = 1;
        else if (a[0] >= '0' && a[0] <= '9') o.segundos = atof(a);
        else return fprintf(stderr, "opción desconocida «%s»\n", a), uso(), 2;
    }
    if (!strcmp(o.orden, "lista")) {
        if (o.segundos < 0) o.segundos = 1.0;
        return cmd_lista(&o);
    }
    if (!strcmp(o.orden, "ver")) {
        if (o.segundos < 0) o.segundos = 30.0;
        return cmd_ver(&o);
    }
    if (!strcmp(o.orden, "asignar")) return cmd_asignar(&o);
    if (!strcmp(o.orden, "probar")) {
        if (o.segundos < 0) o.segundos = 30.0;
        return cmd_probar(&o);
    }
    uso();
    return 2;
}
