/* RKO (22/10/26 20:31) — T7.3: la fuente «vivo» (port/src/input/entrada_sdl.c) con mandos virtuales de SDL3, sin
 * hardware ni ventana: altas, «el primero que pulse START» (y que ese START no llegue al juego), puertos fijos de
 * mandos.ini, perfiles (gamepad y en crudo con hat y ejes), SOCD, Back+Start, desconexión (el puerto sigue conectado y en
 * reposo) y vuelta. No abre los mandos reales (solo_virtuales). Argumento: carpeta para el mandos.ini de prueba.
 * T7.4: las pruebas de siempre ponen pausa = back+start en su mandos.ini (con la espera de START); el modo «toque» prueba la
 * pausa de serie (toque de Back) con la pausa de verdad. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#include "entrada_sdl.h"

static int fallos;
#define CHECK(c)                                                                         \
    do {                                                                                 \
        if (!(c)) fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c), fallos++; \
    } while (0)

static uint32_t frame;
static uint32_t motor[4];
static GcPad P[4];
static uint32_t atajos;

static void paso(void) {
    EntradaFila f;
    atajos = entrada_sdl_fila(frame++, motor, &f);
    gc_de_fila(&f, P);
}

static void suelta(SDL_Joystick* j, int nb, int ne) {
    for (int b = 0; b < nb; b++) SDL_SetJoystickVirtualButton(j, b, false);
    for (int a = 0; a < ne; a++) SDL_SetJoystickVirtualAxis(j, a, a >= SDL_GAMEPAD_AXIS_LEFT_TRIGGER && nb > 12 ? -32768 : 0);
}

/* RKO (22/10/26 20:37) — T7.3: la pausa del port (atajo Back+Start, avance con Back+RB y desconexión). El bucle de la
 * pausa no vuelve hasta que llega otra pulsación o vuelve el mando: un temporizador de SDL (otro hilo) hace de usuario. */
static SDL_Joystick* vp;
static int guion_t, tic;
static Uint32 SDLCALL usuario(void* ud, SDL_TimerID id, Uint32 iv) {
    (void)ud, (void)id;
    tic++;
    switch (guion_t) {
    case 1: /* soltar y volver a pulsar Back+Start: sigue */
    case 2: /* soltar y pulsar Back+RB: avanza un frame */
        if (tic == 1) suelta(vp, SDL_GAMEPAD_BUTTON_DPAD_RIGHT + 1, 6);
        if (tic == 2) {
            SDL_SetJoystickVirtualButton(vp, SDL_GAMEPAD_BUTTON_BACK, true);
            SDL_SetJoystickVirtualButton(vp, guion_t == 1 ? SDL_GAMEPAD_BUTTON_START : SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER, true);
            return 0;
        }
        return iv;
    case 3: /* el mando vuelve */
        entrada_sdl_virtual_nuevo(0, &vp);
        return 0;
    case 4: /* T7.3 (rev-entrada): Back+Start en el mando del puerto 1 (ya suelto): sigue sin el que se fue */
        SDL_SetJoystickVirtualButton(vp, SDL_GAMEPAD_BUTTON_BACK, true);
        SDL_SetJoystickVirtualButton(vp, SDL_GAMEPAD_BUTTON_START, true);
        return 0;
    case 5: /* T7.4: toque de Back (pulsar y soltar): sigue */
        SDL_SetJoystickVirtualButton(vp, SDL_GAMEPAD_BUTTON_BACK, tic == 1);
        return tic == 1 ? iv : 0;
    case 6: /* T7.4: en la pausa, Back+RB (avance); después soltar (sin toque) y un toque de Back (sigue) */
        if (tic == 1) {
            SDL_SetJoystickVirtualButton(vp, SDL_GAMEPAD_BUTTON_BACK, true);
            SDL_SetJoystickVirtualButton(vp, SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER, true);
        }
        if (tic == 2) suelta(vp, SDL_GAMEPAD_BUTTON_DPAD_RIGHT + 1, 6);
        if (tic == 3) SDL_SetJoystickVirtualButton(vp, SDL_GAMEPAD_BUTTON_BACK, true);
        if (tic == 4) SDL_SetJoystickVirtualButton(vp, SDL_GAMEPAD_BUTTON_BACK, false);
        return tic < 4 ? iv : 0;
    case 7: /* T7.4: en la pausa, RB solo (en_pausa:rb): avance; mantenerlo no avanza más; soltar y un toque de Back sigue */
        if (tic == 1) SDL_SetJoystickVirtualButton(vp, SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER, true);
        if (tic == 3) SDL_SetJoystickVirtualButton(vp, SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER, false);
        if (tic == 4) SDL_SetJoystickVirtualButton(vp, SDL_GAMEPAD_BUTTON_BACK, true);
        if (tic == 5) SDL_SetJoystickVirtualButton(vp, SDL_GAMEPAD_BUTTON_BACK, false);
        return tic < 5 ? iv : 0;
    }
    return 0;
}
/* T7.3 (rev-entrada): reserva para que la prueba no se cuelgue si la pausa no sigue sola */
static Uint32 SDLCALL reserva(void* ud, SDL_TimerID id, Uint32 iv) {
    (void)ud, (void)id, (void)iv;
    SDL_SetJoystickVirtualButton(vp, SDL_GAMEPAD_BUTTON_BACK, true);
    SDL_SetJoystickVirtualButton(vp, SDL_GAMEPAD_BUTTON_START, true);
    return 0;
}

static Uint64 paso_ms(int caso) {
    Uint64 t = SDL_GetTicks();
    guion_t = caso, tic = 0;
    if (caso) SDL_AddTimer(100, usuario, NULL);
    paso();
    return SDL_GetTicks() - t;
}

