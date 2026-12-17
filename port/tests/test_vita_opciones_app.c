/* RKO (11/12/26 11:02) — T9.19 (B): ctest «vita_opciones_app», las opciones de la APP de la Vita (vita_opciones.c y entreno_opciones.cpp con EO_IMAGEN y MV_APP, como en
 * scon4_app_obj) en el PC: SOLO 16:9 (decisión del usuario 11/12/26: la fila Aspecto oculta, vo_poner(VO_ASPECTO, 4:3) rechazado, un «formato = 4:3» del
 * .ini se toma como 16:9 y se guarda así en el siguiente guardado) y la TABLA DE RESOLUCIONES (960×544, 847×480, 720×408, 640×362, 480×272: tamaño,
 * escalas y k169 de vo_imagen_tam; el .ini de ida y vuelta). Argumento: la carpeta de trabajo (nunca la del usuario: SCON4_ENTRENO_INI). */
#include "vita_opciones.h"
#include "entreno.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

static int fallos;
#define CHECK(c)                                                                         \
    do {                                                                                 \
        if (!(c)) fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c), fallos++; \
    } while (0)

static char dir[400];
static const char* ruta(const char* n) {
    static char r[4][600];
    static int k;
    k = (k + 1) & 3;
    snprintf(r[k], sizeof r[k], "%s/%s", dir, n);
    return r[k];
}
static void escribir(const char* r, const char* t) {
    FILE* f = fopen(r, "wb");
    if (!f) { fprintf(stderr, "no se puede escribir %s\n", r); exit(2); }
    fputs(t, f);
    fclose(f);
}
static char* leer(const char* r) {
    static char t[1 << 16];
    FILE* f = fopen(r, "rb");
    size_t n;
    if (!f) return strcpy(t, "(no existe)");
    n = fread(t, 1, sizeof t - 1, f);
    t[n] = 0;
    fclose(f);
    return t;
}

int main(int argc, char** argv) {
    static const unsigned T[5][2] = {{960, 544}, {847, 480}, {720, 408}, {640, 362}, {480, 272}};
    VoImagen im;
    char b[64];
    int i;
    if (argc < 2) return 2;
    snprintf(dir, sizeof dir, "%s", argv[1]);
    mkdir(dir, 0755);
    remove(ruta("cuatro_tercios.ini")), remove(ruta("ida.ini"));
    unsetenv("SCON4_VENTANA_FORMATO"), unsetenv("SCON4_VENTANA_MARCADOR"), unsetenv("SCON4_VENTANA_IDIOMA");

    /* 1. un .ini con 4:3 y 272: se carga como 16:9 (480×272), la fila Aspecto oculta y el 4:3 rechazado; guardar escribe 16:9 */
    escribir(ruta("cuatro_tercios.ini"), "# del usuario\n[pantalla]\nformato = 4:3\n[imagen]\nresolucion = 272\n");
    CHECK(vo_cargar(ruta("cuatro_tercios.ini")) == 0);
    CHECK(eo_opciones()->formato == 1);
    CHECK(vo_oculta(VO_ASPECTO) == 1 && vo_oculta(VO_RESOLUCION) == 0 && vo_oculta(VO_SS) == 0);
    CHECK(vo_valor(VO_ASPECTO) == 0 && vo_pendiente(VO_ASPECTO) == 0);
    CHECK(vo_poner(VO_ASPECTO, 1) == -1 && eo_opciones()->formato == 1);
    CHECK(vo_poner(VO_ASPECTO, 0) == VO_AL_CERRAR);
    vo_imagen_tam(&im);
    CHECK(im.ancho == 480 && im.alto == 272 && im.ancho169 == 1);
    CHECK(vo_cambiado() == 1); /* el 4:3 del fichero pasa a 16:9 en el siguiente guardado */
    CHECK(vo_guardar() == 0);
    CHECK(strstr(leer(ruta("cuatro_tercios.ini")), "formato = 16:9\n") != NULL && strstr(leer(ruta("cuatro_tercios.ini")), "4:3") == NULL);
    CHECK(strstr(leer(ruta("cuatro_tercios.ini")), "# del usuario\n") != NULL);

    /* 2. la tabla: 5 resoluciones 16:9, sus textos, tamaños, escalas y k169; la de 640×362 con su ancho (no los 639 de gxgl_tam) */
    CHECK(vo_fila(VO_RESOLUCION)->n == 5);
    for (i = 0; i < 5; i++) {
        snprintf(b, sizeof b, "%ux%u", T[i][0], T[i][1]);
        {
            char t[64];
            vo_valor_txt(VO_RESOLUCION, i, 0, t, sizeof t);
            CHECK(strcmp(t, b) == 0);
        }
        CHECK(vo_poner(VO_RESOLUCION, i) == VO_AL_CERRAR && vo_valor(VO_RESOLUCION) == i);
        vo_imagen_tam(&im);
        CHECK(im.ancho == T[i][0] && im.alto == T[i][1] && im.ancho169 == 1 && im.ss == 1);
        CHECK(fabsf(im.esc_x - (float)T[i][0] / 640.0f) < 1e-6f && fabsf(im.esc_y - (float)T[i][1] / 480.0f) < 1e-6f);
        CHECK(fabsf(im.k169 - (float)((640.0 / 480.0) * T[i][1] / T[i][0])) < 1e-6f);
    }

    /* 3. ida y vuelta de 720×408 y 640×362 en el .ini */
    CHECK(vo_cargar(ruta("ida.ini")) == 0);
    CHECK(vo_poner(VO_RESOLUCION, 2) == VO_AL_CERRAR && vo_guardar() == 0 && strstr(leer(ruta("ida.ini")), "resolucion = 408\n") != NULL);
    CHECK(vo_cargar(ruta("ida.ini")) == 0 && vo_valor(VO_RESOLUCION) == 2);
    CHECK(vo_poner(VO_RESOLUCION, 3) == VO_AL_CERRAR && vo_guardar() == 0 && strstr(leer(ruta("ida.ini")), "resolucion = 362\n") != NULL);
    CHECK(vo_cargar(ruta("ida.ini")) == 0 && vo_valor(VO_RESOLUCION) == 3);
    vo_imagen_tam(&im);
    CHECK(im.ancho == 640 && im.alto == 362);

    if (fallos) fprintf(stderr, "vita_opciones_app: %d fallos\n", fallos);
    else printf("vita_opciones_app: bien\n");
    return fallos ? 1 : 0;
}
