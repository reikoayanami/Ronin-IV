/* RKO (12/11/26 18:40) — T7.21b (A): las opciones del entrenamiento (port/src/gfx/entreno_opciones.cpp, eo_*) sin ventana ni juego: valores
 * por defecto (= T7.21a salvo lo decidido por el usuario), lectura (comentarios, mayúsculas, «0,5», CRLF, BOM), escritura que
 * conserva el fichero (solo cambia el valor de lo que cambia; lo que falta, al final de su sección), nada que guardar = no se
 * escribe, valores fuera de rango y mal escritos (error con línea), y la precedencia del entorno (SCON4_VENTANA_VISOR y
 * SCON4_VENTANA_TARJETAS mandan al arrancar y no se cuelan en el fichero). Argumento: la carpeta de trabajo (nunca ~/.config:
 * siempre SCON4_ENTRENO_INI).
 * RKO (15/11/26 08:18) — T8.3 (B): + la sección [sonido] (volumen, musica, silencio, sin_hueco): valores por defecto (100, 100, no, no),
 * lectura, rangos 0-100, errores con línea, guardar conservando comentarios y la sección nueva al final de un fichero que no la tiene.
 * RKO (15/11/26 12:25) — T8.3b (A): + la sección [interfaz] (idioma = es | en, color = gris … rosa): por defecto es y gris; lectura (mayúsculas,
 * comentarios), errores con línea, guardar solo lo que cambia, SCON4_VENTANA_IDIOMA / SCON4_VENTANA_TEMA por encima (no se cuelan en el
 * fichero salvo que se cambien), y que eo_cargar fija el idioma de tx() (textos.h). La sección nueva se añade al final de un fichero
 * que no la tiene (el «esperado» de 4 lleva ahora [interfaz] detrás de [sonido], como T8.3 añadió [sonido]).
 * RKO (20/11/26 07:14) — T8.17 (C): [sonido] efectos = 0-100 (100) y mono = si | no (no): por defecto, del fichero, fuera de rango y en lo que se escribe.
 * RKO (06/12/26 17:47) — T9.14 (A): [sonido] reducido = si | no (no): por defecto, del fichero y en lo que se escribe (tras mono). */
#include "entreno.h"
#include "textos.h" /* T8.3b (A): tx_idioma */
#include "tema.h"   /* RKO (15/11/26 12:40) — T8.3b (R): las claves del INI de los colores = las de tema.cpp */

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>

#include <sys/stat.h>

static int fallos;
#define CHECK(c)                                                                         \
    do {                                                                                 \
        if (!(c)) std::fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c), fallos++; \
    } while (0)

static std::string dir;

static std::string ruta(const char* nombre) { return dir + "/" + nombre; }

static void escribir(const std::string& r, const std::string& t) {
    FILE* f = std::fopen(r.c_str(), "wb");
    if (!f) {
        std::fprintf(stderr, "no se puede escribir %s\n", r.c_str());
        std::exit(2);
    }
    std::fwrite(t.data(), 1, t.size(), f);
    std::fclose(f);
}

static std::string leer(const std::string& r) {
    std::string t;
    FILE* f = std::fopen(r.c_str(), "rb");
    if (!f) return "(no existe)";
    char b[4096];
    size_t n;
    while ((n = std::fread(b, 1, sizeof b, f)) > 0) t.append(b, n);
    std::fclose(f);
    return t;
}

static bool existe(const std::string& r) {
    struct stat st;
    return stat(r.c_str(), &st) == 0;
}

/* carga con este fichero (la ruta se fija por SCON4_ENTRENO_INI en cada carga) */
static int cargar(const std::string& r) {
    setenv("SCON4_ENTRENO_INI", r.c_str(), 1);
    return eo_cargar();
}

static bool mismo_color(EoColor a, EoColor b) { return a.r == b.r && a.g == b.g && a.b == b.b && a.a == b.a; }