static int prueba_pausa(const char* carpeta) {
    char ini[1024];
    FILE* f;
    EntradaConfig c;
    SDL_JoystickID id;
    Uint64 ms;

    snprintf(ini, sizeof ini, "%s/pausa.ini", carpeta);
    f = fopen(ini, "w");
    fputs("# RKO — mandos.ini de test_entrada_sdl (pausa)\n[general]\npausa_al_desconectar = si\n"
          "[atajos]\npausa = tecla:F1 | back+start\n", f); /* T7.4: la de serie es toque:back (modo «toque») */
    fclose(f);
    memset(&c, 0, sizeof c);
    c.mandos = ini;
    c.ritmo = 0, c.pausa = 1, c.solo_virtuales = 1;
    CHECK(entrada_sdl_iniciar(&c) == 0);
    id = entrada_sdl_virtual_nuevo(0, &vp);
    paso();
    SDL_SetJoystickVirtualButton(vp, SDL_GAMEPAD_BUTTON_START, true);
    paso();
    suelta(vp, SDL_GAMEPAD_BUTTON_DPAD_RIGHT + 1, 6);
    paso();
    CHECK(entrada_sdl_puerto(1, NULL) != NULL);
    /* Back+Start: pausa; el «usuario» suelta y vuelve a pulsar Back+Start a los ~200 ms */
    SDL_SetJoystickVirtualButton(vp, SDL_GAMEPAD_BUTTON_BACK, true);
    SDL_SetJoystickVirtualButton(vp, SDL_GAMEPAD_BUTTON_START, true);
    ms = paso_ms(1);
    CHECK(ms >= 150 && !entrada_sdl_pausado() && P[0].boton == 0);
    suelta(vp, SDL_GAMEPAD_BUTTON_DPAD_RIGHT + 1, 6);
    CHECK(paso_ms(0) < 100);
    /* pausa y avance de un frame (Back+RB): vuelve con un frame y el siguiente vuelve a quedarse en pausa */
    SDL_SetJoystickVirtualButton(vp, SDL_GAMEPAD_BUTTON_BACK, true);
    SDL_SetJoystickVirtualButton(vp, SDL_GAMEPAD_BUTTON_START, true);
    ms = paso_ms(2);
    CHECK(ms >= 150 && !(P[0].boton & GC_Z)); /* RB con Back pulsado no es Z */
    ms = paso_ms(1);
    CHECK(ms >= 150);
    suelta(vp, SDL_GAMEPAD_BUTTON_DPAD_RIGHT + 1, 6);
    paso();
    /* desconexión: el puerto 1 sigue conectado y en reposo y el port se pausa hasta que el mando vuelve */
    CHECK(SDL_DetachVirtualJoystick(id));
    ms = paso_ms(3);
    CHECK(ms >= 80 && P[0].err == 0 && P[0].boton == 0 && entrada_sdl_puerto(1, NULL) != NULL);
    /* RKO (22/10/26 21:10) — T7.3 (rev-entrada): con OTRO puerto esperando a su mando (el 2 se fue y se siguió sin él con
     * Back+Start), la pausa por la desconexión del 1 sigue sola cuando vuelve el del 1. Antes solo seguía sola cuando
     * volvían todos y hacía falta Back+Start (la reserva lo pulsa a los 1500 ms para que la prueba no se cuelgue). */
    {
        SDL_Joystick* v2;
        SDL_JoystickID id2 = entrada_sdl_virtual_nuevo(1, &v2);
        SDL_TimerID r;
        CHECK(id2 != 0);
        paso();
        SDL_SetJoystickVirtualButton(v2, SDL_GAMEPAD_BUTTON_START, true);
        paso();
        suelta(v2, SDL_GAMEPAD_BUTTON_DPAD_RIGHT + 1, 6);
        paso();
        CHECK(entrada_sdl_puerto(2, NULL) != NULL);
        CHECK(SDL_DetachVirtualJoystick(id2));
        ms = paso_ms(4); /* pausa; Back+Start a los 100 ms: sigue sin él */
        CHECK(ms >= 80 && ms < 1000 && entrada_sdl_puerto(2, NULL) == NULL && P[1].err == 0);
        suelta(vp, SDL_GAMEPAD_BUTTON_DPAD_RIGHT + 1, 6);
        paso();
        CHECK(SDL_DetachVirtualJoystick(SDL_GetJoystickID(vp)));
        r = SDL_AddTimer(1500, reserva, NULL);
        ms = paso_ms(3); /* pausa; el del puerto 1 vuelve a los 100 ms */
        SDL_RemoveTimer(r);
        CHECK(ms >= 80 && ms < 1000 && entrada_sdl_puerto(1, NULL) != NULL && entrada_sdl_puerto(2, NULL) == NULL);
    }
    SDL_Quit();
    if (fallos) {
        fprintf(stderr, "test_entrada_sdl pausa: %d fallos\n", fallos);
        return 1;
    }
    printf("test_entrada_sdl pausa: OK (%u frames)\n", frame);
    return 0;
}

/* RKO (23/10/26 16:21) — T7.4: la pausa de serie, un toque de Back (sin [atajos] en el mandos.ini). No se dispara al pulsar
 * Back, sí al soltarlo; Back+RB y Back+A no pausan al soltar; en la pausa, Back+RB avanza y un toque sigue; START llega al
 * momento (no hay atajo back+start: sin espera). */
