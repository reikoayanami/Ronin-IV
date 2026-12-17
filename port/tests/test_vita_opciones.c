/* RKO (08/12/26 16:00) — T9.16a (B): ctest «vita_opciones», las opciones del menú de la Vita (port/src/vita/vita_opciones.{h,c} sobre entreno_opciones.cpp con
 * EO_IMAGEN) en el PC, sin GL ni audio: valores por defecto y tamaños del EFB de cada combinación (vo_imagen_tam), el .ini de IDA Y VUELTA (todas las
 * filas cambiadas → guardar → cargar en limpio = lo mismo; el fichero tiene [imagen] y conserva los comentarios), lo que es «pendiente», valores FUERA DE
 * RANGO (cargar sigue: lo que vale se toma, lo demás por defecto, aviso; guardar aparta el viejo como .roto y escribe uno sano), un FICHERO ROTO (basura
 * binaria, sección sin cerrar) y nada que guardar = no se escribe. Argumento: la carpeta de trabajo (nunca la del usuario: SCON4_ENTRENO_INI). */
#include "vita_opciones.h"
#include "entreno.h"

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
static void escribir(const char* r, const char* t, size_t n) {
    FILE* f = fopen(r, "wb");
    if (!f) { fprintf(stderr, "no se puede escribir %s\n", r); exit(2); }
    fwrite(t, 1, n, f);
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
static int existe(const char* r) { struct stat st; return stat(r, &st) == 0; }
static int valores(int* v) { int f; for (f = 0; f < VO_FILAS; f++) v[f] = vo_valor(f); return 0; }

int main(int argc, char** argv) {
    static const char* const LIMPIAR[] = {"nuevo.ini", "ida.ini", "fuera.ini", "fuera.ini.roto", "roto.ini", "roto.ini.roto", "nada.ini", "pc.ini", "colores.ini" /* T9.16b (B) */};
    int v[VO_FILAS], w[VO_FILAS], f, i, r;
    char b[64];
    VoImagen im;
    unsigned k;
    if (argc < 2) return 2;
    snprintf(dir, sizeof dir, "%s", argv[1]);
    mkdir(dir, 0755);
    for (k = 0; k < sizeof LIMPIAR / sizeof LIMPIAR[0]; k++) remove(ruta(LIMPIAR[k]));
    unsetenv("SCON4_VENTANA_FORMATO"), unsetenv("SCON4_VENTANA_MARCADOR"), unsetenv("SCON4_VENTANA_IDIOMA");

    /* 1. sin fichero: por defecto (960×544 16:9, ss 1, sin MSAA, sonido completo), sin aviso, nada pendiente, nada que guardar */
    r = vo_cargar(ruta("nuevo.ini"));
    CHECK(r == 0 && vo_aviso()[0] == 0);
    valores(v);
    CHECK(v[VO_RESOLUCION] == 0 && v[VO_ASPECTO] == 0 && v[VO_SS] == 0 && v[VO_MSAA] == 0 && v[VO_REDUCIDO] == 0);
    for (f = 0; f < VO_FILAS; f++) CHECK(!vo_pendiente(f));
    vo_imagen_tam(&im);
    CHECK(im.ancho == 960 && im.alto == 544 && im.ancho169 == 1 && im.ss == 1 && im.marcador == 0);
    CHECK(im.k169 > 0.7555f && im.k169 < 0.7557f); /* (640/480)·544/960, lo de banco_gl pres=169 */
    CHECK(vo_msaa_arranque() == 0 && !vo_cambiado());
    CHECK(vo_guardar() == 0 && !existe(ruta("nuevo.ini")));
    /* las filas */
    CHECK(vo_fila(-1) == NULL && vo_fila(VO_FILAS) == NULL);
    CHECK(vo_fila(VO_MSAA)->cuando == VO_AL_REINICIAR && vo_fila(VO_REDUCIDO)->cuando == VO_AL_MOMENTO && vo_fila(VO_RESOLUCION)->cuando == VO_AL_CERRAR);
    CHECK(vo_fila(VO_REDUCIDO)->pestana == VO_PEST_SONIDO && vo_fila(VO_SS)->pestana == VO_PEST_IMAGEN);
    CHECK(vo_poner(VO_SS, 2) == -1 && vo_poner(VO_FILAS, 0) == -1 && vo_poner(VO_SS, -1) == -1 && vo_valor(VO_SS) == 0);

    /* 2. los tamaños del EFB de las 6 combinaciones (gxgl_tam como banco_gl y gxgl_render --escala alto/480 [--aspecto 960:544]) */
    {
        static const unsigned T[2][3][2] = {{{960, 544}, {847, 480}, {480, 272}}, {{725, 544}, {640, 480}, {363, 272}}};
        int a, res;
        for (a = 0; a < 2; a++)
            for (res = 0; res < 3; res++) {
                vo_poner(VO_ASPECTO, a), vo_poner(VO_RESOLUCION, res);
                vo_imagen_tam(&im);
                vo_valor_txt(VO_RESOLUCION, res, 0, b, sizeof b);
                printf("  %s %s: EFB %ux%u (esc %.4f×%.4f, k169 %.4f)\n", a ? "4:3 " : "16:9", b, im.ancho, im.alto, (double)im.esc_x, (double)im.esc_y,
                       (double)im.k169);
                CHECK(im.ancho == T[a][res][0] && im.alto == T[a][res][1] && im.ancho169 == !a);
                snprintf(b + 32, 32, "%ux%u", T[a][res][0], T[a][res][1]);
                CHECK(strcmp(b, b + 32) == 0);
                CHECK(vo_pendiente(VO_RESOLUCION) == (res != 0) && vo_pendiente(VO_ASPECTO) == (a != 0));
            }
    }

    /* 3. ida y vuelta: todas las filas a otro valor, guardar, cargar en limpio */
    {
        static const char T[] = "# mi comentario\n[sonido]\nvolumen = 80   # el mío\n";
        escribir(ruta("ida.ini"), T, sizeof T - 1);
    }
    CHECK(vo_cargar(ruta("ida.ini")) == 0);
    CHECK(vo_poner(VO_RESOLUCION, 2) == VO_AL_CERRAR && vo_poner(VO_ASPECTO, 1) == VO_AL_CERRAR && vo_poner(VO_SS, 1) == VO_AL_CERRAR);
    CHECK(vo_poner(VO_MSAA, 2) == VO_AL_REINICIAR && vo_poner(VO_REDUCIDO, 1) == VO_AL_MOMENTO);
    for (f = 0; f < VO_FILAS; f++) CHECK(vo_pendiente(f) == (f != VO_REDUCIDO && f < VO_CAPA_CAJAS)); /* T9.16b (B): Visor y Colores, al momento */
    CHECK(vo_cambiado() && vo_guardar() == 0 && !vo_cambiado());
    {
        const char* t = leer(ruta("ida.ini"));
        printf("--- ida.ini ---\n%s---\n", t);
        CHECK(strstr(t, "# mi comentario\n") == t && strstr(t, "volumen = 80   # el mío\n") != NULL);
        CHECK(strstr(t, "[imagen]\n") && strstr(t, "resolucion = 272\n") && strstr(t, "ss = 2\n") && strstr(t, "msaa = 4x\n"));
        CHECK(strstr(t, "reducido = si\n") && strstr(t, "formato = 4:3\n"));
    }
    valores(v);
    CHECK(vo_cargar(ruta("ida.ini")) == 0 && vo_aviso()[0] == 0);
    valores(w);
    CHECK(memcmp(v, w, sizeof v) == 0);
    CHECK(eo_opciones()->vol_general == 80);
    CHECK(vo_msaa_arranque() == 2); /* 4x = SCE_GXM_MULTISAMPLE_4X */
    for (f = 0; f < VO_FILAS; f++) CHECK(!vo_pendiente(f)); /* lo del arranque está en uso */
    vo_imagen_tam(&im);
    CHECK(im.ancho == 363 && im.alto == 272 && im.ancho169 == 0 && im.ss == 2);
    /* nada que guardar = no se escribe; volver al valor del fichero tampoco */
    vo_poner(VO_SS, 0), vo_poner(VO_SS, 1);
    CHECK(!vo_cambiado() && vo_guardar() == 0);
    /* restablecer la imagen: por defecto otra vez (y el fichero lo dice) */
    vo_restablecer(VO_PEST_IMAGEN);
    valores(v);
    CHECK(v[VO_RESOLUCION] == 0 && v[VO_ASPECTO] == 0 && v[VO_SS] == 0 && v[VO_MSAA] == 0 && v[VO_REDUCIDO] == 1);
    CHECK(vo_guardar() == 0 && vo_cargar(ruta("ida.ini")) == 0);
    valores(w);
    CHECK(memcmp(v, w, sizeof v) == 0);

    /* 4. fuera de rango y mal escritos: TODO por defecto (RKO 08/12/26 17:49 — T9.16a (A), decisión del usuario; antes «se toma lo que vale»), con aviso;
     * el formato mal escrito queda en 16:9; guardar aparta el viejo como .roto */
    {
        static const char T[] = "[imagen]\nresolucion = 500\nss = 2\nmsaa = 8x\n[sonido]\nreducido = quiza\nvolumen = 70\n[pantalla]\nformato = 21:9\n";
        escribir(ruta("fuera.ini"), T, sizeof T - 1);
        r = vo_cargar(ruta("fuera.ini"));
        printf("fuera.ini: vo_cargar %d, aviso «%s»\n", r, vo_aviso());
        CHECK(r == 1 && vo_aviso()[0] != 0);
        valores(v);
        /* todo por defecto: ss = 1 (no el 2 que valía), el volumen 100 (no 70) y un «formato» mal escrito en 16:9 (en el PC, eo_cargar sin vita_opciones
         * sigue dejando 4:3: no cambia) */
        CHECK(v[VO_RESOLUCION] == 0 && v[VO_SS] == 0 && v[VO_MSAA] == 0 && v[VO_REDUCIDO] == 0 && v[VO_ASPECTO] == 0);
        CHECK(eo_opciones()->vol_general == 100 && eo_opciones()->formato == 1);
        CHECK(vo_guardar() == 0 && !existe(ruta("fuera.ini.roto"))); /* sin cambios: el fichero se queda (y el aviso vuelve al arrancar) */
        vo_poner(VO_MSAA, 1);
        CHECK(vo_guardar() == 0 && existe(ruta("fuera.ini.roto")));
        CHECK(strcmp(leer(ruta("fuera.ini.roto")), T) == 0);
        r = vo_cargar(ruta("fuera.ini"));
        CHECK(r == 0 && vo_aviso()[0] == 0);
        valores(w);
        CHECK(w[VO_MSAA] == 1 && w[VO_SS] == 0 && w[VO_RESOLUCION] == 0 && w[VO_ASPECTO] == 0);
        CHECK(eo_opciones()->vol_general == 100); /* lo del roto no vuelve */
    }

    /* 5. fichero roto: basura binaria y una sección sin cerrar */
    {
        char basura[300];
        for (i = 0; i < (int)sizeof basura; i++) basura[i] = (char)((i * 37 + 11) & 0xFF);
        memcpy(basura, "[imag\n", 6);
        escribir(ruta("roto.ini"), basura, sizeof basura);
        r = vo_cargar(ruta("roto.ini"));
        printf("roto.ini: vo_cargar %d, aviso «%s»\n", r, vo_aviso());
        CHECK(r == 1);
        valores(v);
        CHECK(v[VO_RESOLUCION] == 0 && v[VO_ASPECTO] == 0 && v[VO_SS] == 0 && v[VO_MSAA] == 0 && v[VO_REDUCIDO] == 0);
        vo_poner(VO_REDUCIDO, 1);
        CHECK(vo_guardar() == 0 && existe(ruta("roto.ini.roto")) && vo_cargar(ruta("roto.ini")) == 0 && vo_valor(VO_REDUCIDO) == 1);
    }

    /* 6. textos: los valores en los dos idiomas, nunca vacíos */
    for (f = 0; f < VO_FILAS; f++)
        for (i = 0; i < vo_fila(f)->n; i++) {
            vo_valor_txt(f, i, 0, b, sizeof b);
            CHECK(b[0] != 0);
            vo_valor_txt(f, i, 1, b, sizeof b);
            CHECK(b[0] != 0);
        }
    vo_valor_txt(VO_SS, 5, 0, b, sizeof b);
    CHECK(b[0] == 0);

    /* RKO (10/12/26 08:08) — T9.16b (B): 7. Visor y Colores: los de serie (= eo_por_defecto), las pestañas, cada fila a cada valor y vuelta del .ini,
     * un color fuera de la paleta («propio», que se conserva), restablecer por pestaña y los nombres de las pestañas */
    {
        static const char T[] = "# mis colores\n[colores]\np2 = 123456   # el mío\n";
        int g;
        escribir(ruta("colores.ini"), T, sizeof T - 1);
        CHECK(vo_cargar(ruta("colores.ini")) == 0 && vo_aviso()[0] == 0);
        valores(v);
        /* de serie: capas apagadas, sin proyectiles/agarres/rastro, esferas en gris, rastro 10; P1 azul cielo, cajas rojo y naranja, relleno 28/255,
         * grosor 1, panel 100 %; P2 = 123456, «propio» */
        CHECK(v[VO_CAPA_CAJAS] == 0 && v[VO_CAPA_PANEL] == 0 && v[VO_CAPA_HISTORIAL] == 0 && v[VO_PROYECTILES] == 0 && v[VO_AGARRES] == 0);
        CHECK(v[VO_ESFERAS_APAGADAS] == 1 && v[VO_RASTRO] == 0 && v[VO_RASTRO_FRAMES] == 1);
        CHECK(v[VO_COLOR_P1] == 0 && v[VO_COLOR_GOLPEA] == 4 && v[VO_COLOR_OCUPADA] == 5 && v[VO_RELLENO] == 1 && v[VO_GROSOR] == 1 && v[VO_TAMANO_PANEL] == 2);
        CHECK(v[VO_COLOR_P2] == vo_fila(VO_COLOR_P2)->n);
        /* RKO (10/12/26 09:36) — T9.16b (B): decisión del usuario (AVISOS 09:19): panel e historial no se ofrecen en la Vita; el resto sí */
        for (g = -1; g <= VO_FILAS; g++) CHECK(vo_oculta(g) == (g == VO_CAPA_PANEL || g == VO_CAPA_HISTORIAL));
        vo_valor_txt(VO_COLOR_P2, v[VO_COLOR_P2], 0, b, sizeof b);
        printf("P2 del .ini: «%s»\n", b);
        CHECK(strcmp(b, "propio (#123456)") == 0);
        CHECK(vo_poner(VO_COLOR_P2, vo_fila(VO_COLOR_P2)->n) == -1); /* «propio» no se elige */
        for (f = VO_CAPA_CAJAS; f < VO_FILAS; f++) {
            CHECK(vo_fila(f)->cuando == VO_AL_MOMENTO && !vo_pendiente(f));
            CHECK(vo_fila(f)->pestana == (f < VO_COLOR_P1 ? VO_PEST_VISOR : VO_PEST_COLORES));
        }
        /* cada fila a cada uno de sus valores, guardar, recargar en limpio: el mismo índice (y P1 = Rosa con la opacidad de antes) */
        for (g = 0; g < 10; g++) {
            for (f = VO_CAPA_CAJAS; f < VO_FILAS; f++) CHECK(vo_poner(f, (g + f) % vo_fila(f)->n) == VO_AL_MOMENTO);
            valores(v);
            CHECK(vo_guardar() == 0 && vo_cargar(ruta("colores.ini")) == 0 && vo_aviso()[0] == 0);
            valores(w);
            for (f = VO_CAPA_CAJAS; f < VO_FILAS; f++) CHECK(v[f] == w[f] && v[f] == (g + f) % vo_fila(f)->n);
        }
        vo_poner(VO_COLOR_P1, 8);
        CHECK(eo_opciones()->jugador[0].r == 255 && eo_opciones()->jugador[0].g == 105 && eo_opciones()->jugador[0].b == 180 &&
              eo_opciones()->jugador[0].a == 255);
        vo_poner(VO_CAPA_CAJAS, 1), vo_poner(VO_CAPA_HISTORIAL, 1), vo_poner(VO_CAPA_PANEL, 0);
        CHECK(eo_opciones()->capas == 5u);
        CHECK(vo_guardar() == 0);
        {
            const char* t = leer(ruta("colores.ini"));
            printf("--- colores.ini ---\n%s---\n", t);
            CHECK(strstr(t, "# mis colores\n") == t && strstr(t, "[visor]") && strstr(t, "[colores]") && strstr(t, "p1 = ff69b4"));
        }
        /* restablecer por pestaña: solo la suya */
        vo_restablecer(VO_PEST_VISOR);
        valores(v);
        CHECK(v[VO_CAPA_CAJAS] == 0 && v[VO_CAPA_HISTORIAL] == 0 && v[VO_ESFERAS_APAGADAS] == 1 && v[VO_RASTRO_FRAMES] == 1 && v[VO_COLOR_P1] == 8);
        vo_restablecer(VO_PEST_COLORES);
        valores(v);
        CHECK(v[VO_COLOR_P1] == 0 && v[VO_COLOR_P2] == 1 && v[VO_COLOR_GOLPEA] == 4 && v[VO_COLOR_OCUPADA] == 5 && v[VO_RELLENO] == 1 && v[VO_GROSOR] == 1 &&
              v[VO_TAMANO_PANEL] == 2);
        {
            EntrenoOpciones d;
            eo_por_defecto(&d);
            CHECK(memcmp(&d.caja_golpea, &eo_opciones()->caja_golpea, sizeof d.caja_golpea) == 0 && d.relleno_esferas == eo_opciones()->relleno_esferas);
        }
        CHECK(!strcmp(vo_pestana_nombre(VO_PEST_COLORES, 0), "Colores") && !strcmp(vo_pestana_nombre(VO_PEST_MANDOS, 1), "Controls") &&
              vo_pestana_nombre(VO_PESTANAS, 0)[0] == 0);
    }
    if (fallos) fprintf(stderr, "vita_opciones: %d fallos\n", fallos);
    else printf("vita_opciones: OK\n");
    return fallos != 0;
}
