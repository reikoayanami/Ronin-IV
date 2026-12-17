/* RKO (12/11/26 18:40) — T7.21b (B): la máquina de estados de «asignar» (port/src/input/asignacion.h), compartida por `scon4-mando asignar` y
 * el asistente en pantalla, y lo que entrada_sdl le da al asistente (entrada_sdl.h, bloque T7.21b), sin hardware ni ventana:
 *   1. los pasos con un estado sintético y un reloj falso: reposo de 150 ms antes de armar, la primera entrada pasada de la
 *      mitad, lo que sigue pulsado del paso anterior no vale para el siguiente, saltar por tiempo y a mano, deshacer, repetir
 *      un paso, «ya asignada», en crudo (botón, hat, eje) y el perfil (stick entero, cruceta, analógicos, ajustes del perfil
 *      de antes);
 *   2. escribir y comprobar mandos.ini sin tocar el resto del fichero, y el aviso de «le toca otro perfil»;
 *   3. con un mando virtual de SDL por la fuente «vivo» (entrada_sdl): la lista de mandos, el estado, la captura (sin atajos
 *      ni toque de Back, su puerto en reposo), lo tragado hasta soltarlo todo, y la recarga en caliente del perfil (sigue en
 *      su puerto y juega con el perfil nuevo).
 * Argumento: carpeta para los mandos.ini de prueba. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#include "asignacion.h"
#include "entrada_sdl.h"

static int fallos;
#define CHECK(c)                                                                         \
    do {                                                                                 \
        if (!(c)) fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c), fallos++; \
    } while (0)

/* ------------------------------------------------------------------ 1. la máquina ---- */
static void reposo_gp(EstadoDisp* s) {
    memset(s, 0, sizeof(*s));
    s->gamepad = 1;
}

/* la entrada de gamepad `txt` pulsada a fondo (lo que haría el mando virtual) */
static void pulsa_gp(EstadoDisp* s, const char* txt) {
    Entrada e;
    reposo_gp(s);
    if (!txt || mandos_entrada_de_txt(txt, &e) != 0) return;
    if (e.tipo == E_GP_BOTON) s->gp_boton[e.idx] = 1;
    else if (e.tipo == E_GP_EJE) s->gp_eje[e.idx] = e.signo > 0 ? 32767 : -32768;
    else if (e.tipo == E_GP_GATILLO) s->gp_eje[e.idx] = 32767;
}

/* reposo 160 ms y la entrada: el paso queda capturado; devuelve el reloj */
static uint64_t un_paso(Asignacion* a, uint64_t t, const char* txt) {
    EstadoDisp s;
    const int k = a->paso;
    reposo_gp(&s);
    CHECK(asig_avanzar(a, &s, t) == ASIG_EV_NADA);
    CHECK(asig_avanzar(a, &s, t + 100) == ASIG_EV_NADA);
    CHECK(asig_avanzar(a, &s, t + 150) == ASIG_EV_ARMADO);
    CHECK(asig_restante_ms(a, t + 150) == a->paso_ms);
    CHECK(asig_avanzar(a, &s, t + 160) == ASIG_EV_NADA); /* armado y sin nada: espera */
    pulsa_gp(&s, txt);
    CHECK(asig_avanzar(a, &s, t + 200) == ASIG_EV_CAPTURADA);
    CHECK(a->tiene[k] && a->ultimo == k);
    return t + 300;
}

static const char* const CANON[ASIG_PASOS] = {"sur", "oeste", "este", "norte", "rb", "lt", "rt", "start",
                                              "izq.arriba", "izq.abajo", "izq.izquierda", "izq.derecha",
                                              "der.arriba", "der.abajo", "der.izquierda", "der.derecha"};
/* lo que escribe `scon4-mando asignar --virtual` con el mando virtual (port/tests/mando_asignar.py) */
static const char* const PERFIL_CANON =
    "dispositivo = 5343:0001\ntipo = gamepad\nA = sur\nB = oeste\nX = este\nY = norte\nZ = rb\nL = lt\nR = rt\nSTART = start\n"
    "stick.arriba = cruceta.arriba\nstick.abajo = cruceta.abajo\nstick.izquierda = cruceta.izquierda\n"
    "stick.derecha = cruceta.derecha\nstick = izq\nc = der\nL.analogico = lt\nR.analogico = rt\n"
    "zona_muerta = 5%\nsaturacion = 95%\nc.zona_muerta = 5%\nc.saturacion = 95%\ngatillo.click = 85%\numbral = 50%\n";