static int prueba_toque(const char* carpeta) {
    char ini[1024];
    FILE* f;
    EntradaConfig c;
    Uint64 ms;

    snprintf(ini, sizeof ini, "%s/toque.ini", carpeta);
    f = fopen(ini, "w");
    fputs("# RKO — mandos.ini de test_entrada_sdl (toque): atajos de serie\n", f);
    fclose(f);
    memset(&c, 0, sizeof c);
    c.mandos = ini;
    c.ritmo = 0, c.pausa = 1, c.solo_virtuales = 1;
    CHECK(entrada_sdl_iniciar(&c) == 0);
    /* RKO (12/11/26 20:28) — T7.21b (sesión): el toque de Back es ahora «menu»; sin menú registrado (aquí), entrada_sdl lo trata como la pausa */
    CHECK(entrada_sdl_mandos()->natajos[A_MENU] == 3 && entrada_sdl_mandos()->atajos[A_MENU][2].toque);
    entrada_sdl_virtual_nuevo(0, &vp);
    paso();
    SDL_SetJoystickVirtualButton(vp, SDL_GAMEPAD_BUTTON_START, true);
    paso();
    suelta(vp, SDL_GAMEPAD_BUTTON_DPAD_RIGHT + 1, 6);
    paso();
    CHECK(entrada_sdl_puerto(1, NULL) != NULL);
    SDL_SetJoystickVirtualButton(vp, SDL_GAMEPAD_BUTTON_START, true);
    paso();
    CHECK(P[0].boton == GC_START); /* sin back+start, START no espera */
    suelta(vp, SDL_GAMEPAD_BUTTON_DPAD_RIGHT + 1, 6);
    paso();
    /* pulsar Back: nada; soltarlo: pausa; el «usuario» da otro toque a los ~100-200 ms: sigue */
    SDL_SetJoystickVirtualButton(vp, SDL_GAMEPAD_BUTTON_BACK, true);
    CHECK(paso_ms(0) < 100 && atajos == 0 && P[0].boton == 0);
    SDL_SetJoystickVirtualButton(vp, SDL_GAMEPAD_BUTTON_BACK, false);
    ms = paso_ms(5);
    CHECK(ms >= 150 && ms < 1000 && !entrada_sdl_pausado());
    CHECK(paso_ms(0) < 100);
    /* Back+RB y soltar: avance (fuera de la pausa no hace nada) y sin pausa al soltar Back */
    SDL_SetJoystickVirtualButton(vp, SDL_GAMEPAD_BUTTON_BACK, true);
    SDL_SetJoystickVirtualButton(vp, SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER, true);
    CHECK(paso_ms(0) < 100 && (atajos & (1u << A_AVANCE)) && !(P[0].boton & GC_Z));
    suelta(vp, SDL_GAMEPAD_BUTTON_DPAD_RIGHT + 1, 6);
    CHECK(paso_ms(0) < 100 && !(atajos & (1u << A_PAUSA)));
    /* Back con A a la vez y soltar: tampoco es un toque */
    SDL_SetJoystickVirtualButton(vp, SDL_GAMEPAD_BUTTON_BACK, true);
    paso();
    SDL_SetJoystickVirtualButton(vp, SDL_GAMEPAD_BUTTON_SOUTH, true);
    paso();
    suelta(vp, SDL_GAMEPAD_BUTTON_DPAD_RIGHT + 1, 6);
    CHECK(paso_ms(0) < 100 && !(atajos & (1u << A_PAUSA)));
    /* en la pausa: Back+RB avanza un frame, soltar no sigue, un toque sí */
    SDL_SetJoystickVirtualButton(vp, SDL_GAMEPAD_BUTTON_BACK, true);
    paso();
    SDL_SetJoystickVirtualButton(vp, SDL_GAMEPAD_BUTTON_BACK, false);
    ms = paso_ms(6); /* pausa; Back+RB a los ~100 ms: avance */
    CHECK(ms >= 80 && ms < 1000);
    {
        Uint64 t = SDL_GetTicks();
        paso(); /* vuelve a la pausa; soltar (tic 2) no sigue; el toque (tics 3-4) sí */
        ms = SDL_GetTicks() - t;
    }
    CHECK(ms >= 150 && ms < 1500 && !entrada_sdl_pausado());
    /* RKO (23/10/26 16:23) — T7.4: en la pausa, RB solo avanza un frame (para el Obsidian, que no puede mantener Back con otro
     * botón) y ese frame no lleva Z; con RB mantenido, la pausa siguiente no vuelve a avanzar sola */
    suelta(vp, SDL_GAMEPAD_BUTTON_DPAD_RIGHT + 1, 6);
    paso();
    SDL_SetJoystickVirtualButton(vp, SDL_GAMEPAD_BUTTON_BACK, true);
    paso();
    SDL_SetJoystickVirtualButton(vp, SDL_GAMEPAD_BUTTON_BACK, false);
    ms = paso_ms(7); /* toque → pausa; RB a los ~100 ms: avance */
    CHECK(ms >= 80 && ms < 1000 && !(P[0].boton & GC_Z));
    {
        Uint64 t = SDL_GetTicks();
        paso(); /* otra vez en pausa con RB pulsado: no avanza; RB suelto (tic 3) y toque de Back (tics 4-5): sigue */
        ms = SDL_GetTicks() - t;
    }
    CHECK(ms >= 250 && ms < 1500 && !(P[0].boton & GC_Z) && !entrada_sdl_pausado());
    SDL_Quit();
    if (fallos) {
        fprintf(stderr, "test_entrada_sdl toque: %d fallos\n", fallos);
        return 1;
    }
    printf("test_entrada_sdl toque: OK (%u frames)\n", frame);
    return 0;
}

/* RKO (11/11/26 20:07) — T7.21a (B): varios oyentes (entrada_sdl_registrar_visor / _oyente: el visor 2D y la capa de interfaz de la ventana),
 * el «nada» de SCON4_MANDO_ATAJOS (una vuelta más de pausa) y las tarjetas del mando (entrada_sdl_tarjetas: espera START, jugando,
 * desconectado). Sin temporizadores: la pausa la abren y la cierran los atajos del guion. */
typedef struct Oyente {
    int n_atajos, n_pausa, datos_en_pausa, pausa_fuera, desconectado_visto;
    uint32_t ult_frame;
} Oyente;
static Oyente oy[2];
static void oy_atajos(Oyente* o, uint32_t f, int en_pausa) {
    o->n_atajos++;
    if (en_pausa && (f & (1u << A_DATOS))) o->datos_en_pausa++;
    if (!en_pausa && (f & (1u << A_PAUSA))) o->pausa_fuera++;
}
static void oy_pausa(Oyente* o, uint32_t fr) {
    EntradaSdlTarjeta t[4];
    o->n_pausa++;
    o->ult_frame = fr;
    entrada_sdl_tarjetas(t);
    if (t[1].estado == ENTRADA_SDL_TARJETA_DESCONECTADO) o->desconectado_visto++;
}
static void oy0_atajos(uint32_t f, int p) { oy_atajos(&oy[0], f, p); }
static void oy0_pausa(uint32_t fr) { oy_pausa(&oy[0], fr); }
static void oy1_atajos(uint32_t f, int p) { oy_atajos(&oy[1], f, p); }
static void oy1_pausa(uint32_t fr) { oy_pausa(&oy[1], fr); }

