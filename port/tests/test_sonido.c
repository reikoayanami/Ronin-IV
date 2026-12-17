/* RKO (15/11/26 08:23) — T8.3 (B): la regla de encendido al arrancar (gos_sonido_arranque, port/include/os/sonido.h): sin SCON4_SONIDO, encendido
 * solo con la ventana visible (y con audio de SDL); con la oculta, sin ventana o con el visor solo, apagado y sin SDL (pruebas, lockstep,
 * escenarios); SCON4_SONIDO manda (0/no/1/si; otro valor = 2); SCON4_AUDIO_SDL=0|1 fuerza el dispositivo (=1 con el sonido apagado no
 * hace nada; otro valor = 2). Sin juego ni SDL: solo el entorno.
 * RKO (23/11/26 22:41) — T8.24 (D): y la de los vídeos (gos_videos_arranque): sin SCON4_VIDEOS, encendidos solo con la ventana visible y el sonido. */
#include "os/sonido.h"
#include "os/videos.h" /* T8.24 (D) */

#include <stdio.h>
#include <stdlib.h>

static int fallos;
#define CHECK(c)                                                                                \
    do {                                                                                        \
        if (!(c)) fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c), fallos++;       \
    } while (0)

/* pone (o quita, con NULL) las dos variables y llama a la regla; devuelve rc y deja modo y sdl */
static int probar(const char* son, const char* fsdl, int visible, int* modo, int* sdl) {
    if (son) setenv("SCON4_SONIDO", son, 1);
    else unsetenv("SCON4_SONIDO");
    if (fsdl) setenv("SCON4_AUDIO_SDL", fsdl, 1);
    else unsetenv("SCON4_AUDIO_SDL");
    gos_sonido_fijar(0);
    *sdl = -1;
    const int rc = gos_sonido_arranque(visible, sdl);
    *modo = gos_sonido();
    return rc;
}

int main(void) {
    int m, s;
    /* sin pedir nada: el jugador (ventana visible) lo oye; las pruebas (oculta o sin ventana: visible = 0), no */
    CHECK(probar(NULL, NULL, 1, &m, &s) == 0 && m == 1 && s == 1);
    CHECK(probar(NULL, NULL, 0, &m, &s) == 0 && m == 0 && s == 0);
    CHECK(probar("", NULL, 1, &m, &s) == 0 && m == 1 && s == 1); /* vacía = sin poner */
    CHECK(probar("", NULL, 0, &m, &s) == 0 && m == 0 && s == 0);
    /* SCON4_SONIDO manda */
    CHECK(probar("0", NULL, 1, &m, &s) == 0 && m == 0 && s == 0);
    CHECK(probar("no", NULL, 1, &m, &s) == 0 && m == 0 && s == 0);
    CHECK(probar("1", NULL, 1, &m, &s) == 0 && m == 1 && s == 1);
    CHECK(probar("si", NULL, 0, &m, &s) == 0 && m == 1 && s == 0); /* encendido sin ventana: solo WAV si se pide */
    CHECK(probar("1", NULL, 0, &m, &s) == 0 && m == 1 && s == 0);
    CHECK(probar("quizá", NULL, 1, &m, &s) == 2);
    CHECK(probar("2", NULL, 0, &m, &s) == 2);
    /* SCON4_AUDIO_SDL lo fuerza */
    CHECK(probar("1", "0", 1, &m, &s) == 0 && m == 1 && s == 0);
    CHECK(probar(NULL, "0", 1, &m, &s) == 0 && m == 1 && s == 0);
    CHECK(probar("1", "1", 0, &m, &s) == 0 && m == 1 && s == 1); /* p. ej. SDL_AUDIO_DRIVER=dummy sin ventana */
    CHECK(probar(NULL, "1", 0, &m, &s) == 0 && m == 0 && s == 0); /* apagado: no hace nada (aviso) */
    CHECK(probar("0", "1", 1, &m, &s) == 0 && m == 0 && s == 0);
    CHECK(probar("1", "", 1, &m, &s) == 0 && m == 1 && s == 1); /* vacía = sin poner */
    CHECK(probar("1", "si", 1, &m, &s) == 2);
    CHECK(probar(NULL, "2", 0, &m, &s) == 2);
    /* gos_sonido_entorno sigue como en T8.1 (sin variable: apagado, también con ventana: quien quiera la regla llama a la nueva) */
    unsetenv("SCON4_SONIDO");
    gos_sonido_fijar(1);
    CHECK(gos_sonido_entorno() == 0 && gos_sonido() == 0);
    unsetenv("SCON4_AUDIO_SDL");
    { /* RKO (23/11/26 22:41) — T8.24 (D): la regla de los vídeos (gos_videos_arranque, os/videos.h), después de la del sonido */
        int v;
        CHECK(probar(NULL, NULL, 1, &m, &s) == 0 && m == 1);
        unsetenv("SCON4_VIDEOS");
        CHECK(gos_videos_arranque(1) == 0 && gos_videos() == 1);   /* al jugar: ventana visible, sonido encendido */
        setenv("SCON4_VIDEOS", "", 1);
        CHECK(gos_videos_arranque(1) == 0 && gos_videos() == 1);   /* vacía = sin poner */
        setenv("SCON4_VIDEOS", "0", 1);
        CHECK(gos_videos_arranque(1) == 0 && gos_videos() == 0);   /* =0 los apaga siempre */
        setenv("SCON4_VIDEOS", "no", 1);
        CHECK(gos_videos_arranque(1) == 0 && gos_videos() == 0);
        setenv("SCON4_VIDEOS", "x", 1);
        CHECK(gos_videos_arranque(1) == 2);
        CHECK(probar(NULL, NULL, 0, &m, &s) == 0 && m == 0);       /* sin ventana visible (oculta, lockstep, pruebas) */
        unsetenv("SCON4_VIDEOS");
        CHECK(gos_videos_arranque(0) == 0 && gos_videos() == 0);
        setenv("SCON4_VIDEOS", "1", 1);
        CHECK(gos_videos_arranque(0) == 0 && gos_videos() == 1);   /* =1 los enciende (scon4-core exige el sonido) */
        CHECK(probar("1", NULL, 0, &m, &s) == 0 && m == 1);       /* sonido encendido sin ventana (oráculos, WAV): apagados */
        unsetenv("SCON4_VIDEOS");
        CHECK(gos_videos_arranque(0) == 0 && gos_videos() == 0);
        CHECK(probar("0", NULL, 1, &m, &s) == 0 && m == 0);       /* ventana visible con el sonido apagado: apagados (no se cuelga) */
        CHECK(gos_videos_arranque(1) == 0 && gos_videos() == 0);
        v = gos_videos_entorno();                                  /* la de siempre: sin variable, apagada */
        CHECK(v == 0 && gos_videos() == 0);
        unsetenv("SCON4_SONIDO");
    }
    if (fallos) {
        fprintf(stderr, "test_sonido: %d fallos\n", fallos);
        return 1;
    }
    printf("test_sonido: OK\n");
    return 0;
}