static void prueba_maquina(void) {
    Asignacion a;
    EstadoDisp s;
    Identidad id;
    Perfil p, base;
    char txt[4096];
    uint64_t t = 1000;

    memset(&id, 0, sizeof id);
    id.vid = 0x5343, id.pid = 1, id.tipo = TIPO_GAMEPAD;
    snprintf(id.nombre, sizeof id.nombre, "scon4 mando virtual 1");

    asig_empezar(&a, 1, 8000, t);
    CHECK(a.paso == 0 && a.fase == ASIG_REPOSO && a.ultimo == -1);
    /* algo pulsado de antes: no arma mientras no se suelte (ni con 30 % de stick) */
    pulsa_gp(&s, "start");
    CHECK(asig_avanzar(&a, &s, t) == ASIG_EV_NADA && asig_avanzar(&a, &s, t + 500) == ASIG_EV_NADA && a.fase == ASIG_REPOSO);
    reposo_gp(&s);
    s.gp_eje[GPE_IZQ_X] = 12000; /* > 30 %: todavía activo */
    CHECK(asig_avanzar(&a, &s, t + 600) == ASIG_EV_NADA && asig_avanzar(&a, &s, t + 900) == ASIG_EV_NADA && a.fase == ASIG_REPOSO);
    t = un_paso(&a, t + 1000, "sur");
    /* lo que sigue pulsado (el sur del paso A) no vale para B: hay que soltar */
    pulsa_gp(&s, "sur");
    CHECK(asig_avanzar(&a, &s, t) == ASIG_EV_NADA && asig_avanzar(&a, &s, t + 400) == ASIG_EV_NADA && a.fase == ASIG_REPOSO);
    /* B: tiempo agotado → sin asignar */
    reposo_gp(&s);
    asig_avanzar(&a, &s, t + 500);
    CHECK(asig_avanzar(&a, &s, t + 650) == ASIG_EV_ARMADO);
    CHECK(asig_restante_ms(&a, t + 650 + 3000) == 5000);
    CHECK(asig_avanzar(&a, &s, t + 650 + 8000) == ASIG_EV_SALTADO);
    CHECK(a.paso == 2 && !a.tiene[1] && a.ultimo == 1);
    /* deshacer: vuelve a B */
    CHECK(asig_deshacer(&a, t) == 1 && a.paso == 1 && a.fase == ASIG_REPOSO && !a.tiene[1]);
    t = un_paso(&a, t + 9000, "oeste");
    /* X saltado a mano (Intro / «saltar») y deshecho */
    asig_saltar(&a, t);
    CHECK(a.paso == 3 && !a.tiene[2]);
    CHECK(asig_deshacer(&a, t) == 1 && a.paso == 2);
    for (int k = 2; k < ASIG_PASOS; k++) t = un_paso(&a, t, CANON[k]);
    CHECK(a.fase == ASIG_FIN && a.paso == ASIG_PASOS);
    CHECK(asig_avanzar(&a, &s, t) == ASIG_EV_NADA); /* en FIN no hace nada */
    asig_perfil(&a, "virtual (asistente)", &id, NULL, &p);
    mandos_perfil_txt(&p, txt, sizeof txt);
    CHECK(strcmp(txt, PERFIL_CANON) == 0);
    if (strcmp(txt, PERFIL_CANON) != 0) fprintf(stderr, "perfil:\n%s---\nesperaba:\n%s", txt, PERFIL_CANON);
    /* repetir A con «oeste» (el de B): vuelve a FIN y avisa de la repetida */
    asig_repetir(&a, 0, t);
    CHECK(a.paso == 0 && a.fase == ASIG_REPOSO && !a.tiene[0]);
    t = un_paso(&a, t, "oeste");
    CHECK(a.fase == ASIG_FIN && a.ultimo == 0);
    CHECK(asig_repetida(&a, 0) == 1 && asig_repetida(&a, 1) == 0 && asig_repetida(&a, 2) == -1);
    /* deshacer desde FIN: el último paso (C derecha) */
    CHECK(asig_deshacer(&a, t) == 1 && a.paso == ASIG_PASOS - 1 && !a.tiene[ASIG_PASOS - 1]);
    t = un_paso(&a, t, "der.derecha");
    CHECK(a.fase == ASIG_FIN);
    /* stick con una dirección de otro stick: no se junta (se queda en direcciones) */
    asig_repetir(&a, 9, t);
    t = un_paso(&a, t, "der.abajo");
    asig_perfil(&a, "x", &id, NULL, &p);
    CHECK(p.nasig[D_STICK] == 0 && p.nasig[D_STICK_ABAJO] == 1 && p.asig[D_STICK_ABAJO][0].tipo == E_GP_EJE && p.nasig[D_C] == 1);
    /* con el perfil de antes: sus ajustes y su filtro (VID:PID + serie) se conservan */
    mandos_perfil_vacio(&base, "Qanba", TIPO_GAMEPAD);
    base.filtro.tiene_vidpid = 1, base.filtro.vid = 0x5343, base.filtro.pid = 1;
    snprintf(base.filtro.serie, sizeof base.filtro.serie, "04F1B2D");
    snprintf(id.serie, sizeof id.serie, "04F1B2D");
    base.zona_muerta = 0.07, base.c_zona_muerta = 0.07, base.socd = 1, base.umbral = 0.4;
    asig_perfil(&a, "Qanba", &id, &base, &p);
    mandos_perfil_txt(&p, txt, sizeof txt);
    CHECK(strstr(txt, "serie = 04F1B2D\n") && strstr(txt, "zona_muerta = 7%\n") && strstr(txt, "c.zona_muerta = 7%\n") &&
          strstr(txt, "umbral = 40%\n") && strstr(txt, "socd = ultimo\n") && strstr(txt, "A = oeste\n"));
    /* un filtro que no casa con el dispositivo no se conserva */
    base.filtro.pid = 2;
    asig_perfil(&a, "Qanba", &id, &base, &p);
    CHECK(!p.filtro.serie[0] && p.filtro.pid == 1);

    /* en crudo: botón, hat y medio eje respecto al reposo (un gatillo que reposa en −32768) */
    {
        EstadoDisp c;
        Entrada e;
        memset(&c, 0, sizeof c);
        c.nbotones = 12, c.nhats = 1, c.nejes = 4;
        c.js_reposo[2] = -32768, c.js_eje[2] = -32768;
        CHECK(!asig_capturar(&c, 0, &e));
        c.js_hat[0] = 4;
        CHECK(asig_capturar(&c, 0, &e) && e.tipo == E_JS_HAT && e.idx == 0 && e.idx2 == 4);
        c.js_hat[0] = 0, c.js_eje[2] = 100;
        CHECK(asig_capturar(&c, 0, &e) && e.tipo == E_JS_EJE && e.idx == 2 && e.signo == 1);
        c.js_boton[7] = 1;
        CHECK(asig_capturar(&c, 0, &e) && e.tipo == E_JS_BOTON && e.idx == 7);
        /* con la API de gamepad, Guide no cuenta */
        reposo_gp(&s);
        s.gp_boton[GPB_GUIDE] = 1;
        CHECK(!asig_capturar(&s, 1, &e));
    }
}