static int prueba_oyentes(const char* carpeta) {
    static const EntradaSdlVisor o0 = {oy0_atajos, oy0_pausa}, o1 = {oy1_atajos, oy1_pausa};
    const int NB = SDL_GAMEPAD_BUTTON_DPAD_RIGHT + 1;
    char ini[1024];
    FILE* f;
    EntradaConfig c;
    EntradaSdlTarjeta t[4];
    SDL_Joystick *v1, *v2;
    SDL_JoystickID id2;

    snprintf(ini, sizeof ini, "%s/oyentes.ini", carpeta);
    f = fopen(ini, "w");
    fputs("# RKO — mandos.ini de test_entrada_sdl (oyentes)\n[general]\npausa_al_desconectar = si\n"
          "[perfil \"Uno\"]\ndispositivo = 5343:0001\ntipo = gamepad\nA = sur\nSTART = start\n"
          "[perfil \"Dos con eñe\"]\ndispositivo = 5343:0002\ntipo = gamepad\nA = sur\nSTART = start\n", f);
    fclose(f);
    setenv("SCON4_MANDO_ATAJOS", "7:pausa,7:nada,7:nada,7:datos,7:pausa,12:nada,12:pausa", 1);
    memset(&c, 0, sizeof c);
    c.mandos = ini;
    c.ritmo = 0, c.pausa = 1, c.solo_virtuales = 1, c.silencio = 1;
    CHECK(entrada_sdl_iniciar(&c) == 0);
    entrada_sdl_registrar_visor(&o0);
    entrada_sdl_registrar_oyente(&o1, 1u << A_PANTALLA);
    entrada_sdl_registrar_visor(&o0); /* dos veces el mismo: una sola */
    paso(); /* frame 0: nadie */
    entrada_sdl_tarjetas(t);
    CHECK(t[0].estado == ENTRADA_SDL_TARJETA_NADA && t[1].estado == ENTRADA_SDL_TARJETA_NADA &&
          t[2].estado == ENTRADA_SDL_TARJETA_NADA && t[3].estado == ENTRADA_SDL_TARJETA_NADA);
    CHECK(entrada_sdl_virtual_nuevo(0, &v1) != 0);
    paso(); /* 1: el virtual 1 espera START: tomaría el puerto 1 */
    entrada_sdl_tarjetas(t);
    CHECK(t[0].estado == ENTRADA_SDL_TARJETA_ESPERA && !strcmp(t[0].perfil, "Uno") && !strncmp(t[0].dispositivo, "scon4 mando virtual 1", 21));
    CHECK(t[0].tipo == TIPO_GAMEPAD && t[1].estado == ENTRADA_SDL_TARJETA_NADA);
    SDL_SetJoystickVirtualButton(v1, SDL_GAMEPAD_BUTTON_START, true);
    paso(); /* 2 */
    entrada_sdl_tarjetas(t);
    CHECK(t[0].estado == ENTRADA_SDL_TARJETA_MANDO && !strcmp(t[0].perfil, "Uno"));
    suelta(v1, NB, 6);
    paso(); /* 3 */
    id2 = entrada_sdl_virtual_nuevo(1, &v2);
    CHECK(id2 != 0);
    paso(); /* 4: el virtual 2 espera en el primer puerto libre, el 2 */
    entrada_sdl_tarjetas(t);
    CHECK(t[0].estado == ENTRADA_SDL_TARJETA_MANDO && t[1].estado == ENTRADA_SDL_TARJETA_ESPERA && !strcmp(t[1].perfil, "Dos con eñe"));
    SDL_SetJoystickVirtualButton(v2, SDL_GAMEPAD_BUTTON_START, true);
    paso(); /* 5 */
    suelta(v2, NB, 6);
    paso(); /* 6 */
    entrada_sdl_tarjetas(t);
    CHECK(t[1].estado == ENTRADA_SDL_TARJETA_MANDO && t[2].estado == ENTRADA_SDL_TARJETA_NADA);
    CHECK(oy[0].n_pausa == 0 && oy[1].n_pausa == 0 && oy[0].n_atajos == 7 && oy[1].n_atajos == 7);
    /* 7: la pausa del guion: cuatro vueltas (nada, nada, datos, pausa) y los dos oyentes las ven todas */
    paso();
    CHECK((atajos & (1u << A_PAUSA)) && !entrada_sdl_pausado());
    for (int k = 0; k < 2; k++) {
        CHECK(oy[k].n_pausa == 4 && oy[k].ult_frame == 7 && oy[k].datos_en_pausa == 1 && oy[k].pausa_fuera == 1);
        CHECK(oy[k].n_atajos == 8 + 4 && oy[k].desconectado_visto == 0);
    }
    for (int i = 8; i < 12; i++) paso();
    CHECK(oy[0].n_pausa == 4 && frame == 12);
    /* 12: el mando 2 se va: pausa por desconexión, la tarjeta dice «desconectado» ya dentro de la pausa, y el guion sigue sin él */
    CHECK(SDL_DetachVirtualJoystick(id2));
    paso();
    entrada_sdl_tarjetas(t);
    CHECK(t[0].estado == ENTRADA_SDL_TARJETA_MANDO && t[1].estado == ENTRADA_SDL_TARJETA_DESCONECTADO &&
          !strcmp(t[1].perfil, "Dos con eñe") && !strncmp(t[1].dispositivo, "scon4 mando virtual 2", 21));
    for (int k = 0; k < 2; k++) CHECK(oy[k].n_pausa == 6 && oy[k].ult_frame == 12 && oy[k].desconectado_visto == 2);
    CHECK(P[1].err == 0 && P[1].boton == 0); /* el puerto sigue conectado y en reposo */
    /* sin oyentes: nadie más recibe nada */
    entrada_sdl_registrar_visor(NULL);
    paso();
    CHECK(oy[0].n_atajos == 8 + 4 + 4 + 1 + 2 && oy[1].n_atajos == oy[0].n_atajos);
    SDL_Quit();
    if (fallos) {
        fprintf(stderr, "test_entrada_sdl oyentes: %d fallos\n", fallos);
        return 1;
    }
    printf("test_entrada_sdl oyentes: OK (%u frames)\n", frame);
    return 0;
}

/* RKO (12/11/26 18:52) — T7.21b (A): el menú de entrenamiento en la pausa (entrada_sdl_registrar_menu): lo que se pulsa con el menú abierto NO
 * llega al juego (ni al seguir ni después, hasta soltarlo) y lo que ya estaba pulsado desde antes de la pausa SÍ; START en la pausa
 * lo abre (en_pausa:start) y no llega al juego; RB con el menú abierto es del menú (no avanza); el toque de Back con el menú
 * abierto lo cierra (no sigue); con el menú abierto, START no une un mando sin puerto; «menu» (F10) fuera de la pausa pausa y lo
 * abre; la navegación (sur = aceptar, este = volver, LB/RB, cruceta) y la del guion (m.*). Un menú de pega; las pulsaciones las
 * hace el oyente de la pausa vuelta a vuelta (sin temporizadores: determinista). mandos.ini con los atajos de serie. */