int main(int argc, char** argv) {
    dir = argc > 1 ? argv[1] : ".";
    mkdir(dir.c_str(), 0755);
    unsetenv("SCON4_VENTANA_VISOR");
    unsetenv("SCON4_VENTANA_TARJETAS");
    unsetenv("SCON4_VENTANA_FORMATO"); /* RKO (13/11/26 07:30) — T7.22b (C) */
    unsetenv("SCON4_VENTANA_MARCADOR"); /* RKO (13/11/26 20:52) — T7.24a (A) */
    unsetenv("SCON4_VENTANA_FRANJAS");
    unsetenv("SCON4_VENTANA_MARCO");
    unsetenv("SCON4_MARCOS_DIR");
    unsetenv("SCON4_ENTRENO_INI");
    unsetenv("SCON4_VENTANA_IDIOMA"); /* RKO (15/11/26 12:25) — T8.3b (A) */
    unsetenv("SCON4_VENTANA_TEMA");
    /* los ficheros de una pasada anterior de esta misma prueba (en su carpeta de la build), para empezar sin ellos */
    for (const char* n : {"interfaz.ini", "interfaz_nuevo.ini", "interfaz_env.ini" /* T8.3b (A) */, "sonido.ini", "sonido_nuevo.ini" /* T8.3 (B) */, "nuevo.ini", "mano.ini", "malo.ini", "bien.ini", "entorno.ini", "formato.ini", "formato_nuevo.ini", "xdg/scon4/entreno.ini",
                          "pantalla.ini", "pantalla_nueva.ini", "pantalla_sin.ini", "pantalla_env.ini", "pantalla_env2.ini", "marcos/b.png", "marcos/a.png", "marcos/nota.txt", "marcos/C.PNG"}) std::remove(ruta(n).c_str());

    /* 1) sin cargar nada: los valores por defecto (eo_opciones nunca es NULL y no lee el fichero) */
    const EntrenoOpciones* o = eo_opciones();
    CHECK(o != nullptr && o == eo_mutables());
    CHECK(o->capas == 0 && o->tarjetas == -1);
    CHECK(mismo_color(o->jugador[0], EoColor{64, 191, 255, 255}) && mismo_color(o->jugador[3], EoColor{230, 110, 255, 255}));
    CHECK(mismo_color(o->caja_golpea, EoColor{255, 40, 40, 105}) && mismo_color(o->caja_ocupada, EoColor{255, 150, 25, 60}));
    CHECK(std::lround(o->relleno_esferas * 255.f) == 28 && o->grosor == 1.f && o->escala_panel == 1.f);
    CHECK(o->esferas_apagadas == 1 && o->rastro == 0 && o->rastro_frames == 10);
    CHECK(o->acompanantes == 0 && o->ocultar_con_menus == 1 && o->compacto_43 == 1 && o->formato == 0);
    CHECK(o->marcador == 0 && o->franjas == 0 && std::strcmp(o->marco, "serie") == 0); /* RKO (13/11/26 20:52) — T7.24a (A): centrado, negras, serie */
    CHECK(eo_formato_disponible() == 1); /* RKO (13/11/26 07:30) — T7.22b (C): el 16:9 existe */
    CHECK(o->proyectiles == 0 && mismo_color(o->proyectil_golpea, EoColor{255, 64, 64, 105})); /* RKO (13/11/26 19:11) — T7.23 (A): apagada */
    CHECK(o->agarres == 0 && mismo_color(o->agarre_rango, EoColor{255, 200, 50, 40}) && /* RKO (13/11/26 19:24) — T7.23 (B): apagada */
          mismo_color(o->agarre_conecta, EoColor{60, 255, 110, 90}));
    CHECK(o->vol_general == 100 && o->vol_musica == 100 && o->silencio == 0 && o->sin_hueco == 0); /* RKO (15/11/26 08:18) — T8.3 (B) */
    EntrenoOpciones d;
    eo_por_defecto(&d);
    CHECK(std::memcmp(&d, o, sizeof d) == 0);

    /* 2) un fichero que no existe: valores por defecto, sin error; nada cambiado → eo_guardar no lo crea */
    const std::string nuevo = ruta("nuevo.ini");
    CHECK(!existe(nuevo));
    CHECK(cargar(nuevo) == 0);
    CHECK(std::strcmp(eo_ruta(), nuevo.c_str()) == 0);
    CHECK(std::memcmp(&d, eo_opciones(), sizeof d) == 0);
    CHECK(eo_cambiado() == 0 && eo_guardar() == 0 && !existe(nuevo));

    /* 3) un cambio: lo crea entero y comentado; al releerlo, lo mismo; y ya no hay nada que guardar */
    eo_mutables()->rastro = 1;
    eo_mutables()->grosor = 1.75f;
    eo_mutables()->jugador[1] = EoColor{1, 2, 3, 4};
    eo_mutables()->proyectiles = 1; /* T7.23 (A) */
    eo_mutables()->agarres = 1;     /* T7.23 (B) */
    CHECK(eo_cambiado() == 1);
    CHECK(eo_guardar() == 0 && existe(nuevo));
    CHECK(eo_cambiado() == 0);
    const std::string t_nuevo = leer(nuevo);
    CHECK(t_nuevo.find("[visor]\n") != std::string::npos && t_nuevo.find("[colores]\n") != std::string::npos);
    CHECK(t_nuevo.find("rastro = si\n") != std::string::npos && t_nuevo.find("grosor = 1.75\n") != std::string::npos);
    CHECK(t_nuevo.find("p2 = 01020304\n") != std::string::npos && t_nuevo.find("p1 = 40bfff\n") != std::string::npos);
    CHECK(t_nuevo.find("relleno_esferas = 0.11\n") != std::string::npos && t_nuevo.find("\n# formato = 16:9   (sin esta línea") != std::string::npos);
    CHECK(t_nuevo[0] == '#');
    CHECK(t_nuevo.find("proyectiles = si\n") != std::string::npos && t_nuevo.find("proyectil_golpea = ff404069\n") != std::string::npos); /* T7.23 (A) */
    CHECK(cargar(nuevo) == 0);
    CHECK(eo_opciones()->rastro == 1 && std::fabs(eo_opciones()->grosor - 1.75f) < 1e-6f);
    CHECK(mismo_color(eo_opciones()->jugador[1], EoColor{1, 2, 3, 4}));
    CHECK(eo_opciones()->proyectiles == 1); /* T7.23 (A) */
    CHECK(eo_opciones()->agarres == 1);     /* T7.23 (B) */
    CHECK(t_nuevo.find("agarres = si\n") != std::string::npos && t_nuevo.find("agarre_conecta = 3cff6e5a\n") != std::string::npos);
    CHECK(std::lround(eo_opciones()->relleno_esferas * 255.f) == 28); /* 0.11 · 255 = 28,05 */
    CHECK(eo_cambiado() == 0 && eo_guardar() == 0 && leer(nuevo) == t_nuevo);

    /* 4) un fichero escrito a mano: comentarios, mayúsculas, espacios, «0,5», CRLF, BOM, comentario al final, claves que faltan */
    const std::string mano = ruta("mano.ini");
    const std::string t_mano =
        "\xef\xbb\xbf# mi entreno.ini\n"
        "; otro comentario\n"
        "\n"
        "[Visor]\n"
        "  CAPAS =  cajas ,historial   # las que quiero\n"
        "tarjetas=no\r\n"
        "acompanantes = sí\n"
        "\n"
        "# los colores, a mi gusto\n"
        "[colores]\n"
        "p3 = #FFAA00\n"
        "escala_panel = 0,8\n"
        "relleno_esferas = 0\n"
        "\n"
        "# fin\n";
    escribir(mano, t_mano);
    CHECK(cargar(mano) == 0);
    o = eo_opciones();
    CHECK(o->capas == 5 && o->tarjetas == 0 && o->acompanantes == 1);
    CHECK(mismo_color(o->jugador[2], EoColor{255, 170, 0, 255}) && std::fabs(o->escala_panel - 0.8f) < 1e-6f && o->relleno_esferas == 0.f);
    CHECK(o->rastro == 0 && o->compacto_43 == 1 && mismo_color(o->jugador[0], d.jugador[0])); /* lo que no dice, por defecto */
    /* nada cambiado: no se toca (ni siquiera para añadir lo que falta) */
    CHECK(eo_guardar() == 0 && leer(mano) == t_mano);
    /* cambia una cosa que está (con su comentario al final) y otra que no está en una sección que sí, y otra de [pantalla] no */
    eo_mutables()->capas = 7;
    eo_mutables()->rastro_frames = 25;
    eo_mutables()->escala_panel = 0.8f; /* igual: su línea («0,8») no se toca */
    CHECK(eo_cambiado() == 1 && eo_guardar() == 0);
    const std::string esperado =
        "# mi entreno.ini\n" /* el BOM no se conserva */
        "; otro comentario\n"
        "\n"
        "[Visor]\n"
        "  CAPAS =  todo   # las que quiero\n"
        "tarjetas=no\r\n"
        "acompanantes = sí\n"
        "esferas_apagadas = si\n"
        "rastro = no\n"
        "rastro_frames = 25\n"
        "ocultar_con_menus = si\n"
        "proyectiles = no\n" /* T7.23 (A): las claves nuevas que faltan, en el orden de CLAVES */
        "agarres = no\n"     /* T7.23 (B) */
        "compacto_43 = si\n"
        "\n"
        "# los colores, a mi gusto\n"
        "[colores]\n"
        "p3 = #FFAA00\n"
        "escala_panel = 0,8\n"
        "relleno_esferas = 0\n"
        "p1 = 40bfff\n"
        "p2 = 8cff5a\n"
        "p4 = e66eff\n"
        "caja_golpea = ff282869\n"
        "caja_ocupada = ff96193c\n"
        "proyectil_golpea = ff404069\n" /* T7.23 (A) */
        "agarre_rango = ffc83228\n"     /* T7.23 (B) */
        "agarre_conecta = 3cff6e5a\n"
        "grosor = 1.0\n"
        "\n"
        "# fin\n"
        "\n"
        "[pantalla]\n" /* T7.24a (A): formato y franjas sin tocar no se escriben (dependen de la ventana) */
        "marcador = centrado\n"
        "marco = serie\n"
        "\n"
        "[sonido]\n" /* RKO (15/11/26 08:18) — T8.3 (B): la sección nueva, al final */
        "volumen = 100\n"
        "musica = 100\n"
        "efectos = 100\n" /* RKO (20/11/26 07:14) — T8.17 (C) */
        "silencio = no\n"
        "sin_hueco = no\n"
        "mono = no\n" /* T8.17 (C) */
        "reducido = no\n" /* T9.14 (A) */
        "\n"
        "[interfaz]\n" /* RKO (15/11/26 12:25) — T8.3b (A): la sección nueva, al final */
        "idioma = es\n"
        "color = gris\n"
        "\n"
        "[red]\n" /* RKO (12/12/26 12:46) — T10.10: la sección nueva, al final */
        "puerto = 7654\n"
        "retardo = 2\n"
        "ultima_ip = ninguna\n"
        "nombre = auto\n"; /* RKO (12/12/26 18:30) — T10.11b */
    const std::string t2 = leer(mano);
    CHECK(t2 == esperado);
    if (t2 != esperado) std::fprintf(stderr, "--- salida:\n%s--- esperado:\n%s---\n", t2.c_str(), esperado.c_str());
    CHECK(cargar(mano) == 0 && eo_opciones()->capas == 7 && eo_opciones()->rastro_frames == 25 && eo_opciones()->tarjetas == 0);

    /* 5) mal escritos y fuera de rango: error (y lo demás, leído) */
    const char* const malos[] = {
        "[visor]\nrastro_frames = 31\n", "[visor]\nrastro_frames = 0\n", "[visor]\nrastro_frames = 3.5\n",
        "[colores]\ngrosor = 0.4\n",     "[colores]\ngrosor = 3.01\n",    "[colores]\nescala_panel = 2\n",
        "[colores]\nrelleno_esferas = -0.1\n", "[colores]\np1 = 12345\n", "[colores]\np1 = 12345g\n",
        "[visor]\ncapas = cajas, todas, nadas\n", "[visor]\ntarjetas = quizá\n", "[visor]\nrastro = 2\n",
        "[visor]\nno_existo = 1\n", "[otra]\nx = 1\n", "[visor]\nrastro\n", "[visor\nrastro = si\n",
        "[pantalla]\nformato = 16:10\n", "[pantalla]\nformato = 169\n", "rastro = si\n" /* fuera de sección */, /* T7.22b (C): 16:9 ya vale */
        /* RKO (12/12/26 12:46) — T10.10 */
        "[red]\nultima_ip = 1.2.3\n", "[red]\nultima_ip = 256.1.1.1\n", "[red]\nultima_ip = 1.2.3.4x\n", "[red]\npuerto = 80\n",
        "[red]\nretardo = 16\n",
    };
    for (const char* t : malos) {
        const std::string r = ruta("malo.ini");
        escribir(r, t);
        const int rc = cargar(r);
        CHECK(rc == -1);
        if (rc != -1) std::fprintf(stderr, "  (aceptado: «%s»)\n", t);
    }
    escribir(ruta("bien.ini"), "[visor]\nrastro_frames = 30\nrastro = 1\n[colores]\ngrosor = 3\nescala_panel = 0.6\nrelleno_esferas = 1\n");
    CHECK(cargar(ruta("bien.ini")) == 0 && eo_opciones()->rastro_frames == 30 && eo_opciones()->grosor == 3.f);

    /* 6) el entorno manda al arrancar y no se cuela en el fichero */
    const std::string env = ruta("entorno.ini");
    const std::string t_env = "[visor]\ncapas = cajas\ntarjetas = auto\n";
    escribir(env, t_env);
    setenv("SCON4_VENTANA_VISOR", "panel,historial", 1);
    setenv("SCON4_VENTANA_TARJETAS", "0", 1);
    CHECK(cargar(env) == 0);
    CHECK(eo_opciones()->capas == 6 && eo_opciones()->tarjetas == 0);
    CHECK(eo_cambiado() == 0 && eo_guardar() == 0 && leer(env) == t_env); /* lo del entorno no es un cambio */
    eo_mutables()->rastro = 1; /* otro cambio: se guarda, pero capas y tarjetas siguen siendo las del fichero */
    CHECK(eo_guardar() == 0);
    CHECK(leer(env).find("capas = cajas\n") != std::string::npos && leer(env).find("tarjetas = auto\n") != std::string::npos);
    CHECK(leer(env).find("rastro = si\n") != std::string::npos);
    eo_mutables()->capas = 4; /* cambiada en el menú: ahora sí va al fichero */
    CHECK(eo_cambiado() == 1 && eo_guardar() == 0);
    CHECK(leer(env).find("capas = historial\n") != std::string::npos && leer(env).find("tarjetas = auto\n") != std::string::npos);
    CHECK(eo_cambiado() == 0);
    setenv("SCON4_VENTANA_TARJETAS", "2", 1);
    CHECK(cargar(env) == -1);
    setenv("SCON4_VENTANA_TARJETAS", "1", 1);
    setenv("SCON4_VENTANA_VISOR", "cajas,nubes", 1);
    CHECK(cargar(env) == -1);
    unsetenv("SCON4_VENTANA_VISOR");
    unsetenv("SCON4_VENTANA_TARJETAS");
    CHECK(cargar(env) == 0 && eo_opciones()->capas == 4 && eo_opciones()->tarjetas == -1);

    /* RKO (13/11/26 07:30) — T7.22b (C): 6b) el formato: 16:9 en el fichero; SCON4_VENTANA_FORMATO manda al arrancar y no se cuela en el fichero */
    {
        const std::string fo = ruta("formato.ini");
        const std::string t_fo = "[pantalla]\nformato = 16:9   # panorámica\n";
        escribir(fo, t_fo);
        CHECK(cargar(fo) == 0 && eo_opciones()->formato == 1 && eo_cambiado() == 0);
        setenv("SCON4_VENTANA_FORMATO", "4:3", 1);
        CHECK(cargar(fo) == 0 && eo_opciones()->formato == 0);
        CHECK(eo_cambiado() == 0 && eo_guardar() == 0 && leer(fo) == t_fo); /* lo del entorno no es un cambio */
        eo_mutables()->formato = 1; /* cambiado en el menú al valor del fichero: nada que guardar */
        CHECK(eo_cambiado() == 0);
        eo_mutables()->formato = 0;
        eo_mutables()->rastro = 1; /* otro cambio: se guarda, el formato sigue siendo el del fichero */
        CHECK(eo_guardar() == 0 && leer(fo).find("formato = 16:9   # panorámica\n") != std::string::npos);
        unsetenv("SCON4_VENTANA_FORMATO");
        CHECK(cargar(fo) == 0 && eo_opciones()->formato == 1);
        eo_mutables()->formato = 0; /* cambiado en el menú: al fichero, conservando el comentario */
        CHECK(eo_cambiado() == 1 && eo_guardar() == 0 && leer(fo).find("formato = 4:3   # panorámica\n") != std::string::npos);
        setenv("SCON4_VENTANA_FORMATO", "16:9", 1);
        CHECK(cargar(fo) == 0 && eo_opciones()->formato == 1);
        for (const char* malo : {"16/9", "ancho", "4:3 ", "1"}) {
            setenv("SCON4_VENTANA_FORMATO", malo, 1);
            CHECK(cargar(fo) == -1);
        }
        unsetenv("SCON4_VENTANA_FORMATO");
        /* sin fichero: 4:3; el fichero nuevo lleva «formato = 16:9» si se elige */
        const std::string fn = ruta("formato_nuevo.ini");
        CHECK(cargar(fn) == 0 && eo_opciones()->formato == 0);
        eo_mutables()->formato = 1;
        CHECK(eo_guardar() == 0 && leer(fn).find("formato = 16:9\n") != std::string::npos);
        CHECK(cargar(fn) == 0 && eo_opciones()->formato == 1);
    }

    /* RKO (13/11/26 20:52) — T7.24a (A): 6c) el marcador, las franjas y el marco: fichero, entorno (manda y no se cuela), errores con línea, guardar
     * conservando comentarios y el fichero nuevo; eo_franjas_defecto como eo_formato_defecto; la carpeta y la lista de marcos */
    {
        const std::string fp = ruta("pantalla.ini");
        const std::string t_fp = "[pantalla]\nformato = 16:9\nmarcador = Estirado  # como Dolphin\nfranjas = marco\nmarco = olas.png\n";
        escribir(fp, t_fp);
        CHECK(cargar(fp) == 0 && eo_opciones()->marcador == 1 && eo_opciones()->franjas == 1 && std::strcmp(eo_opciones()->marco, "olas.png") == 0);
        CHECK(eo_cambiado() == 0);
        setenv("SCON4_VENTANA_MARCADOR", "centrado", 1);
        setenv("SCON4_VENTANA_FRANJAS", "negras", 1);
        setenv("SCON4_VENTANA_MARCO", "SERIE", 1);
        CHECK(cargar(fp) == 0 && eo_opciones()->marcador == 0 && eo_opciones()->franjas == 0 && std::strcmp(eo_opciones()->marco, "serie") == 0);
        CHECK(eo_cambiado() == 0 && eo_guardar() == 0 && leer(fp) == t_fp); /* lo del entorno no es un cambio */
        eo_mutables()->rastro = 1; /* otro cambio: se guarda; lo del entorno, no */
        CHECK(eo_guardar() == 0 && leer(fp).find("marcador = Estirado  # como Dolphin\nfranjas = marco\nmarco = olas.png\n") != std::string::npos);
        eo_mutables()->marcador = 1; /* cambiado en el menú: ya no es lo del entorno → al fichero (que ya decía estirado: igual) */
        std::memcpy(eo_mutables()->marco, "otro.png", 9);
        CHECK(eo_cambiado() == 1 && eo_guardar() == 0 && leer(fp).find("marco = otro.png\n") != std::string::npos &&
              leer(fp).find("marcador = Estirado  # como Dolphin\n") != std::string::npos);
        unsetenv("SCON4_VENTANA_MARCADOR");
        unsetenv("SCON4_VENTANA_FRANJAS");
        unsetenv("SCON4_VENTANA_MARCO");
        CHECK(cargar(fp) == 0 && eo_opciones()->marcador == 1 && eo_opciones()->franjas == 1 && std::strcmp(eo_opciones()->marco, "otro.png") == 0);
        eo_mutables()->marcador = 0, eo_mutables()->franjas = 0;
        std::memcpy(eo_mutables()->marco, "serie", 6);
        CHECK(eo_guardar() == 0 && leer(fp).find("marcador = centrado  # como Dolphin\nfranjas = negras\nmarco = serie\n") != std::string::npos);
        /* mal escritos: en el fichero (con su línea) y en el entorno */
        for (const char* malo : {"[pantalla]\nmarcador = ancho\n", "[pantalla]\nfranjas = marcos\n", "[pantalla]\nmarco = sub/olas.png\n",
                                 "[pantalla]\nmarco = a#b.png\n", "[pantalla]\nmarco = ..\n",
                                 "[pantalla]\nmarco = 0123456789012345678901234567890123456789012345678901234567890123.png\n"}) {
            escribir(ruta("malo.ini"), malo);
            CHECK(cargar(ruta("malo.ini")) == -1);
        }
        escribir(ruta("malo.ini"), "[pantalla]\nmarco = a;b.png\n"); /* «;» pegado al valor no es comentario: nombre que no vale */
        CHECK(cargar(ruta("malo.ini")) == -1);
        const char* const MALOS[][2] = {{"SCON4_VENTANA_MARCADOR", "estirada"}, {"SCON4_VENTANA_MARCADOR", "1"}, {"SCON4_VENTANA_FRANJAS", "si"},
                                        {"SCON4_VENTANA_MARCO", "../x.png"}};
        for (const auto& m : MALOS) {
            setenv(m[0], m[1], 1);
            CHECK(cargar(fp) == -1);
            unsetenv(m[0]);
        }
        /* sin fichero: los de serie; el fichero nuevo los lleva todos, comentados */
        const std::string fn = ruta("pantalla_nueva.ini");
        CHECK(cargar(fn) == 0 && eo_opciones()->marcador == 0 && eo_opciones()->franjas == 0);
        eo_mutables()->marcador = 1;
        CHECK(eo_guardar() == 0);
        const std::string t_fn = leer(fn);
        CHECK(t_fn.find("\nmarcador = estirado\n") != std::string::npos && t_fn.find("\n# franjas = marco   (sin esta línea") != std::string::npos &&
              t_fn.find("\nmarco = serie\n") != std::string::npos && t_fn.find("SCON4_VENTANA_MARCADOR") != std::string::npos);
        /* eo_franjas_defecto: marco con la visible salvo que el fichero o el entorno lo digan; no es un cambio. El fichero nuevo de
         * arriba las lleva comentadas (sin tocar: según la ventana) */
        const std::string fs = ruta("pantalla_sin.ini");
        escribir(fs, "[visor]\nrastro = si\n");
        CHECK(cargar(fn) == 0);
        eo_franjas_defecto(1);
        CHECK(eo_opciones()->franjas == 1);
        CHECK(cargar(fs) == 0);
        eo_franjas_defecto(1);
        CHECK(eo_opciones()->franjas == 1 && eo_cambiado() == 0);
        CHECK(cargar(fp) == 0); /* dice «franjas = negras» */
        eo_franjas_defecto(1);
        CHECK(eo_opciones()->franjas == 0);
        setenv("SCON4_VENTANA_FRANJAS", "negras", 1);
        CHECK(cargar(fs) == 0);
        eo_franjas_defecto(1);
        CHECK(eo_opciones()->franjas == 0); /* el entorno manda */
        unsetenv("SCON4_VENTANA_FRANJAS");
        CHECK(cargar(fs) == 0);
        eo_franjas_defecto(0);
        CHECK(eo_opciones()->franjas == 0); /* la oculta: negras */
        /* RKO (13/11/26 21:18) — T7.24a (A, aviso del orquestador tras las pruebas de B): lo que viene del entorno o del valor por defecto de la ventana
         * NO se escribe al guardar otra cosa; lo que el jugador cambia en el menú, sí. Con la oculta y SCON4_VENTANA_FRANJAS=marco,
         * cambiar el rastro escribía «franjas = negras» y la ventana visible ya no arrancaba con el marco. Igual con el formato. */
        {
            const std::string fe = ruta("pantalla_env.ini");
            escribir(fe, "[visor]\nrastro = no\n");
            setenv("SCON4_VENTANA_FRANJAS", "marco", 1);
            setenv("SCON4_VENTANA_FORMATO", "16:9", 1);
            CHECK(cargar(fe) == 0);
            eo_formato_defecto(0), eo_franjas_defecto(0); /* la oculta */
            CHECK(eo_opciones()->franjas == 1 && eo_opciones()->formato == 1 && eo_cambiado() == 0);
            eo_mutables()->rastro = 1;
            CHECK(eo_guardar() == 0);
            std::string t = leer(fe);
            CHECK(t.find("franjas") == std::string::npos && t.find("formato") == std::string::npos);
            unsetenv("SCON4_VENTANA_FRANJAS");
            unsetenv("SCON4_VENTANA_FORMATO");
            CHECK(cargar(fe) == 0);
            eo_formato_defecto(1), eo_franjas_defecto(1); /* la visible: sus valores, que nadie fijó */
            CHECK(eo_opciones()->franjas == 1 && eo_opciones()->formato == 1);
            /* con la oculta y sin entorno, guardar otra cosa tampoco las fija */
            CHECK(cargar(fe) == 0);
            eo_formato_defecto(0), eo_franjas_defecto(0);
            eo_mutables()->rastro = 0;
            CHECK(eo_guardar() == 0 && leer(fe).find("franjas") == std::string::npos && leer(fe).find("formato") == std::string::npos);
            /* cambiadas en el menú (visible): sí se escriben, y luego mandan aunque la ventana sea otra */
            CHECK(cargar(fe) == 0);
            eo_formato_defecto(1), eo_franjas_defecto(1);
            eo_mutables()->franjas = 0, eo_mutables()->formato = 0;
            CHECK(eo_cambiado() == 1 && eo_guardar() == 0);
            t = leer(fe);
            CHECK(t.find("franjas = negras\n") != std::string::npos && t.find("formato = 4:3\n") != std::string::npos);
            CHECK(cargar(fe) == 0);
            eo_formato_defecto(1), eo_franjas_defecto(1);
            CHECK(eo_opciones()->franjas == 0 && eo_opciones()->formato == 0 && eo_cambiado() == 0);
            /* con el entorno y cambiadas en el menú a otro valor: se escribe lo del menú */
            const std::string fe2 = ruta("pantalla_env2.ini");
            escribir(fe2, "[visor]\nrastro = no\n");
            setenv("SCON4_VENTANA_FRANJAS", "negras", 1);
            CHECK(cargar(fe2) == 0);
            eo_franjas_defecto(1);
            CHECK(eo_opciones()->franjas == 0 && eo_cambiado() == 0);
            eo_mutables()->franjas = 1; /* = el de la ventana visible: es el valor por defecto, no hace falta línea */
            CHECK(eo_guardar() == 0 && leer(fe2).find("franjas") == std::string::npos);
            unsetenv("SCON4_VENTANA_FRANJAS");
            CHECK(cargar(fe2) == 0);
            eo_franjas_defecto(1);
            CHECK(eo_opciones()->franjas == 1);
        }
        /* la carpeta: SCON4_MARCOS_DIR (con «/» al final) y sus PNG por orden, sin lo que no es PNG */
        const std::string md = ruta("marcos");
        mkdir(md.c_str(), 0755);
        for (const char* n : {"b.png", "a.png", "nota.txt", "C.PNG"}) escribir(md + "/" + n, "x");
        setenv("SCON4_MARCOS_DIR", md.c_str(), 1);
        CHECK(cargar(fn) == 0 && std::string(eo_marcos_dir()) == md + "/");
        char ns[4][64];
        CHECK(eo_marcos_lista(ns, 4) == 3 && std::strcmp(ns[0], "C.PNG") == 0 && std::strcmp(ns[1], "a.png") == 0 && std::strcmp(ns[2], "b.png") == 0);
        CHECK(eo_marcos_lista(ns, 1) == 3 && std::strcmp(ns[0], "C.PNG") == 0);
        setenv("SCON4_MARCOS_DIR", (md + "/no_existe").c_str(), 1);
        CHECK(cargar(fn) == 0 && eo_marcos_lista(ns, 4) == 0);
        unsetenv("SCON4_MARCOS_DIR");
#ifdef _WIN32 /* RKO (11/12/26 22:12) — T10.6 (F10): en Windows la de serie sale de APPDATA (%APPDATA%\\scon4\\marcos\\) */
        {
            const char* ad = getenv("APPDATA");
            const std::string ad_antes = ad ? ad : "";
            setenv("APPDATA", (dir + "/appdata").c_str(), 1);
            CHECK(cargar(fn) == 0 && std::string(eo_marcos_dir()) == dir + "/appdata\\scon4\\marcos\\");
            setenv("APPDATA", ad_antes.c_str(), 1);
        }
#else
        setenv("XDG_CONFIG_HOME", (dir + "/xdg").c_str(), 1);
        CHECK(cargar(fn) == 0 && std::string(eo_marcos_dir()) == dir + "/xdg/scon4/marcos/"); /* la de serie (solo el nombre: no se crea) */
        unsetenv("XDG_CONFIG_HOME");
#endif
    }

    /* RKO (15/11/26 08:18) — T8.3 (B): 6d) el sonido: fichero (mayúsculas, comentarios), rangos y errores con línea, guardar solo lo que cambia
     * conservando comentarios, el fichero nuevo comentado y la sección [sonido] que se añade a un fichero que no la tiene */
    {
        const std::string fs = ruta("sonido.ini");
        const std::string t_fs = "# mío\n[Sonido]\nVolumen = 40   # bajito\nmusica=0\nsilencio = sí\n";
        escribir(fs, t_fs);
        CHECK(cargar(fs) == 0);
        CHECK(eo_opciones()->vol_general == 40 && eo_opciones()->vol_musica == 0 && eo_opciones()->silencio == 1 && eo_opciones()->sin_hueco == 0);
        CHECK(eo_cambiado() == 0 && eo_guardar() == 0 && leer(fs) == t_fs);
        eo_mutables()->vol_general = 85;
        eo_mutables()->sin_hueco = 1;
        CHECK(eo_cambiado() == 1 && eo_guardar() == 0);
        const std::string t = leer(fs);
        CHECK(t.find("Volumen = 85   # bajito\nmusica=0\nsilencio = sí\nefectos = 100\nsin_hueco = si\nmono = no\nreducido = no\n") != std::string::npos); /* T8.17 (C): + efectos y mono; T9.14 (A): + reducido */
        CHECK(t.find("[visor]") != std::string::npos); /* lo que faltaba de las otras secciones, añadido */
        CHECK(cargar(fs) == 0 && eo_opciones()->vol_general == 85 && eo_opciones()->sin_hueco == 1 && eo_cambiado() == 0);
        escribir(ruta("bien.ini"), "[sonido]\nvolumen = 0\nmusica = 100\nsilencio = 0\nsin_hueco = 1\n");
        CHECK(cargar(ruta("bien.ini")) == 0 && eo_opciones()->vol_general == 0 && eo_opciones()->vol_musica == 100 && eo_opciones()->sin_hueco == 1);
        /* RKO (20/11/26 07:14) — T8.17 (C): efectos y mono */
        CHECK(eo_opciones()->vol_efectos == 100 && eo_opciones()->mono == 0);
        escribir(ruta("bien.ini"), "[sonido]\nefectos = 30\nmono = si\n");
        CHECK(cargar(ruta("bien.ini")) == 0 && eo_opciones()->vol_efectos == 30 && eo_opciones()->mono == 1 && eo_opciones()->vol_musica == 100);
        escribir(ruta("bien.ini"), "[sonido]\nefectos = 101\n");
        CHECK(cargar(ruta("bien.ini")) != 0);
        escribir(ruta("bien.ini"), "[sonido]\nmono = estereo\n");
        CHECK(cargar(ruta("bien.ini")) != 0);
        /* RKO (06/12/26 17:47) — T9.14 (A): reducido */
        escribir(ruta("bien.ini"), "[sonido]\nmono = no\n");
        CHECK(cargar(ruta("bien.ini")) == 0 && eo_opciones()->reducido == 0);
        escribir(ruta("bien.ini"), "[sonido]\nreducido = si\n");
        CHECK(cargar(ruta("bien.ini")) == 0 && eo_opciones()->reducido == 1 && eo_opciones()->mono == 0);
        for (const char* malo : {"[sonido]\nvolumen = 101\n", "[sonido]\nvolumen = -1\n", "[sonido]\nmusica = 50.5\n", "[sonido]\nmusica = mucho\n",
                                 "[sonido]\nsilencio = 2\n", "[sonido]\nsin_hueco = quizá\n", "[sonido]\nvolumen_general = 50\n", "[sonido]\nvolumen\n"}) {
            escribir(ruta("malo.ini"), malo);
            const int rc = cargar(ruta("malo.ini"));
            CHECK(rc == -1);
            if (rc != -1) std::fprintf(stderr, "  (aceptado: «%s»)\n", malo);
        }
        /* un fichero nuevo: la sección [sonido] entera y comentada */
        const std::string fn = ruta("sonido_nuevo.ini");
        CHECK(cargar(fn) == 0);
        eo_mutables()->vol_musica = 55;
        CHECK(eo_guardar() == 0);
        const std::string tn = leer(fn);
        CHECK(tn.find("\n[sonido]\n# volumen general del port") != std::string::npos && tn.find("\nmusica = 55\n") != std::string::npos &&
              tn.find("\nvolumen = 100\n") != std::string::npos && tn.find("\nsin_hueco = no\n") != std::string::npos);
        CHECK(cargar(fn) == 0 && eo_opciones()->vol_musica == 55 && eo_opciones()->vol_general == 100);
    }

    /* RKO (15/11/26 12:25) — T8.3b (A): 6e) la interfaz: idioma y color */
    {
        EntrenoOpciones d;
        eo_por_defecto(&d);
        CHECK(d.idioma == 0 && d.tema == 0 && EO_TEMAS == 7);
        CHECK(std::strcmp(eo_tema_nombre(0), "gris") == 0 && std::strcmp(eo_tema_nombre(6), "rosa") == 0 && std::strcmp(eo_tema_nombre(3), "amarillo") == 0 &&
              std::strcmp(eo_tema_nombre(7), "gris") == 0 && std::strcmp(eo_tema_nombre(-1), "gris") == 0);
        /* RKO (15/11/26 12:40) — T8.3b (R): EntrenoOpciones.tema es el índice de Tema: mismo número y mismas claves en los dos sitios (si no, el
         * INI diría «verde» y el menú pintaría otro) */
        CHECK(EO_TEMAS == TEMA_NUM);
        for (int k = 0; k < EO_TEMAS; k++) CHECK(std::strcmp(eo_tema_nombre(k), tema_clave(static_cast<Tema>(k))) == 0);
        const std::string fi = ruta("interfaz.ini");
        const std::string t_fi = "# mía\n[Interfaz]\nIdioma = EN   # inglés\ncolor=Naranja\n";
        escribir(fi, t_fi);
        tx_idioma(Idioma::es);
        CHECK(cargar(fi) == 0 && eo_opciones()->idioma == 1 && eo_opciones()->tema == 5);
        CHECK(tx_idioma() == Idioma::en); /* eo_cargar fija el idioma de tx() */
        CHECK(eo_cambiado() == 0 && eo_guardar() == 0 && leer(fi) == t_fi);
        eo_mutables()->tema = 1;
        CHECK(eo_cambiado() == 1 && eo_guardar() == 0);
        std::string t = leer(fi);
        CHECK(t.find("[Interfaz]\nIdioma = EN   # inglés\ncolor=azul\n") != std::string::npos); /* el idioma, sin tocar (se lee igual) */
        eo_mutables()->idioma = 0;
        CHECK(eo_guardar() == 0 && leer(fi).find("Idioma = es   # inglés\n") != std::string::npos);
        CHECK(cargar(fi) == 0 && eo_opciones()->idioma == 0 && eo_opciones()->tema == 1 && tx_idioma() == Idioma::es);
        for (int k = 0; k < EO_TEMAS; k++) { /* los siete, ida y vuelta */
            escribir(ruta("bien.ini"), std::string("[interfaz]\ncolor = ") + eo_tema_nombre(k) + "\nidioma = en\n");
            CHECK(cargar(ruta("bien.ini")) == 0 && eo_opciones()->tema == k && eo_opciones()->idioma == 1);
        }
        for (const char* malo : {"[interfaz]\nidioma = fr\n", "[interfaz]\nidioma = español\n", "[interfaz]\nidioma = \n", "[interfaz]\ncolor = morado\n",
                                 "[interfaz]\ncolor = 3\n", "[interfaz]\ntema = azul\n", "[interfaz]\nidioma\n", "[interfaz]\ncolor = gris azul\n"}) {
            escribir(ruta("malo.ini"), malo);
            const int rc = cargar(ruta("malo.ini"));
            CHECK(rc == -1);
            if (rc != -1) std::fprintf(stderr, "  (aceptado: «%s»)\n", malo);
        }
        /* el entorno manda al arrancar y no se cuela en el fichero */
        const std::string fe = ruta("interfaz_env.ini");
        const std::string t_fe = "[interfaz]\nidioma = es\ncolor = verde\n";
        escribir(fe, t_fe);
        setenv("SCON4_VENTANA_IDIOMA", "en", 1);
        setenv("SCON4_VENTANA_TEMA", "rosa", 1);
        CHECK(cargar(fe) == 0 && eo_opciones()->idioma == 1 && eo_opciones()->tema == 6 && tx_idioma() == Idioma::en && eo_cambiado() == 0);
        eo_mutables()->rastro = 1; /* otra cosa: se guarda, pero el idioma y el color del entorno no */
        CHECK(eo_guardar() == 0);
        t = leer(fe);
        CHECK(t.find("idioma = es\ncolor = verde\n") != std::string::npos && t.find("rosa") == std::string::npos && t.find("= en") == std::string::npos);
        eo_mutables()->tema = 2; /* cambiado en el menú al del fichero (verde): nada que guardar */
        CHECK(eo_cambiado() == 0);
        eo_mutables()->tema = 4; /* cambiado en el menú a otro: se escribe */
        CHECK(eo_cambiado() == 1);
        CHECK(eo_guardar() == 0 && leer(fe).find("color = rojo\n") != std::string::npos && leer(fe).find("idioma = es\n") != std::string::npos);
        for (const char* m : {"fr", "EN_US", "1"}) {
            setenv("SCON4_VENTANA_IDIOMA", m, 1);
            CHECK(cargar(fe) == -1);
        }
        setenv("SCON4_VENTANA_IDIOMA", "es", 1);
        for (const char* m : {"morado", "0", "Grises"}) {
            setenv("SCON4_VENTANA_TEMA", m, 1);
            CHECK(cargar(fe) == -1);
        }
        unsetenv("SCON4_VENTANA_IDIOMA");
        unsetenv("SCON4_VENTANA_TEMA");
        /* un fichero nuevo: la sección [interfaz] entera y comentada */
        const std::string fn = ruta("interfaz_nuevo.ini");
        CHECK(cargar(fn) == 0 && eo_opciones()->idioma == 0 && eo_opciones()->tema == 0 && tx_idioma() == Idioma::es);
        eo_mutables()->idioma = 1;
        CHECK(eo_guardar() == 0);
        const std::string tn = leer(fn);
        CHECK(tn.find("\n[interfaz]\n# idioma de la interfaz del port") != std::string::npos && tn.find("\nidioma = en\n") != std::string::npos &&
              tn.find("\ncolor = gris\n") != std::string::npos && tn.find("SCON4_VENTANA_IDIOMA") != std::string::npos);
        CHECK(cargar(fn) == 0 && eo_opciones()->idioma == 1 && tx_idioma() == Idioma::en);
        tx_idioma(Idioma::es);
    }

    /* 7) la ruta de serie (sin SCON4_ENTRENO_INI) sale de XDG_CONFIG_HOME, sin leer ni escribir nada fuera de la prueba */
    unsetenv("SCON4_ENTRENO_INI");
#ifdef _WIN32 /* RKO (11/12/26 22:12) — T10.6 (F10): en Windows, de APPDATA (%APPDATA%\\scon4\\entreno.ini); nunca el APPDATA de verdad */
    const char* ad7 = getenv("APPDATA");
    const std::string ad7_antes = ad7 ? ad7 : "";
    setenv("APPDATA", (dir + "/appdata").c_str(), 1);
    CHECK(eo_cargar() == 0);
    CHECK(std::string(eo_ruta()) == dir + "/appdata\\scon4\\entreno.ini");
    eo_mutables()->compacto_43 = 0;
    CHECK(eo_guardar() == 0 && existe(dir + "/appdata/scon4/entreno.ini")); /* crea la carpeta */
    setenv("APPDATA", ad7_antes.c_str(), 1);
#else
    setenv("XDG_CONFIG_HOME", (dir + "/xdg").c_str(), 1);
    CHECK(eo_cargar() == 0);
    CHECK(std::string(eo_ruta()) == dir + "/xdg/scon4/entreno.ini");
    eo_mutables()->compacto_43 = 0;
    CHECK(eo_guardar() == 0 && existe(dir + "/xdg/scon4/entreno.ini")); /* crea la carpeta */
#endif

    /* RKO (13/11/26 20:52) — T7.24a (A): el «if (fallos)» estaba antes de este bloque (sus CHECK no contaban): ahora va al final */
    /* RKO (13/11/26 10:53) — T7.22b (sesión con el usuario): 16:9 por defecto con la ventana visible (eo_formato_defecto), salvo que el fichero o el
     * entorno digan otra cosa; no es un cambio que se guarde solo */
    {
        unsetenv("SCON4_VENTANA_FORMATO");
        const std::string sin = ruta("defecto_sin.ini"), con = ruta("defecto_con.ini");
        escribir(sin, "[visor]\nrastro = si\n");
        escribir(con, "[pantalla]\nformato = 4:3\n");
        CHECK(cargar(sin) == 0 && eo_opciones()->formato == 0);
        eo_formato_defecto(1);
        CHECK(eo_opciones()->formato == 1 && eo_cambiado() == 0);
        CHECK(cargar(con) == 0);
        eo_formato_defecto(1);
        CHECK(eo_opciones()->formato == 0); /* el jugador lo guardó en 4:3: se respeta */
        setenv("SCON4_VENTANA_FORMATO", "4:3", 1);
        CHECK(cargar(sin) == 0);
        eo_formato_defecto(1);
        CHECK(eo_opciones()->formato == 0); /* el entorno manda */
        unsetenv("SCON4_VENTANA_FORMATO");
        CHECK(cargar(sin) == 0);
        eo_formato_defecto(0);
        CHECK(eo_opciones()->formato == 0); /* la oculta: 4:3 */
    }
    /* RKO (12/12/26 12:46) — T10.10: [red]: por defecto 7654, 2 y ninguna; una IP se lee, se guarda al cambiar y se vuelve a leer igual */
    {
        const std::string r = ruta("red.ini");
        escribir(r, "[red]\nretardo = 4\nultima_ip = 192.0.2.11\n");
        CHECK(cargar(r) == 0 && eo_opciones()->red_puerto == 7654 && eo_opciones()->red_retardo == 4 && eo_opciones()->red_ip[0] == 192 &&
              eo_opciones()->red_ip[3] == 11);
        eo_mutables()->red_ip[3] = 25;
        eo_mutables()->red_puerto = 7700;
        CHECK(eo_cambiado() == 1 && eo_guardar() == 0);
        const std::string t = leer(r);
        CHECK(t.find("ultima_ip = 192.0.2.25\n") != std::string::npos && t.find("puerto = 7700\n") != std::string::npos);
        CHECK(cargar(r) == 0 && eo_opciones()->red_ip[3] == 25 && eo_opciones()->red_puerto == 7700);
        escribir(r, "[red]\nultima_ip = NINGUNA\n");
        CHECK(cargar(r) == 0 && eo_opciones()->red_ip[0] == 0 && eo_opciones()->red_ip[3] == 0);
    }
    if (fallos) {
        std::fprintf(stderr, "test_entreno_opciones: %d fallos\n", fallos);
        return 1;
    }
    std::printf("test_entreno_opciones: OK\n");
    return 0;
}