/* ------------------------------------------------------------------ 2. el fichero ---- */
static char* leer(const char* ruta) {
    FILE* f = fopen(ruta, "rb");
    char* b;
    long n;
    if (!f) return NULL;
    fseek(f, 0, SEEK_END), n = ftell(f), fseek(f, 0, SEEK_SET);
    b = (char*)calloc(1, (size_t)n + 1);
    if (fread(b, 1, (size_t)n, f) != (size_t)n) b[0] = 0;
    fclose(f);
    return b;
}

static void escribir(const char* ruta, const char* txt) {
    FILE* f = fopen(ruta, "wb");
    if (!f) return;
    fputs(txt, f);
    fclose(f);
}

static void prueba_fichero(const char* dir) {
    char ini[1024], cuerpo[4096];
    Identidad id;
    char* t;
    int otro = -1;
    static const char* previo = "# RKO — mandos.ini de test_asignacion: estas líneas tienen que quedar igual\n"
                                "[general]\nsocd = neutro   # comentario en línea\n\n"
                                "[perfil \"otro\"]\ndispositivo = 1234:5678\nA = sur\n\n# --- jugadores ---\n";
    memset(&id, 0, sizeof id);
    id.vid = 0x5343, id.pid = 1, id.tipo = TIPO_GAMEPAD;
    snprintf(ini, sizeof ini, "%s/fichero.ini", dir);
    escribir(ini, previo);
    snprintf(cuerpo, sizeof cuerpo, "%s", PERFIL_CANON);
    CHECK(asig_guardar(ini, "virtual (asistente)", cuerpo, 1, &id) == 0);
    t = leer(ini);
    CHECK(t && strncmp(t, previo, strlen(previo)) == 0);
    CHECK(t && strstr(t, "[perfil \"virtual (asistente)\"]\ndispositivo = 5343:0001\n") && strstr(t, "[jugador.1]\ndispositivo = 5343:0001\n"));
    free(t);
    CHECK(asig_comprobar(ini, "virtual (asistente)", cuerpo, &id, 1, &otro) == 0 && otro == 0);
    CHECK(asig_comprobar(ini, "no está", cuerpo, &id, 1, &otro) == 4);
    CHECK(asig_comprobar(ini, "otro", cuerpo, &id, 1, &otro) == 5);
    /* reescribir el mismo perfil otra vez: igual (una sola sección) */
    CHECK(asig_guardar(ini, "virtual (asistente)", cuerpo, 0, &id) == 0);
    t = leer(ini);
    {
        int n = 0;
        for (const char* q = t; q && (q = strstr(q, "[perfil \"virtual (asistente)\"]")); q++) n++;
        CHECK(n == 1);
    }
    free(t);
    /* con [jugador.1] perfil = "otro", al mando del puerto 1 le toca otro: aviso */
    CHECK(asig_guardar(ini, "virtual (asistente)", cuerpo, 0, &id) == 0);
    {
        FILE* f = fopen(ini, "ab");
        if (f) fputs("\n[jugador.2]\nperfil = \"otro\"\n", f), fclose(f);
    }
    CHECK(asig_comprobar(ini, "virtual (asistente)", cuerpo, &id, 2, &otro) == 0 && otro == 1);
    CHECK(asig_comprobar(ini, "virtual (asistente)", cuerpo, &id, 1, &otro) == 0 && otro == 0);
    /* un fichero que no se lee bien */
    escribir(ini, "[perfil \"virtual (asistente)\"]\nesto no vale\n");
    CHECK(asig_comprobar(ini, "virtual (asistente)", cuerpo, &id, 0, &otro) == 3);
}