static int mn_abierto, mn_vueltas;
static uint32_t mn_nav[64]; /* lo que recibe nav() en cada llamada (las 64 primeras) */
static int mn_n;
static int menu_abierto_f(void) { return mn_abierto; }
static int menu_nav_f(uint32_t n) {
    if (mn_n < 64) mn_nav[mn_n++] = n;
    if (n & ENTRADA_SDL_NAV_ABRIR) mn_abierto = !mn_abierto;
    else if ((n & ENTRADA_SDL_NAV_ASIGNAR) && !mn_abierto) mn_abierto = 1;
    else if (n & ENTRADA_SDL_NAV_VOLVER) mn_abierto = 0;
    return 1;
}
static SDL_Joystick *mv1, *mv2;
static int mn_guion;         /* qué pausa: 1, 2, 3 */
static uint32_t mn_recibido; /* OR de toda la navegación recibida en la pausa */
static int mn_abierto_en[32]; /* mn_abierto al final de cada vuelta */
static void boton(SDL_Joystick* j, int b, int v) { SDL_SetJoystickVirtualButton(j, b, v != 0); }
static void mn_atajos(uint32_t f, int en_pausa) { (void)f, (void)en_pausa; }
static void mn_pausa(uint32_t fr) {
    const int t = ++mn_vueltas; /* las pulsaciones de esta vuelta las ve la siguiente */
    (void)fr;
    if (t < 32) mn_abierto_en[t] = mn_abierto;
    for (int i = 0; i < mn_n; i++) mn_recibido |= mn_nav[i];
    if (t > 300) {
        fprintf(stderr, "test_entrada_sdl menu: la pausa %d no acaba\n", mn_guion);
        exit(1);
    }
    /* (el toque de Back no vale aquí: con otro botón pulsado no es toque; cerrar y seguir los hace el guion: «pausa») */
    if (mn_guion == 1) {
        switch (t) {
        case 1: boton(mv1, SDL_GAMEPAD_BUTTON_START, 1); break; /* abre el menú (vuelta 2) */
        case 2: boton(mv1, SDL_GAMEPAD_BUTTON_START, 0), boton(mv1, SDL_GAMEPAD_BUTTON_SOUTH, 1); break; /* A: aceptar (y se queda) */
        case 3: boton(mv1, SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER, 1); break; /* RB: pestaña, NO avance */
        case 4: boton(mv1, SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER, 0), boton(mv1, SDL_GAMEPAD_BUTTON_DPAD_DOWN, 1); break;
        case 5: boton(mv1, SDL_GAMEPAD_BUTTON_DPAD_DOWN, 0); break;
        } /* vuelta 7: «pausa» del guion con el menú abierto: lo cierra; vuelta 9: «pausa» con él cerrado: sigue */
    } else if (mn_guion == 2) {
        switch (t) {
        case 1: boton(mv1, SDL_GAMEPAD_BUTTON_START, 1); break;
        case 2: boton(mv1, SDL_GAMEPAD_BUTTON_START, 0); break; /* (soltarlo antes: el flanco del atajo es de todos los mandos) */
        case 3: boton(mv2, SDL_GAMEPAD_BUTTON_START, 1); break; /* el 2, sin puerto */
        case 4: boton(mv2, SDL_GAMEPAD_BUTTON_START, 0); break;
        } /* vuelta 4: el START que cierra el menú también sigue (T7.21b, sesión); antes, la «pausa» del guion en la vuelta 6 */
    } else if (mn_guion == 3) { /* abierto por «menu» fuera de la pausa; el guion navega (m.abajo, m.sig, m.aceptar) y lo cierra */
        if (t == 1) boton(mv1, SDL_GAMEPAD_BUTTON_WEST, 1); /* B de GameCube con el menú abierto: tragada */
    }
}

static int prueba_menu(const char* carpeta) {
    static const EntradaSdlVisor oy_m = {mn_atajos, mn_pausa};
    static const EntradaSdlMenu menu = {menu_abierto_f, menu_nav_f};
    const int NB = SDL_GAMEPAD_BUTTON_DPAD_RIGHT + 1;
    char ini[1024];
    FILE* f;
    EntradaConfig c;

    snprintf(ini, sizeof ini, "%s/menu.ini", carpeta);
    f = fopen(ini, "w");
    fputs("# RKO — mandos.ini de test_entrada_sdl (menu): los atajos de serie (pausa = toque:back, menu = tecla:F10 | en_pausa:start)\n"
          "[general]\npausa_al_desconectar = si\n", f);
    fclose(f);
    /* 4: pausa; 12: pausa; 20: «menu» (F10) fuera de la pausa → pausa y abre; en ella, el guion navega y lo cierra */
    setenv("SCON4_MANDO_ATAJOS",
           "4:pausa,4:nada,4:nada,4:nada,4:nada,4:nada,4:nada,4:pausa,4:nada,4:pausa,"
           "12:pausa,12:nada,12:nada,12:nada,12:nada,"
           "20:menu,20:nada,20:m.abajo,20:m.sig,20:m.aceptar,20:menu", 1);
    memset(&c, 0, sizeof c);
    c.mandos = ini;
    c.ritmo = 0, c.pausa = 1, c.solo_virtuales = 1, c.silencio = 1;
    CHECK(entrada_sdl_iniciar(&c) == 0);
    entrada_sdl_registrar_oyente(&oy_m, 0);
    entrada_sdl_registrar_menu(&menu);
    CHECK(entrada_sdl_virtual_nuevo(0, &mv1) != 0);
    paso(); /* 0 */
    boton(mv1, SDL_GAMEPAD_BUTTON_START, 1);
    paso(); /* 1: el virtual 1 se une al puerto 1 (su START no llega) */
    CHECK(entrada_sdl_puerto(1, NULL) != NULL && !(P[0].boton & GC_START));
    suelta(mv1, NB, 6);
    CHECK(entrada_sdl_virtual_nuevo(1, &mv2) != 0); /* el 2 no pulsa START: sin puerto */
    paso(); /* 2 */
    SDL_SetJoystickVirtualAxis(mv1, SDL_GAMEPAD_AXIS_LEFTX, -32768); /* el stick a la izquierda desde ANTES de la pausa */
    paso(); /* 3 */
    CHECK(P[0].sx < -50);
    /* 4: pausa 1 */
    mn_guion = 1, mn_vueltas = 0, mn_n = 0, mn_recibido = 0;
    paso();
    CHECK(frame == 5 && !entrada_sdl_pausado());
    CHECK(mn_vueltas == 9); /* «pausa» con el menú cerrado: sigue en la vuelta 9 */
    CHECK(mn_abierto_en[1] == 0 && mn_abierto_en[2] == 1 && mn_abierto_en[6] == 1 && mn_abierto_en[7] == 0); /* START abre; «pausa» cierra */
    CHECK(mn_recibido & ENTRADA_SDL_NAV_ACEPTAR);
    CHECK(mn_recibido & ENTRADA_SDL_NAV_PESTANA_SIG);
    CHECK(mn_recibido & ENTRADA_SDL_NAV_ABAJO);
    CHECK(!(mn_recibido & (ENTRADA_SDL_NAV_VOLVER | ENTRADA_SDL_NAV_IZQ))); /* nadie ha pulsado este; el stick ya estaba */
    /* el frame que sigue: el stick (de antes) llega; la A (pulsada en el menú, aún mantenida), no; ni START ni Z */
    CHECK(P[0].sx < -50 && !(P[0].boton & GC_A) && !(P[0].boton & (GC_START | GC_Z)));
    paso(); /* 5: sigue mantenida: sigue sin llegar */
    CHECK(P[0].sx < -50 && !(P[0].boton & GC_A));
    boton(mv1, SDL_GAMEPAD_BUTTON_SOUTH, 0);
    paso(); /* 6: suelta */
    CHECK(!(P[0].boton & GC_A));
    boton(mv1, SDL_GAMEPAD_BUTTON_SOUTH, 1);
    paso(); /* 7: vuelta a pulsar: ya llega */
    CHECK(P[0].boton & GC_A);
    suelta(mv1, NB, 6);
    for (int i = 8; i < 12; i++) paso();
    /* 12: pausa 2: START del mando sin puerto con el menú abierto: no se une (y cierra el menú: es «menu») */
    mn_guion = 2, mn_vueltas = 0, mn_n = 0, mn_recibido = 0;
    paso();
    CHECK(frame == 13 && entrada_sdl_puerto(2, NULL) == NULL);
    CHECK(mn_abierto_en[2] == 1 && mn_abierto_en[3] == 1 && mn_abierto_en[4] == 0); /* el START del 2 lo cierra */
    CHECK(mn_vueltas == 4); /* RKO (12/11/26 20:17) — T7.21b (sesión): «menu» que cierra el menú también sigue (antes: la «pausa» del guion, vuelta 6) */
    paso(); /* 13 */
    CHECK(entrada_sdl_puerto(2, NULL) == NULL && P[1].boton == 0);
    for (int i = 14; i < 20; i++) paso();
    /* 20: «menu» (F10) fuera de la pausa: pausa con el menú abierto; el guion navega; la B de GameCube (oeste) pulsada con él
     * abierto no llega al seguir */
    mn_guion = 3, mn_vueltas = 0, mn_n = 0, mn_recibido = 0;
    paso();
    CHECK(frame == 21);
    CHECK(mn_n >= 1 && (mn_nav[0] & ENTRADA_SDL_NAV_ABRIR)); /* el pedido, al entrar */
    CHECK((mn_recibido & ENTRADA_SDL_NAV_ABAJO) && (mn_recibido & ENTRADA_SDL_NAV_PESTANA_SIG) && (mn_recibido & ENTRADA_SDL_NAV_ACEPTAR));
    CHECK(!(P[0].boton & GC_B));
    boton(mv1, SDL_GAMEPAD_BUTTON_WEST, 0);
    paso();
    boton(mv1, SDL_GAMEPAD_BUTTON_WEST, 1);
    paso();
    CHECK(P[0].boton & GC_B);
    entrada_sdl_registrar_menu(NULL);
    entrada_sdl_registrar_oyente(NULL, 0);
    SDL_Quit();
    if (fallos) {
        fprintf(stderr, "test_entrada_sdl menu: %d fallos\n", fallos);
        return 1;
    }
    printf("test_entrada_sdl menu: OK (%u frames)\n", frame);
    return 0;
}

/* RKO (24/11/26 19:30) — T8.27 (C): el mando de la Steam Deck por SDL, con mandos virtuales con su VID:PID: el real (28de:1205, «Steam Deck»,
 * con las 4 palas y el panel táctil, como lo abre SDL por HIDAPI sin Steam) y el «Steam Virtual Gamepad» de Steam Input (28de:11ff; SDL lo
 * ignora como gamepad salvo con SDL_GAMECONTROLLER_ALLOW_STEAM_VIRTUAL_GAMEPAD=1, que pone Steam al lanzar un juego). Sin mandos.ini: los
 * dos con el perfil «Steam Deck (de serie)»; palas y panel táctil no hacen nada; A, START y el toque de View (back) como en cualquier mando. */
static SDL_Joystick* deck_virtual(Uint16 pid, const char* nombre, int nbotones, SDL_JoystickID* id) {
    SDL_VirtualJoystickDesc d;
    SDL_Joystick* j;
    SDL_INIT_INTERFACE(&d);
    d.type = SDL_JOYSTICK_TYPE_GAMEPAD;
    d.vendor_id = 0x28de, d.product_id = pid;
    d.naxes = SDL_GAMEPAD_AXIS_COUNT;
    d.nbuttons = (Uint16)nbotones;
    d.button_mask = (Uint32)((1ull << nbotones) - 1u);
    d.axis_mask = (1u << SDL_GAMEPAD_AXIS_COUNT) - 1u;
    d.name = nombre;
    *id = SDL_AttachVirtualJoystick(&d);
    if (!*id) return NULL;
    j = SDL_OpenJoystick(*id);
    if (j) {
        SDL_SetJoystickVirtualAxis(j, SDL_GAMEPAD_AXIS_LEFT_TRIGGER, -32768);
        SDL_SetJoystickVirtualAxis(j, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER, -32768);
    }
    return j;
}

static int prueba_deck(const char* carpeta) {
    char ini[1024];
    FILE* f;
    EntradaConfig c;
    SDL_Joystick *dk, *sv;
    SDL_JoystickID idk, isv;
    const Perfil* pf = NULL;
    const int NB = SDL_GAMEPAD_BUTTON_COUNT; /* con las palas (PADDLE1-4) y el panel táctil (TOUCHPAD) */

    setenv("SDL_GAMECONTROLLER_ALLOW_STEAM_VIRTUAL_GAMEPAD", "1", 1); /* lo que pone Steam (SDL_gamepad.c) */
    snprintf(ini, sizeof ini, "%s/deck.ini", carpeta);
    f = fopen(ini, "w");
    fputs("# RKO — mandos.ini de test_entrada_sdl (deck): vacío, todo de serie\n", f);
    fclose(f);
    memset(&c, 0, sizeof c);
    c.mandos = ini;
    c.ritmo = 0, c.pausa = 0, c.solo_virtuales = 1;
    CHECK(entrada_sdl_iniciar(&c) == 0);
    dk = deck_virtual(0x1205, "Steam Deck", NB, &idk);
    CHECK(dk != NULL && SDL_IsGamepad(idk));
    paso();
    SDL_SetJoystickVirtualButton(dk, SDL_GAMEPAD_BUTTON_START, true);
    paso();
    CHECK(entrada_sdl_puerto(1, &pf) != NULL && pf && !strcmp(pf->nombre, "Steam Deck (de serie)"));
    suelta(dk, NB, 6);
    paso();
    /* las 4 palas y el panel táctil: nada llega al juego ni es un atajo, también al soltarlos */
    for (int b = SDL_GAMEPAD_BUTTON_RIGHT_PADDLE1; b <= SDL_GAMEPAD_BUTTON_TOUCHPAD; b++) SDL_SetJoystickVirtualButton(dk, b, true);
    paso();
    CHECK(atajos == 0 && P[0].boton == 0 && P[0].sx == 0 && P[0].sy == 0 && P[0].tl == 0 && P[0].tr == 0);
    suelta(dk, NB, 6);
    paso();
    CHECK(atajos == 0 && P[0].boton == 0);
    SDL_SetJoystickVirtualButton(dk, SDL_GAMEPAD_BUTTON_SOUTH, true);
    paso();
    CHECK(P[0].boton == GC_A);
    suelta(dk, NB, 6);
    paso();
    /* el toque de View (back): un atajo al soltarlo (el menú; sin menú registrado, la pausa) */
    SDL_SetJoystickVirtualButton(dk, SDL_GAMEPAD_BUTTON_BACK, true);
    paso();
    CHECK(atajos == 0 && P[0].boton == 0);
    SDL_SetJoystickVirtualButton(dk, SDL_GAMEPAD_BUTTON_BACK, false);
    paso();
    CHECK(atajos & ((1u << A_MENU) | (1u << A_PAUSA)));
    /* el «Steam Virtual Gamepad» (sin el fichero de Steam que le da el VID:PID del real): al puerto 2, con el mismo perfil */
    sv = deck_virtual(0x11ff, "Steam Virtual Gamepad", SDL_GAMEPAD_BUTTON_DPAD_RIGHT + 1, &isv);
    CHECK(sv != NULL && SDL_IsGamepad(isv));
    paso();
    SDL_SetJoystickVirtualButton(sv, SDL_GAMEPAD_BUTTON_START, true);
    paso();
    pf = NULL;
    CHECK(entrada_sdl_puerto(2, &pf) != NULL && pf && !strcmp(pf->nombre, "Steam Deck (de serie)"));
    SDL_Quit();
    if (fallos) {
        fprintf(stderr, "test_entrada_sdl deck: %d fallos\n", fallos);
        return 1;
    }
    printf("test_entrada_sdl deck: OK (%u frames)\n", frame);
    return 0;
}