/* ------------------------------------------------------------------ 3. con entrada_sdl ---- */
static uint32_t frame, atajos;
static GcPad P[4];
static void fila(void) {
    EntradaFila f;
    static const uint32_t motor[4] = {0, 0, 0, 0};
    atajos = entrada_sdl_fila(frame++, motor, &f);
    gc_de_fila(&f, P);
}

static void boton(SDL_Joystick* j, int b, int v) { SDL_SetJoystickVirtualButton(j, b, v != 0); }

static void prueba_entrada_sdl(const char* dir) {
    char ini[1024];
    EntradaConfig c;
    EntradaSdlDisp ds[8];
    EstadoDisp est;
    Perfil pf;
    SDL_Joystick* vj = NULL;
    SDL_JoystickID id;
    int n;

    snprintf(ini, sizeof ini, "%s/vivo.ini", dir);
    escribir(ini, "# RKO — mandos.ini de test_asignacion (vivo): sin perfil para el virtual al empezar\n[general]\nsocd = neutro\n");
    memset(&c, 0, sizeof c);
    c.mandos = ini;
    c.ritmo = 0, c.pausa = 0, c.solo_virtuales = 1, c.silencio = 1; /* sin pausa: un toque de Back sale como flanco */
    CHECK(entrada_sdl_iniciar(&c) == 0);
    id = entrada_sdl_virtual_nuevo(0, &vj);
    CHECK(id != 0);
    fila();
    n = entrada_sdl_dispositivos(ds, 8);
    CHECK(n == 1 && ds[0].id == id && ds[0].virtual_ && ds[0].gamepad && ds[0].puerto == 0 && !ds[0].perfil_fichero &&
          !strcmp(ds[0].perfil, "virtual") && ds[0].ident.vid == 0x5343);
    /* START: puerto 1 */
    boton(vj, SDL_GAMEPAD_BUTTON_START, 1), fila();
    boton(vj, SDL_GAMEPAD_BUTTON_START, 0), fila();
    n = entrada_sdl_dispositivos(ds, 8);
    CHECK(n == 1 && ds[0].puerto == 1);
    boton(vj, SDL_GAMEPAD_BUTTON_SOUTH, 1), fila();
    CHECK(P[0].err == 0 && (P[0].boton & GC_A));
    CHECK(entrada_sdl_estado_de(id, &est, &pf) && est.gamepad && est.gp_boton[GPB_SUR] && !strcmp(pf.nombre, "virtual"));
    boton(vj, SDL_GAMEPAD_BUTTON_SOUTH, 0), fila();
    /* lo tiene el asistente: el toque de Back no es la pausa; lo pulsado no llega al juego; START no hace nada */
    entrada_sdl_capturar(id);
    CHECK(entrada_sdl_del_asistente_id(id));
    boton(vj, SDL_GAMEPAD_BUTTON_BACK, 1), fila();
    CHECK(atajos == 0);
    boton(vj, SDL_GAMEPAD_BUTTON_BACK, 0), fila();
    CHECK(atajos == 0);
    boton(vj, SDL_GAMEPAD_BUTTON_SOUTH, 1), fila();
    CHECK(P[0].err == 0 && P[0].boton == 0);
    CHECK(entrada_sdl_estado_de(id, &est, NULL) && est.gp_boton[GPB_SUR]); /* el asistente sí lo ve */
    /* lo suelta con el sur pulsado: tragado hasta soltarlo todo (también el toque de Back a medias) */
    boton(vj, SDL_GAMEPAD_BUTTON_BACK, 1), fila();
    entrada_sdl_capturar(0);
    fila();
    CHECK(entrada_sdl_del_asistente_id(id) && P[0].boton == 0 && atajos == 0);
    boton(vj, SDL_GAMEPAD_BUTTON_BACK, 0), fila();
    CHECK(atajos == 0 && P[0].boton == 0); /* el sur sigue pulsado: nada */
    boton(vj, SDL_GAMEPAD_BUTTON_SOUTH, 0), fila();
    CHECK(!entrada_sdl_del_asistente_id(id) && atajos == 0);
    boton(vj, SDL_GAMEPAD_BUTTON_SOUTH, 1), fila();
    CHECK(P[0].boton & GC_A);
    boton(vj, SDL_GAMEPAD_BUTTON_SOUTH, 0), fila();
    /* un toque de Back normal vuelve a ser la pausa */
    boton(vj, SDL_GAMEPAD_BUTTON_BACK, 1), fila();
    boton(vj, SDL_GAMEPAD_BUTTON_BACK, 0), fila();
    CHECK(atajos & (1u << A_PAUSA));
    /* recarga en caliente: el perfil nuevo (A = oeste) sin moverlo del puerto 1 */
    escribir(ini, "# RKO — mandos.ini de test_asignacion (vivo): ahora con perfil\n[general]\nsocd = neutro\n\n"
                  "[perfil \"nuevo\"]\ndispositivo = 5343:0001\ntipo = gamepad\nA = oeste\nB = sur\nSTART = start\nstick = izq\n");
    CHECK(entrada_sdl_recargar_mandos() == 0);
    n = entrada_sdl_dispositivos(ds, 8);
    CHECK(n == 1 && ds[0].puerto == 1 && ds[0].perfil_fichero && !strcmp(ds[0].perfil, "nuevo"));
    {
        const Perfil* q = NULL;
        CHECK(entrada_sdl_puerto(1, &q) && q && !strcmp(q->nombre, "nuevo"));
    }
    boton(vj, SDL_GAMEPAD_BUTTON_WEST, 1), fila();
    CHECK(P[0].boton & GC_A);
    boton(vj, SDL_GAMEPAD_BUTTON_WEST, 0), boton(vj, SDL_GAMEPAD_BUTTON_SOUTH, 1), fila();
    CHECK((P[0].boton & GC_B) && !(P[0].boton & GC_A));
    boton(vj, SDL_GAMEPAD_BUTTON_SOUTH, 0), fila();
    /* el actor de las pruebas: lo canónico, o SCON4_ASIGNAR_PULSA */
    CHECK(!strcmp(asig_virtual_entrada(0), "sur") && !strcmp(asig_virtual_entrada(15), "der.derecha") && !asig_virtual_entrada(16));
    asig_virtual_actuar(vj, 1, 1), fila();
    CHECK(entrada_sdl_estado_de(id, &est, NULL) && est.gp_boton[GPB_OESTE]);
    asig_virtual_actuar(vj, 5, 1), fila();
    CHECK(entrada_sdl_estado_de(id, &est, NULL) && !est.gp_boton[GPB_OESTE] && est.gp_eje[GPE_LT] > 30000);
    asig_virtual_actuar(vj, -1, 0), fila();
    CHECK(entrada_sdl_estado_de(id, &est, NULL) && !mandos_algo_activo(&est, 0.3));
    CHECK(entrada_sdl_virtual_js(0) == NULL); /* sin SCON4_MANDO_VIRTUAL no hay mandos virtuales «de tabla» */
    SDL_Quit();
}

int main(int argc, char** argv) {
    const char* dir = argc > 1 ? argv[1] : "prueba_asignacion";
    mkdir(dir, 0777);
    unsetenv("SCON4_ASIGNAR_PULSA");
    prueba_maquina();
    prueba_fichero(dir);
    prueba_entrada_sdl(dir);
    printf("asignacion: %s (%d fallos)\n", fallos ? "FALLA" : "OK", fallos);
    return fallos ? 1 : 0;
}