int main(int argc, char** argv) {
    const char* carpeta = argc > 1 ? argv[1] : ".";
    if (argc > 2 && !strcmp(argv[2], "menu")) { /* T7.21b (A) */
        mkdir(carpeta, 0755);
        return prueba_menu(carpeta);
    }
    if (argc > 2 && !strcmp(argv[2], "oyentes")) { /* T7.21a (B) */
        mkdir(carpeta, 0755);
        return prueba_oyentes(carpeta);
    }
    if (argc > 2 && !strcmp(argv[2], "pausa")) {
        mkdir(carpeta, 0755);
        return prueba_pausa(carpeta);
    }
    if (argc > 2 && !strcmp(argv[2], "deck")) { /* RKO (24/11/26 19:30) — T8.27 (C) */
        mkdir(carpeta, 0755);
        return prueba_deck(carpeta);
    }
    if (argc > 2 && !strcmp(argv[2], "toque")) {
        mkdir(carpeta, 0755);
        return prueba_toque(carpeta);
    }
    char ini[1024];
    FILE* f;
    EntradaConfig c;
    SDL_Joystick *v1, *v2, *ar;
    SDL_JoystickID id2, idar;
    const int NB = SDL_GAMEPAD_BUTTON_DPAD_RIGHT + 1;

    mkdir(carpeta, 0755);
    snprintf(ini, sizeof ini, "%s/mandos.ini", carpeta);
    f = fopen(ini, "w");
    fputs("# RKO — mandos.ini de test_entrada_sdl\n"
          "[perfil \"virtual 2\"]\ndispositivo = 5343:0002\ntipo = gamepad\nA = sur\nSTART = start\n"
          "stick.arriba = cruceta.arriba\nstick.abajo = cruceta.abajo\nstick.izquierda = cruceta.izquierda\n"
          "stick.derecha = cruceta.derecha\n"
          "[perfil \"arcade\"]\ndispositivo = 5343:0010\ntipo = joystick\n"
          "stick.arriba = h0.arriba | a1-\nstick.abajo = h0.abajo | a1+\nstick.izquierda = h0.izquierda | a0-\n"
          "stick.derecha = h0.derecha | a0+\nA = b2\nSTART = b9\n"
          "[jugador.2]\ndispositivo = 5343:0002\n"
          "[atajos]\npausa = tecla:F1 | back+start\n", /* T7.4: la de serie es toque:back (modo «toque») */
          f);
    fclose(f);

    memset(&c, 0, sizeof c);
    c.mandos = ini;
    c.ritmo = 0, c.pausa = 0, c.solo_virtuales = 1;
    CHECK(entrada_sdl_iniciar(&c) == 0);
    CHECK(entrada_sdl_mandos()->nperfiles == 2 && entrada_sdl_mandos()->nerrores == 0);

    /* sin mandos: puerto 1 conectado y en reposo, 2 conectado (fijo en mandos.ini), 3 y 4 sin mando */
    paso();
    CHECK(P[0].err == 0 && P[0].boton == 0 && P[1].err == 0 && P[2].err == -1 && P[3].err == -1);

    /* el virtual 1 llega; no tiene puerto hasta que pulsa START, y ese START no va al juego */
    CHECK(entrada_sdl_virtual_nuevo(0, &v1) != 0);
    paso();
    CHECK(entrada_sdl_puerto(1, NULL) == NULL);
    SDL_SetJoystickVirtualButton(v1, SDL_GAMEPAD_BUTTON_SOUTH, true);
    paso();
    CHECK(P[0].boton == 0); /* A sin puerto: nada */
    SDL_SetJoystickVirtualButton(v1, SDL_GAMEPAD_BUTTON_SOUTH, false);
    SDL_SetJoystickVirtualButton(v1, SDL_GAMEPAD_BUTTON_START, true);
    paso();
    CHECK(entrada_sdl_puerto(1, NULL) != NULL && P[0].boton == 0);
    paso();
    CHECK(P[0].boton == 0); /* START todavía pulsado: tragado */
    SDL_SetJoystickVirtualButton(v1, SDL_GAMEPAD_BUTTON_START, false);
    paso();
    SDL_SetJoystickVirtualButton(v1, SDL_GAMEPAD_BUTTON_START, true);
    for (int i = 0; i < 3; i++) { /* T7.4: un START nuevo espera 3 frames (acorde) por si llega Back */
        paso();
        CHECK(P[0].boton == 0);
    }
    paso();
    CHECK(P[0].boton == GC_START); /* el segundo START sí */
    paso();
    CHECK(P[0].boton == GC_START); /* y sigue mientras está pulsado */
    suelta(v1, NB, 6);
    SDL_SetJoystickVirtualButton(v1, SDL_GAMEPAD_BUTTON_SOUTH, true);
    SDL_SetJoystickVirtualAxis(v1, SDL_GAMEPAD_AXIS_LEFTX, 32767);
    paso();
    CHECK(P[0].boton == GC_A && P[0].sx == 101 && P[0].sy == 0);
    suelta(v1, NB, 6);
    SDL_SetJoystickVirtualAxis(v1, SDL_GAMEPAD_AXIS_LEFTX, 23170);
    SDL_SetJoystickVirtualAxis(v1, SDL_GAMEPAD_AXIS_LEFTY, -23170);
    SDL_SetJoystickVirtualAxis(v1, SDL_GAMEPAD_AXIS_LEFT_TRIGGER, 32767); /* L a fondo (perfil virtual: L = lt) */
    paso();
    CHECK(P[0].sx == 71 && P[0].sy == 71 && (P[0].boton & GC_L) && P[0].tl == 255);
    suelta(v1, NB, 6);
    /* Back+Start: atajo de pausa (sin pausa en esta prueba) y START no llega */
    SDL_SetJoystickVirtualButton(v1, SDL_GAMEPAD_BUTTON_BACK, true);
    SDL_SetJoystickVirtualButton(v1, SDL_GAMEPAD_BUTTON_START, true);
    paso();
    CHECK((atajos & (1u << A_PAUSA)) && P[0].boton == 0);
    paso();
    CHECK(atajos == 0); /* flanco: solo el primer frame */
    suelta(v1, NB, 6);
    /* RKO (23/10/26 15:55) — T7.4: START un frame antes que Back (como el 8BitDo, 8-17 ms): el juego no ve START, ni al soltar
     * Back antes que Start; un toque de START más corto que la espera llega al soltarlo */
    paso();
    SDL_SetJoystickVirtualButton(v1, SDL_GAMEPAD_BUTTON_START, true);
    paso();
    CHECK(P[0].boton == 0 && atajos == 0);
    SDL_SetJoystickVirtualButton(v1, SDL_GAMEPAD_BUTTON_BACK, true);
    paso();
    CHECK((atajos & (1u << A_PAUSA)) && P[0].boton == 0);
    SDL_SetJoystickVirtualButton(v1, SDL_GAMEPAD_BUTTON_BACK, false);
    for (int i = 0; i < 6; i++) {
        paso();
        CHECK(P[0].boton == 0);
    }
    suelta(v1, NB, 6);
    paso();
    CHECK(P[0].boton == 0);
    SDL_SetJoystickVirtualButton(v1, SDL_GAMEPAD_BUTTON_START, true);
    paso();
    CHECK(P[0].boton == 0);
    SDL_SetJoystickVirtualButton(v1, SDL_GAMEPAD_BUTTON_START, false);
    paso();
    CHECK(P[0].boton == GC_START);
    paso();
    CHECK(P[0].boton == 0);
    motor[0] = 1; /* vibración: el virtual no la tiene; no pasa nada */
    paso();
    motor[0] = 0;

    /* el virtual 2 va al puerto 2 (fijo) con su perfil de mandos.ini: cruceta → stick con SOCD neutro */
    id2 = entrada_sdl_virtual_nuevo(1, &v2);
    CHECK(id2 != 0);
    paso();
    {
        const Perfil* pf = NULL;
        CHECK(entrada_sdl_puerto(2, &pf) != NULL && pf && !strcmp(pf->nombre, "virtual 2"));
    }
    SDL_SetJoystickVirtualButton(v2, SDL_GAMEPAD_BUTTON_DPAD_LEFT, true);
    SDL_SetJoystickVirtualButton(v2, SDL_GAMEPAD_BUTTON_DPAD_RIGHT, true);
    paso();
    CHECK(P[1].err == 0 && P[1].sx == 0 && P[1].sy == 0);
    SDL_SetJoystickVirtualButton(v2, SDL_GAMEPAD_BUTTON_DPAD_LEFT, false);
    SDL_SetJoystickVirtualButton(v2, SDL_GAMEPAD_BUTTON_DPAD_UP, true);
    SDL_SetJoystickVirtualButton(v2, SDL_GAMEPAD_BUTTON_SOUTH, true);
    paso();
    CHECK(P[1].sx == 71 && P[1].sy == 71 && P[1].boton == GC_A);
    /* se desconecta: el puerto 2 sigue conectado y en reposo */
    CHECK(SDL_DetachVirtualJoystick(id2));
    paso();
    CHECK(entrada_sdl_puerto(2, NULL) == NULL && P[1].err == 0 && P[1].boton == 0 && P[1].sx == 0);
    paso();
    CHECK(P[1].err == 0);
    /* vuelve: otra vez al puerto 2 */
    id2 = entrada_sdl_virtual_nuevo(1, &v2);
    paso();
    CHECK(entrada_sdl_puerto(2, NULL) != NULL);

    /* un joystick en crudo (arcade): hat, ejes y botones por número; START = b9 lo lleva al puerto 3 */
    {
        SDL_VirtualJoystickDesc d;
        SDL_INIT_INTERFACE(&d);
        d.type = SDL_JOYSTICK_TYPE_ARCADE_STICK;
        d.vendor_id = 0x5343, d.product_id = 0x0010;
        d.naxes = 2, d.nbuttons = 12, d.nhats = 1;
        d.name = "arcade virtual";
        idar = SDL_AttachVirtualJoystick(&d);
        CHECK(idar != 0);
        ar = SDL_OpenJoystick(idar);
        CHECK(ar != NULL);
    }
    paso();
    SDL_SetJoystickVirtualButton(ar, 9, true);
    paso();
    {
        const Perfil* pf = NULL;
        CHECK(entrada_sdl_puerto(3, &pf) != NULL && pf && !strcmp(pf->nombre, "arcade") && P[2].err == 0 && P[2].boton == 0);
    }
    SDL_SetJoystickVirtualButton(ar, 9, false);
    SDL_SetJoystickVirtualButton(ar, 2, true);
    SDL_SetJoystickVirtualHat(ar, 0, SDL_HAT_UP | SDL_HAT_RIGHT);
    paso();
    CHECK(P[2].boton == GC_A && P[2].sx == 71 && P[2].sy == 71);
    SDL_SetJoystickVirtualHat(ar, 0, SDL_HAT_CENTERED);
    SDL_SetJoystickVirtualAxis(ar, 0, -32768); /* palanca en ejes: izquierda */
    paso();
    CHECK(P[2].sx == -101 && P[2].sy == 0);
    SDL_SetJoystickVirtualAxis(ar, 1, -32768); /* y arriba: diagonal */
    paso();
    CHECK(P[2].sx == -71 && P[2].sy == 71);
    /* los 4 puertos en la fila: estado 0xE0000000 (1, 2 y 3 conectados) */
    {
        EntradaFila fl;
        entrada_sdl_fila(frame++, motor, &fl);
        CHECK(fl.w[12] == 0xE0000000u && fl.w[11] == 0x0000ff00u);
    }
    SDL_Quit();
    if (fallos) {
        fprintf(stderr, "test_entrada_sdl: %d fallos\n", fallos);
        return 1;
    }
    printf("test_entrada_sdl: OK (%u frames)\n", frame);
    return 0;
}
