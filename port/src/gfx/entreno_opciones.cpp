/* RKO (12/11/26 18:38) — T7.21b (A): las opciones del entrenamiento del port (entreno.h, eo_*): la struct, sus valores por defecto (los de
 * T7.21a salvo lo que el usuario cambió a propósito el 12/11/26: acompañantes ocultos, compacto en 4:3 y ocultar con los menús
 * del juego), el fichero entreno.ini y el entorno de T7.21a por encima. ADR 006 punto 16b; docs/f7/visor-imagen.md.
 *
 * SOLO C++ estándar (sin ImGui, aurora ni SDL): lo enlazan tal cual las pruebas de C (visor_sobre, visor_paneles) y la propia
 * (test_entreno_opciones). Nada de aquí lee ni escribe la RAM de consola: son opciones de la ventana.
 *
 * EL FICHERO (entreno.ini): SCON4_ENTRENO_INI=RUTA o, por defecto, $XDG_CONFIG_HOME/scon4/entreno.ini o ~/.config/scon4/entreno.ini
 * (como mandos.ini; %APPDATA%\scon4 en Windows, ux0:data/scon4 en la Vita). INI propio y legible:
 *     # comentario (también «;»)          [seccion]          clave = valor   # comentario al final (tras un espacio)
 * Secciones [visor], [colores], [pantalla], [sonido], [interfaz] y [red] (T10.10) (las claves, en CLAVES). Un valor mal escrito, fuera de rango o una clave que no
 * existe es un ERROR (eo_cargar devuelve -1 con «RUTA:LÍNEA: …»: el port no arranca con un fichero que no hace lo que dice); un
 * fichero que no existe NO lo es (valores por defecto). Mayúsculas y minúsculas dan igual en secciones y claves.
 * GUARDAR (eo_guardar, al cerrar el menú): solo si algo cambió desde la última carga o guardado; conserva el fichero tal cual
 * (comentarios, orden, claves que no cambian con su forma de escribirlas) y solo cambia el VALOR de las líneas que cambian; las
 * claves que falten se añaden al final de su sección (y la sección al final del fichero). Si no existe, lo crea entero y
 * comentado (y su carpeta). Escribe RUTA.tmp y renombra.
 * PRECEDENCIA: valores por defecto < fichero < entorno al arrancar (SCON4_VENTANA_VISOR y SCON4_VENTANA_TARJETAS de T7.21a). Lo
 * que puso el entorno no se guarda en el fichero salvo que se cambie en el menú (si sigue con el valor del entorno, en el
 * fichero se queda lo que había).
 *
 * RKO (13/11/26 07:27) — T7.22b (C): EL FORMATO DE LA IMAGEN ([pantalla] formato = 4:3 | 16:9; ADR 006, T7.22b «nivel 1»). eo_formato_disponible()
 * = 1. Por encima del fichero, la variable de pruebas SCON4_VENTANA_FORMATO=4:3|16:9 (como SCON4_VENTANA_VISOR: manda al arrancar y
 * no se cuela en el fichero salvo que se cambie en el menú). Por defecto, 4:3 (lo de siempre, byte a byte). Quien dibuja a lo ancho
 * (gxtrad y aurora, A) lee eo_opciones()->formato: eo_cargar corre en ventana.c (iz_leer_entorno) antes de va_iniciar.
 *
 * RKO (13/11/26 20:48) — T7.24a (A): EL MARCADOR, LAS FRANJAS Y EL MARCO ([pantalla] marcador = centrado | estirado, franjas = marco | negras,
 * marco = serie | <fichero>; decisiones del usuario del 13/11/26, build/t724a/REGLAS.md). Por encima del fichero, como el formato,
 * SCON4_VENTANA_MARCADOR, SCON4_VENTANA_FRANJAS y SCON4_VENTANA_MARCO (no se cuelan en el fichero salvo que se cambien en el menú).
 * Por defecto: centrado (lo de T7.22b), negras (eo_franjas_defecto(1) las pasa a marco con la ventana visible, como el formato) y
 * «serie». El marco es un nombre de fichero de la carpeta eo_marcos_dir() (SCON4_MARCOS_DIR o ~/.config/scon4/marcos/), sin rutas:
 * si no existe o no carga, quien lo pinta (B) avisa y deja negras; aquí solo se comprueba que el nombre se puede escribir.
 *
 * RKO (15/11/26 08:15) — T8.3 (B): EL SONIDO ([sonido] volumen = 0-100, musica = 0-100, silencio = si | no, sin_hueco = si | no; build/t83/REGLAS.md,
 * «Trabajo de B» 2). Mismas reglas que las otras secciones (mal escrito o fuera de rango = error con la línea; se guarda solo lo que
 * cambia). Sin variable de entorno por encima: el WAV de las pruebas (SCON4_AUDIO_WAV) no depende de estas opciones salvo «sin hueco»,
 * que las pruebas no tocan. Este fichero sigue sin depender del audio: quien llama a au_* es el menú (em_sonido_aplicar).
 *
 * RKO (15/11/26 12:25) — T8.3b (A): LA INTERFAZ ([interfaz] idioma = es | en, color = gris | azul | verde | amarillo | rojo | naranja | rosa;
 * build/t83b/REGLAS.md). Mismas reglas que las otras secciones. Por encima del fichero, SCON4_VENTANA_IDIOMA y SCON4_VENTANA_TEMA (no se
 * cuelan en el fichero salvo que se cambien en el menú). eo_cargar fija el idioma de tx() (textos.h: tx_idioma); el color lo lee B
 * (tema.h) de eo_opciones()->tema. Por defecto es + gris: la interfaz de antes, idéntica. */
#include "entreno.h"
#include "textos.h" /* RKO (15/11/26 12:25) — T8.3b (A): tx_idioma */

#include <cctype>
#include <cerrno>
#include <cmath>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

#include <algorithm>

#include <sys/stat.h>
#if defined(__vita__)
#include <unistd.h> /* RKO (08/12/26 16:33) — T9.16a (B, R2): fsync */
#endif
#ifdef _WIN32
#include <direct.h>
#endif
/* RKO (11/12/26 22:12) — T10.6 (F10): también en Windows (MinGW trae dirent.h: opendir/readdir sobre FindFirstFile); sin ella la lista de
 * marcos salía vacía y el menú no ofrecía ninguno */
#include <dirent.h> /* RKO (13/11/26 20:48) — T7.24a (A): eo_marcos_lista */

/* RKO (08/12/26 16:03) — T9.16a (B): el formato «z» de size_t está prohibido en lo que compila para la Vita (newlib no lo entiende): el número de línea de los
 * mensajes va con «lu» allí; en el PC, igual que antes (el mismo texto preprocesado: el objeto no cambia) */
#ifdef __vita__
#define EO_LIN "%lu"
#define EO_N(x) static_cast<unsigned long>(x)
#else
#define EO_LIN "%zu"
#define EO_N(x) (x)
#endif

namespace {

/* ------------------------------------------------------------------ valores por defecto (= T7.21a) ---- */
/* VISOR_CAPA_* de visor2d.h (aquí sin incluirlo: este fichero no depende de SDL) */
constexpr unsigned CAPA_CAJAS = 1, CAPA_PANEL = 2, CAPA_HISTORIAL = 4, CAPA_TODAS = 7;
/* los colores de visor2d.c (COL_JUG, COL_GOLPEA, COL_OCUPADA) y las opacidades de visor_sobre.cpp (A_GOLPEA, A_OCUPADA, A_ESFERA) */
constexpr EoColor JUGADOR_DEF[4] = {{64, 191, 255, 255}, {140, 255, 90, 255}, {255, 220, 60, 255}, {230, 110, 255, 255}};
constexpr EoColor GOLPEA_DEF = {255, 40, 40, 105};  /* a = opacidad del relleno de la caja */
constexpr EoColor OCUPADA_DEF = {255, 150, 25, 60};
constexpr float RELLENO_DEF = 28.f / 255.f;
constexpr int RASTRO_FRAMES_DEF = 10;
/* RKO (13/11/26 19:10) — T7.23 (A): la caja de un proyectil que golpea: el rojo con que la pinta la TOUCH del juego (0xFF4040, fn_8010D7BC), algo más
 * rosado que el de las cajas de los luchadores para distinguirlas donde se solapan */
constexpr EoColor PROY_GOLPEA_DEF = {255, 64, 64, 105};
/* RKO (13/11/26 19:24) — T7.23 (B): el rango de agarre: ámbar tenue cuando no conectaría, verde cuando sí (lo que importa: «si pulso Y ahora, agarro») */
constexpr EoColor AGARRE_RANGO_DEF = {255, 200, 50, 40};
constexpr EoColor AGARRE_CONECTA_DEF = {60, 255, 110, 90};

/* ------------------------------------------------------------------ las claves del fichero ---- */
enum Tipo { T_CAPAS, T_TARJETAS, T_BOOL, T_INT, T_FLOAT, T_COLOR, T_FORMATO, T_MARCADOR, T_FRANJAS, T_MARCO /* RKO (13/11/26 20:48) — T7.24a (A) */,
            T_IDIOMA, T_TEMA /* RKO (15/11/26 12:25) — T8.3b (A) */
            , T_IP /* RKO (12/12/26 12:46) — T10.10 */
            , T_NOMBRE /* RKO (12/12/26 18:17) — T10.11b */
#ifdef EO_IMAGEN
            , T_RES, T_MSAA /* RKO (08/12/26 15:54) — T9.16a (B): [imagen] de la Vita (entreno.h, EO_IMAGEN) */
#endif
};

/* RKO (15/11/26 12:25) — T8.3b (A): los nombres del INI de los colores temáticos, en el orden de EntrenoOpciones.tema (= Tema de tema.h) */
const char* const TEMAS[EO_TEMAS] = {"gris", "azul", "verde", "amarillo", "rojo", "naranja", "rosa"};

struct Clave {
    const char* sec;
    const char* nombre;
    Tipo tipo;
    size_t off;      /* offsetof en EntrenoOpciones */
    double min, max; /* T_INT y T_FLOAT */
    const char* ayuda;
};

#define OFF(campo) offsetof(EntrenoOpciones, campo)
const Clave CLAVES[] = {
    {"visor", "capas", T_CAPAS, OFF(capas), 0, 0, "capas encendidas al arrancar: cajas, panel, historial (separadas por comas), todo o nada"},
    {"visor", "tarjetas", T_TARJETAS, OFF(tarjetas), 0, 0, "tarjetas con el nombre del mando: auto (con --mando), si o no"},
    {"visor", "esferas_apagadas", T_BOOL, OFF(esferas_apagadas), 0, 0, "esferas de recepción desactivadas: si = en gris, no = no se pintan"},
    {"visor", "rastro", T_BOOL, OFF(rastro), 0, 0, "rastro de los frames activos del último golpe de cada luchador"},
    {"visor", "rastro_frames", T_INT, OFF(rastro_frames), 1, 30, "cuántos frames activos dibuja el rastro como mucho (1-30)"},
    {"visor", "acompanantes", T_BOOL, OFF(acompanantes), 0, 0, "acompañantes (clones, marionetas…): si = visibles con «acomp. N · nombre»"},
    {"visor", "ocultar_con_menus", T_BOOL, OFF(ocultar_con_menus), 0, 0, "cajas y esferas ocultas mientras el juego tiene su menú de pausa abierto"},
    {"visor", "proyectiles", T_BOOL, OFF(proyectiles), 0, 0, "cajas de los proyectiles (kunais, shuriken, técnicas a distancia), con la capa de cajas"}, /* T7.23 (A) */
    {"visor", "agarres", T_BOOL, OFF(agarres), 0, 0, "rango de agarre (sector de ±20°) y si el agarre conectaría ahora, con la capa de cajas"}, /* T7.23 (B) */
    {"visor", "compacto_43", T_BOOL, OFF(compacto_43), 0, 0, "ventana 4:3 sin franjas: panel compacto de una línea por jugador (el entero, en la pausa)"},
    {"colores", "p1", T_COLOR, OFF(jugador[0]), 0, 0, "colores en hexadecimal: RRGGBB o RRGGBBAA (AA = opacidad)\n# P1-P4: esferas, tarjetas y cabecera del panel"},
    {"colores", "p2", T_COLOR, OFF(jugador[1]), 0, 0, nullptr},
    {"colores", "p3", T_COLOR, OFF(jugador[2]), 0, 0, nullptr},
    {"colores", "p4", T_COLOR, OFF(jugador[3]), 0, 0, nullptr},
    {"colores", "caja_golpea", T_COLOR, OFF(caja_golpea), 0, 0, "caja que golpea y caja ocupada (AA = opacidad del relleno)"},
    {"colores", "caja_ocupada", T_COLOR, OFF(caja_ocupada), 0, 0, nullptr},
    {"colores", "proyectil_golpea", T_COLOR, OFF(proyectil_golpea), 0, 0, "caja de un proyectil que golpea (si no golpea, el color de su dueño)"}, /* T7.23 (A) */
    {"colores", "agarre_rango", T_COLOR, OFF(agarre_rango), 0, 0, "rango de agarre: si no conectaría y si conectaría ahora (AA = opacidad del relleno)"}, /* T7.23 (B) */
    {"colores", "agarre_conecta", T_COLOR, OFF(agarre_conecta), 0, 0, nullptr},
    {"colores", "relleno_esferas", T_FLOAT, OFF(relleno_esferas), 0.0, 1.0, "opacidad del relleno de las esferas (0-1; 0 = solo el trazo)"},
    {"colores", "grosor", T_FLOAT, OFF(grosor), 0.5, 3.0, "grosor del trazo de cajas y esferas (0,5-3)"},
    {"colores", "escala_panel", T_FLOAT, OFF(escala_panel), 0.6, 1.5, "tamaño del panel y del historial (0,6-1,5)"},
    {"pantalla", "formato", T_FORMATO, OFF(formato), 0, 0, "formato de la imagen: 4:3 o 16:9 (panorámica: más escenario a los lados; el HUD del juego, en el 4:3 central)"},
    /* RKO (13/11/26 20:48) — T7.24a (A) */
    {"pantalla", "marcador", T_MARCADOR, OFF(marcador), 0, 0, "el HUD del juego en el combate a 16:9: centrado (en el 4:3 central) o estirado (hasta los bordes, como el truco panorámico de Dolphin)"},
    {"pantalla", "franjas", T_FRANJAS, OFF(franjas), 0, 0, "lo que va a los lados de las pantallas que siguen en 4:3 (título, menús, selección): marco (decorativo) o negras"},
    {"pantalla", "marco", T_MARCO, OFF(marco), 0, 0, "el marco: serie (el del port) o el nombre de un PNG de la carpeta de marcos (SCON4_MARCOS_DIR o ~/.config/scon4/marcos/)"},
    /* RKO (15/11/26 08:15) — T8.3 (B) */
    {"sonido", "volumen", T_INT, OFF(vol_general), 0, 100, "volumen general del port (0-100); solo lo que suena, nunca el juego"},
    {"sonido", "musica", T_INT, OFF(vol_musica), 0, 100, "volumen de la música (0-100), por encima del general"},
    {"sonido", "efectos", T_INT, OFF(vol_efectos), 0, 100, "volumen de los efectos y las voces del juego (0-100), por encima del general"}, /* RKO (20/11/26 06:59) — T8.17 (C) */
    {"sonido", "silencio", T_BOOL, OFF(silencio), 0, 0, "si = todo callado (sin perder los volúmenes)"},
    {"sonido", "sin_hueco", T_BOOL, OFF(sin_hueco), 0, 0, "si = la música que se repite suena seguida, sin el hueco de 1-2 s de la consola (no = fiel)"},
    {"sonido", "mono", T_BOOL, OFF(mono), 0, 0, "si = los dos canales juntos, (L+R)/2, solo en el altavoz (no = estéreo, como la consola)"}, /* RKO (20/11/26 07:01) — T8.17 (C) */
    {"sonido", "reducido", T_BOOL, OFF(reducido), 0, 0, "si = sonido reducido: sin la reverb ni el eco y con remuestreos lineales (menos CPU; no = completo)"}, /* RKO (06/12/26 17:47) — T9.14 (A) */
    /* RKO (15/11/26 12:25) — T8.3b (A) */
    {"interfaz", "idioma", T_IDIOMA, OFF(idioma), 0, 0, "idioma de la interfaz del port (menú, asistente, tarjetas, avisos, paneles): es (español) o en (English); el texto del juego no cambia"},
    {"interfaz", "color", T_TEMA, OFF(tema), 0, 0, "color de las ventanas del port (menú y asistente de mandos): gris, azul, verde, amarillo, rojo, naranja o rosa"},
    /* RKO (12/12/26 12:46) — T10.10: la pestaña Red */
    {"red", "puerto", T_INT, OFF(red_puerto), 1024, 65535, "partida en red por la LAN (pestaña Red del menú): el puerto UDP del que crea la partida (1024-65535)"},
    {"red", "retardo", T_INT, OFF(red_retardo), 0, 15, "frames de retardo de la entrada (0-15); manda el del que crea"},
    {"red", "ultima_ip", T_IP, OFF(red_ip), 0, 0, "la IP a la que se unió la última vez (A.B.C.D) o ninguna"},
    /* RKO (12/12/26 18:17) — T10.11b */
    {"red", "nombre", T_NOMBRE, OFF(red_nombre), 0, 0, "el nombre de este PC para el otro jugador (en su lista de partidas y al conectar): auto (el del sistema) o un texto de menos de 32 bytes"},
#ifdef EO_IMAGEN
    /* RKO (08/12/26 15:54) — T9.16a (B): [imagen] de la Vita (port/src/vita/vita_opciones.h); el aspecto es [pantalla] formato */
    {"imagen", "resolucion", T_RES, OFF(res_alto), 0, 0, "resolución interna (Vita): el alto del EFB, 544, 480, 408, 362 o 272 (en la app solo 16:9: 960×544, 847×480, 720×408, 640×362, 480×272)"},
    {"imagen", "ss", T_INT, OFF(ss), 1, 2, "supermuestreo de una muestra (Vita): 1 o 2 (2 = más fiel a la consola, ×3 de GPU)"},
    {"imagen", "msaa", T_MSAA, OFF(msaa), 0, 0, "MSAA de vitaGL (Vita): no, 2x o 4x (se aplica al volver a lanzar el port)"},
#endif
};
#undef OFF
constexpr int NCLAVES = static_cast<int>(sizeof CLAVES / sizeof CLAVES[0]);
const char* const SECCIONES[] = {"visor", "colores", "pantalla", "sonido" /* T8.3 (B) */, "interfaz" /* T8.3b (A) */, "red" /* T10.10 */
#ifdef EO_IMAGEN
                                 , "imagen" /* RKO (08/12/26 15:54) — T9.16a (B) */
#endif
};

struct Estado {
    bool iniciado = false;
    EntrenoOpciones op{};   /* las vigentes */
    EntrenoOpciones fich{}; /* las del fichero (o por defecto si no hay): la base de «cambió» */
    bool env_capas = false, env_tarjetas = false;
    unsigned env_capas_v = 0;
    int env_tarjetas_v = -1;
    bool env_formato = false; /* RKO (13/11/26 07:27) — T7.22b (C): SCON4_VENTANA_FORMATO */
    bool formato_explicito = false; /* RKO (13/11/26 10:52) — T7.22b (sesión): el formato lo dice el fichero o el entorno (eo_formato_defecto no lo toca) */
    int env_formato_v = 0;
    /* RKO (13/11/26 20:48) — T7.24a (A): SCON4_VENTANA_MARCADOR, SCON4_VENTANA_FRANJAS, SCON4_VENTANA_MARCO y si las franjas las dice el fichero o el entorno */
    bool env_marcador = false, env_franjas = false, env_marco = false, franjas_explicitas = false;
    int env_marcador_v = 0, env_franjas_v = 0;
    std::string env_marco_v;
    /* RKO (15/11/26 12:25) — T8.3b (A): SCON4_VENTANA_IDIOMA y SCON4_VENTANA_TEMA */
    bool env_idioma = false, env_tema = false;
    int env_idioma_v = 0, env_tema_v = 0;
    /* RKO (13/11/26 21:18) — T7.24a (A, aviso del orquestador): el formato y las franjas tienen un valor por defecto que depende de la ventana (visible u
     * oculta: eo_formato_defecto, eo_franjas_defecto). Mientras el fichero no tenga su línea y el jugador no los cambie en el menú, NO se
     * escriben (en la plantilla van comentados): si no, una ejecución con la oculta, o con SCON4_VENTANA_FRANJAS/FORMATO, dejaba fijado
     * en el fichero el valor de ese arranque («franjas = negras», «formato = 4:3») y la ventana visible ya no arrancaba con el suyo. */
    bool formato_en_fichero = false, franjas_en_fichero = false;
    std::string ruta;
    std::string marcos_dir;
};
Estado g;

void iniciar() {
    if (g.iniciado) return;
    eo_por_defecto(&g.op);
    g.fich = g.op;
    g.iniciado = true;
}

/* ------------------------------------------------------------------ texto ---- */
const char* env_txt(const char* nombre) {
    const char* v = std::getenv(nombre);
    return v != nullptr && *v != '\0' ? v : nullptr;
}

std::string recortar(const std::string& s) {
    size_t a = 0, b = s.size();
    while (a < b && (s[a] == ' ' || s[a] == '\t')) a++;
    while (b > a && (s[b - 1] == ' ' || s[b - 1] == '\t' || s[b - 1] == '\r')) b--;
    return s.substr(a, b - a);
}

std::string minusculas(std::string s) {
    for (char& c : s) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return s;
}

/* ------------------------------------------------------------------ valores ---- */
bool leer_bool(const std::string& v, int& out) {
    const std::string s = minusculas(v);
    if (s == "si" || s == "s\xc3\xad" || s == "1" || s == "true" || s == "yes" || s == "on") return out = 1, true;
    if (s == "no" || s == "0" || s == "false" || s == "off") return out = 0, true;
    return false;
}

bool leer_int(const std::string& v, long& out) {
    if (v.empty()) return false;
    char* fin = nullptr;
    errno = 0;
    out = std::strtol(v.c_str(), &fin, 10);
    return errno == 0 && *fin == '\0';
}

bool leer_float(std::string v, double& out) {
    if (v.empty()) return false;
    for (char& c : v)
        if (c == ',') c = '.'; /* «0,5» como en el resto de la documentación */
    char* fin = nullptr;
    errno = 0;
    out = std::strtod(v.c_str(), &fin);
    return errno == 0 && *fin == '\0' && std::isfinite(out);
}

int hex(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

bool leer_color(std::string v, EoColor& out) {
    if (!v.empty() && v[0] == '#') v.erase(0, 1);
    if (v.size() != 6 && v.size() != 8) return false;
    uint8_t b[4] = {0, 0, 0, 255};
    for (size_t i = 0; i < v.size(); i += 2) {
        const int h = hex(v[i]), l = hex(v[i + 1]);
        if (h < 0 || l < 0) return false;
        b[i / 2] = static_cast<uint8_t>(h * 16 + l);
    }
    out = EoColor{b[0], b[1], b[2], b[3]};
    return true;
}

/* «cajas, panel, historial», «todo» o «nada» (y los nombres de los atajos: visor, datos, entrada; como SCON4_VENTANA_VISOR) */
bool leer_capas(const std::string& v, unsigned& capas) {
    capas = 0;
    size_t i = 0;
    while (i <= v.size()) {
        const size_t coma = std::min(v.find(',', i), v.size());
        const std::string p = minusculas(recortar(v.substr(i, coma - i)));
        i = coma + 1;
        if (p.empty()) continue;
        if (p == "cajas" || p == "visor") capas |= CAPA_CAJAS;
        else if (p == "panel" || p == "datos") capas |= CAPA_PANEL;
        else if (p == "historial" || p == "entrada") capas |= CAPA_HISTORIAL;
        else if (p == "todo" || p == "todas") capas |= CAPA_TODAS;
        else if (p == "nada" || p == "ninguna" || p == "0") capas |= 0;
        else return false;
    }
    return true;
}

bool leer_tarjetas(const std::string& v, int& out) {
    if (minusculas(v) == "auto" || v == "-1") return out = -1, true;
    return leer_bool(v, out);
}

bool leer_formato(const std::string& v, int& out) {
    if (v == "4:3") return out = 0, true;
    if (v == "16:9" && eo_formato_disponible()) return out = 1, true;
    return false;
}

/* RKO (13/11/26 20:48) — T7.24a (A) */
bool leer_marcador(const std::string& v, int& out) {
    const std::string s = minusculas(v);
    if (s == "centrado") return out = 0, true;
    if (s == "estirado") return out = 1, true;
    return false;
}

bool leer_franjas(const std::string& v, int& out) {
    const std::string s = minusculas(v);
    if (s == "negras") return out = 0, true;
    if (s == "marco") return out = 1, true;
    return false;
}

/* RKO (15/11/26 12:25) — T8.3b (A): «es» o «en» */
bool leer_idioma(const std::string& v, int& out) {
    const std::string s = minusculas(v);
    if (s == "es") return out = 0, true;
    if (s == "en") return out = 1, true;
    return false;
}

bool leer_tema(const std::string& v, int& out) {
    const std::string s = minusculas(v);
    for (int i = 0; i < EO_TEMAS; i++)
        if (s == TEMAS[i]) return out = i, true;
    return false;
}

/* RKO (12/12/26 12:46) — T10.10: «A.B.C.D» (cada uno 0-255) o «ninguna» (0.0.0.0) */
bool leer_ip(const std::string& v, int (&out)[4]) {
    if (minusculas(v) == "ninguna") return out[0] = out[1] = out[2] = out[3] = 0, true;
    unsigned a[4];
    char cola = 0;
    if (std::sscanf(v.c_str(), "%u.%u.%u.%u%c", &a[0], &a[1], &a[2], &a[3], &cola) != 4) return false;
    for (unsigned x : a)
        if (x > 255) return false;
    for (int i = 0; i < 4; i++) out[i] = static_cast<int>(a[i]);
    return true;
}

/* un nombre de fichero de la carpeta (sin rutas ni comillas, que el fichero no podría guardar tal cual) o «serie» */
bool leer_marco(const std::string& v, char (&out)[64]) {
    if (v.empty() || v.size() >= sizeof out) return false;
    if (v == "." || v == "..") return false;
    for (const char c : v)
        if (c == '/' || c == '\\' || c == '#' || c == ';' || c == '"' || static_cast<unsigned char>(c) < 0x20) return false;
    if (v.front() == ' ' || v.back() == ' ') return false;
    std::memset(out, 0, sizeof out);
    std::memcpy(out, v.data(), v.size());
    if (minusculas(v) == "serie") std::memcpy(out, "serie", 6);
    return true;
}

/* RKO (12/12/26 18:17) — T10.11b: [red] nombre = auto | texto (menos de 32 bytes, sin «#», «;», «=», comillas ni controles; «auto» = «») */
bool leer_nombre(const std::string& v, char (&out)[32]) {
    if (v.empty() || v.size() >= sizeof out) return false;
    for (const char c : v)
        if (c == '#' || c == ';' || c == '=' || c == '"' || static_cast<unsigned char>(c) < 0x20) return false;
    if (v.front() == ' ' || v.back() == ' ') return false;
    std::memset(out, 0, sizeof out);
    if (minusculas(v) != "auto") std::memcpy(out, v.data(), v.size());
    return true;
}

template <class T> T& campo(EntrenoOpciones& o, const Clave& k) { return *reinterpret_cast<T*>(reinterpret_cast<char*>(&o) + k.off); }
template <class T> const T& campo(const EntrenoOpciones& o, const Clave& k) {
    return *reinterpret_cast<const T*>(reinterpret_cast<const char*>(&o) + k.off);
}

/* el texto del valor → el campo; mensaje de error en `err` si no vale */
bool leer_valor(const Clave& k, const std::string& v, EntrenoOpciones& o, std::string& err) {
    char b[160];
    switch (k.tipo) {
    case T_CAPAS:
        if (leer_capas(v, campo<unsigned>(o, k))) return true;
        err = "«cajas», «panel», «historial» separadas por comas, «todo» o «nada»";
        return false;
    case T_TARJETAS:
        if (leer_tarjetas(v, campo<int>(o, k))) return true;
        err = "auto, si o no";
        return false;
    case T_BOOL:
        if (leer_bool(v, campo<int>(o, k))) return true;
        err = "si o no";
        return false;
    case T_INT: {
        long n = 0;
        if (leer_int(v, n) && n >= k.min && n <= k.max) return campo<int>(o, k) = static_cast<int>(n), true;
        std::snprintf(b, sizeof b, "un entero de %.0f a %.0f", k.min, k.max);
        err = b;
        return false;
    }
    case T_FLOAT: {
        double x = 0;
        if (leer_float(v, x) && x >= k.min - 1e-9 && x <= k.max + 1e-9) return campo<float>(o, k) = static_cast<float>(x), true;
        std::snprintf(b, sizeof b, "un número de %g a %g", k.min, k.max);
        err = b;
        return false;
    }
    case T_COLOR:
        if (leer_color(v, campo<EoColor>(o, k))) return true;
        err = "RRGGBB o RRGGBBAA en hexadecimal";
        return false;
    case T_FORMATO:
        if (leer_formato(v, campo<int>(o, k))) return true;
        err = eo_formato_disponible() ? "4:3 o 16:9" : "4:3";
        return false;
    case T_MARCADOR: /* T7.24a (A) */
        if (leer_marcador(v, campo<int>(o, k))) return true;
        err = "centrado o estirado";
        return false;
    case T_FRANJAS:
        if (leer_franjas(v, campo<int>(o, k))) return true;
        err = "marco o negras";
        return false;
    case T_MARCO:
        if (leer_marco(v, o.marco)) return true;
        err = "serie o el nombre de un fichero de la carpeta de marcos (sin «/», «#» ni «;»; menos de 64 bytes)";
        return false;
    case T_IDIOMA: /* T8.3b (A) */
        if (leer_idioma(v, campo<int>(o, k))) return true;
        err = "es o en";
        return false;
    case T_TEMA:
        if (leer_tema(v, campo<int>(o, k))) return true;
        err = "gris, azul, verde, amarillo, rojo, naranja o rosa";
        return false;
    case T_IP: /* T10.10 */
        if (leer_ip(v, o.red_ip)) return true;
        err = "A.B.C.D (cada número de 0 a 255) o ninguna";
        return false;
    case T_NOMBRE: /* T10.11b */
        if (leer_nombre(v, o.red_nombre)) return true;
        err = "auto o un texto de menos de 32 bytes (sin «#», «;», «=» ni comillas)";
        return false;
#ifdef EO_IMAGEN
    case T_RES: { /* RKO (08/12/26 15:54) — T9.16a (B) */
        long n = 0;
        /* RKO (11/12/26 10:51) — T9.19 (B): + 408 y 362 (720×408 y 640×362 de la app, solo 16:9: vita_opciones.c, la tabla de resoluciones) */
        if (leer_int(v, n) && (n == 544 || n == 480 || n == 408 || n == 362 || n == 272)) return campo<int>(o, k) = static_cast<int>(n), true;
        err = "544, 480, 408, 362 o 272";
        return false;
    }
    case T_MSAA: {
        const std::string s = minusculas(v);
        if (s == "no" || s == "0") return campo<int>(o, k) = 0, true;
        if (s == "2x") return campo<int>(o, k) = 2, true;
        if (s == "4x") return campo<int>(o, k) = 4, true;
        err = "no, 2x o 4x";
        return false;
    }
#endif
    }
    return false;
}

std::string capas_txt(unsigned c) {
    if ((c & CAPA_TODAS) == CAPA_TODAS) return "todo";
    std::string s;
    if (c & CAPA_CAJAS) s += "cajas";
    if (c & CAPA_PANEL) s += std::string(s.empty() ? "" : ", ") + "panel";
    if (c & CAPA_HISTORIAL) s += std::string(s.empty() ? "" : ", ") + "historial";
    return s.empty() ? "nada" : s;
}

std::string float_txt(float x) {
    char b[32];
    std::snprintf(b, sizeof b, "%.2f", static_cast<double>(x));
    std::string s = b;
    while (s.size() > 3 && s.back() == '0' && s[s.size() - 2] != '.') s.pop_back(); /* 1.00 → 1.0; 0.50 → 0.5 */
    return s;
}

std::string valor_txt(const Clave& k, const EntrenoOpciones& o) {
    char b[32];
    switch (k.tipo) {
    case T_CAPAS: return capas_txt(campo<unsigned>(o, k));
    case T_TARJETAS: {
        const int t = campo<int>(o, k);
        return t < 0 ? "auto" : t ? "si" : "no";
    }
    case T_BOOL: return campo<int>(o, k) ? "si" : "no";
    case T_INT: return std::to_string(campo<int>(o, k));
    case T_FLOAT: return float_txt(campo<float>(o, k));
    case T_COLOR: {
        const EoColor c = campo<EoColor>(o, k);
        if (c.a == 255) std::snprintf(b, sizeof b, "%02x%02x%02x", c.r, c.g, c.b);
        else std::snprintf(b, sizeof b, "%02x%02x%02x%02x", c.r, c.g, c.b, c.a);
        return b;
    }
    case T_FORMATO: return campo<int>(o, k) == 1 ? "16:9" : "4:3";
    case T_MARCADOR: return campo<int>(o, k) == 1 ? "estirado" : "centrado"; /* T7.24a (A) */
    case T_FRANJAS: return campo<int>(o, k) == 1 ? "marco" : "negras";
    case T_MARCO: return o.marco[0] ? std::string(o.marco, strnlen(o.marco, sizeof o.marco)) : "serie";
    case T_IDIOMA: return campo<int>(o, k) == 1 ? "en" : "es"; /* T8.3b (A) */
    case T_TEMA: return eo_tema_nombre(campo<int>(o, k));
    case T_IP: /* T10.10 */
        if (!(o.red_ip[0] | o.red_ip[1] | o.red_ip[2] | o.red_ip[3])) return "ninguna";
        std::snprintf(b, sizeof b, "%d.%d.%d.%d", o.red_ip[0], o.red_ip[1], o.red_ip[2], o.red_ip[3]);
        return b;
    case T_NOMBRE: return o.red_nombre[0] ? std::string(o.red_nombre, strnlen(o.red_nombre, sizeof o.red_nombre)) : "auto"; /* T10.11b */
#ifdef EO_IMAGEN
    case T_RES: return std::to_string(campo<int>(o, k)); /* RKO (08/12/26 15:54) — T9.16a (B) */
    case T_MSAA: return campo<int>(o, k) == 4 ? "4x" : campo<int>(o, k) == 2 ? "2x" : "no";
#endif
    }
    return "";
}

bool igual(const Clave& k, const EntrenoOpciones& a, const EntrenoOpciones& b) {
    switch (k.tipo) {
    case T_CAPAS: return (campo<unsigned>(a, k) & CAPA_TODAS) == (campo<unsigned>(b, k) & CAPA_TODAS);
    case T_FLOAT: return std::fabs(campo<float>(a, k) - campo<float>(b, k)) < 0.005f; /* el fichero guarda dos decimales */
    case T_COLOR: return std::memcmp(&campo<EoColor>(a, k), &campo<EoColor>(b, k), sizeof(EoColor)) == 0;
    case T_MARCO: return std::strncmp(a.marco, b.marco, sizeof a.marco) == 0; /* T7.24a (A) */
    case T_IP: return std::memcmp(a.red_ip, b.red_ip, sizeof a.red_ip) == 0; /* T10.10 */
    case T_NOMBRE: return std::strncmp(a.red_nombre, b.red_nombre, sizeof a.red_nombre) == 0; /* T10.11b */
    default: return campo<int>(a, k) == campo<int>(b, k);
    }
}

bool iguales(const EntrenoOpciones& a, const EntrenoOpciones& b) {
    for (const Clave& k : CLAVES)
        if (!igual(k, a, b)) return false;
    return true;
}

const Clave* buscar(const std::string& sec, const std::string& nombre) {
    for (const Clave& k : CLAVES)
        if (sec == k.sec && nombre == k.nombre) return &k;
    return nullptr;
}

bool seccion_conocida(const std::string& s) {
    for (const char* x : SECCIONES)
        if (s == x) return true;
    return false;
}

/* ------------------------------------------------------------------ líneas del fichero ---- */
/* Una línea: su sección (en minúsculas) y, si es «clave = valor», la clave y dónde empieza y acaba el valor (sin el comentario
 * del final ni los espacios). */
struct Linea {
    std::string txt; /* sin el '\n' (con el '\r' si lo tenía) */
    std::string sec, clave;
    size_t v0 = 0, v1 = 0;
    bool es_clave = false, es_seccion = false;
};

/* el comentario del final: «#» o «;» después de un espacio o tabulador */
size_t fin_valor(const std::string& t, size_t desde) {
    for (size_t i = desde; i < t.size(); i++)
        if ((t[i] == '#' || t[i] == ';') && i > desde && (t[i - 1] == ' ' || t[i - 1] == '\t')) return i;
    return t.size();
}

/* parte el texto en líneas y las clasifica; `malas` recibe «LÍNEA: mensaje» de lo que no se entiende (sintaxis) */
std::vector<Linea> partir(const std::string& texto, std::vector<std::string>* malas) {
    std::vector<Linea> ls;
    std::string sec;
    size_t i = 0;
    if (texto.compare(0, 3, "\xef\xbb\xbf") == 0) i = 3; /* BOM de UTF-8 */
    int n = 0;
    while (i < texto.size()) {
        size_t f = texto.find('\n', i);
        if (f == std::string::npos) f = texto.size();
        Linea l;
        l.txt = texto.substr(i, f - i);
        i = f + 1;
        n++;
        const std::string t = recortar(l.txt);
        if (t.empty() || t[0] == '#' || t[0] == ';') {
            l.sec = sec;
        } else if (t[0] == '[') {
            const size_t c = t.find(']');
            if (c == std::string::npos || !recortar(t.substr(c + 1)).empty()) {
                if (malas) malas->push_back(std::to_string(n) + ": sección mal escrita «" + t + "»");
                l.sec = sec;
            } else {
                sec = minusculas(recortar(t.substr(1, c - 1)));
                l.sec = sec, l.es_seccion = true;
                if (malas && !seccion_conocida(sec))
                    malas->push_back(std::to_string(n) + ": sección desconocida [" + sec + "] (visor, colores, pantalla, sonido, interfaz, red)");
            }
        } else {
            l.sec = sec;
            const size_t eq = l.txt.find('=');
            if (eq == std::string::npos) {
                if (malas) malas->push_back(std::to_string(n) + ": falta «=» en «" + t + "»");
            } else {
                l.es_clave = true;
                l.clave = minusculas(recortar(l.txt.substr(0, eq)));
                size_t a = eq + 1;
                while (a < l.txt.size() && (l.txt[a] == ' ' || l.txt[a] == '\t')) a++;
                size_t b = fin_valor(l.txt, a);
                while (b > a && (l.txt[b - 1] == ' ' || l.txt[b - 1] == '\t' || l.txt[b - 1] == '\r')) b--;
                l.v0 = a, l.v1 = b;
            }
        }
        ls.push_back(l);
    }
    return ls;
}

bool leer_fichero(const std::string& ruta, std::string& texto, bool& existe) {
    existe = false;
    FILE* f = std::fopen(ruta.c_str(), "rb");
    if (f == nullptr) return errno == ENOENT || errno == ENOTDIR; /* no existe: no es un error */
    existe = true;
    char b[4096];
    size_t n;
    while ((n = std::fread(b, 1, sizeof b, f)) > 0) {
        texto.append(b, n);
        if (texto.size() > (1u << 20)) break;
    }
    const bool ok = !std::ferror(f) && texto.size() <= (1u << 20);
    std::fclose(f);
    return ok;
}

/* mkdir -p de la carpeta del fichero */
void crear_carpeta(const std::string& ruta) {
    const size_t barra = ruta.find_last_of("/\\");
    if (barra == std::string::npos || barra == 0) return;
    const std::string dir = ruta.substr(0, barra);
    for (size_t i = 1; i <= dir.size(); i++) {
        if (i < dir.size() && dir[i] != '/' && dir[i] != '\\') continue;
        const std::string p = dir.substr(0, i);
        struct stat st;
        if (stat(p.c_str(), &st) == 0) continue;
#ifdef _WIN32
        _mkdir(p.c_str());
#else
        mkdir(p.c_str(), 0755);
#endif
    }
}

/* RKO (13/11/26 21:18) — T7.24a (A): ¿se deja sin escribir esta clave? (Estado: formato_en_fichero / franjas_en_fichero) */
bool omitir(const Clave& k, const EntrenoOpciones& o) {
    if (k.off == offsetof(EntrenoOpciones, formato)) return !g.formato_en_fichero && o.formato == g.fich.formato;
    if (k.off == offsetof(EntrenoOpciones, franjas)) return !g.franjas_en_fichero && o.franjas == g.fich.franjas;
    return false;
}

/* el fichero nuevo, entero y comentado */
std::string plantilla(const EntrenoOpciones& o) {
    std::string s =
        "# entreno.ini — opciones del menú de entrenamiento del port de SCON4 (scon4-core --ventana). En la pausa del port (toque de\n"
        "# Back o F1), START o F10 abre el menú; el port reescribe este fichero al cerrarlo si algo cambió, conservando los\n"
        "# comentarios. También se puede editar a mano: un valor mal escrito impide arrancar (con el número de línea).\n"
        "# Por encima de lo que diga aquí, al arrancar: SCON4_VENTANA_VISOR (capas), SCON4_VENTANA_TARJETAS, SCON4_VENTANA_FORMATO,\n"
        "# SCON4_VENTANA_MARCADOR, SCON4_VENTANA_FRANJAS, SCON4_VENTANA_MARCO, SCON4_VENTANA_IDIOMA y SCON4_VENTANA_TEMA.\n";
    const char* sec = "";
    for (const Clave& k : CLAVES) {
        if (std::strcmp(sec, k.sec) != 0) {
            sec = k.sec;
            s += std::string("\n[") + sec + "]\n";
        }
        if (k.ayuda != nullptr) s += std::string("# ") + k.ayuda + "\n";
        if (omitir(k, o)) /* T7.24a (A): sin la línea, el de la ventana (visible / oculta) */
            s += k.off == offsetof(EntrenoOpciones, formato)
                     ? "# formato = 16:9   (sin esta línea: 16:9 con la ventana visible y 4:3 con la oculta)\n"
                     : "# franjas = marco   (sin esta línea: marco con la ventana visible y negras con la oculta)\n";
        else
            s += std::string(k.nombre) + " = " + valor_txt(k, o) + "\n";
    }
    return s;
}

/* lo que se guarda: lo vigente, salvo lo que puso el entorno y nadie ha cambiado (en el fichero se queda lo que había) */
EntrenoOpciones a_guardar() {
    EntrenoOpciones o = g.op;
    if (g.env_capas && (o.capas & CAPA_TODAS) == (g.env_capas_v & CAPA_TODAS)) o.capas = g.fich.capas;
    if (g.env_tarjetas && o.tarjetas == g.env_tarjetas_v) o.tarjetas = g.fich.tarjetas;
    if (g.env_formato && o.formato == g.env_formato_v) o.formato = g.fich.formato; /* T7.22b (C) */
    if (g.env_marcador && o.marcador == g.env_marcador_v) o.marcador = g.fich.marcador; /* T7.24a (A) */
    if (g.env_franjas && o.franjas == g.env_franjas_v) o.franjas = g.fich.franjas;
    if (g.env_marco && g.env_marco_v == o.marco) std::memcpy(o.marco, g.fich.marco, sizeof o.marco);
    if (g.env_idioma && o.idioma == g.env_idioma_v) o.idioma = g.fich.idioma; /* T8.3b (A) */
    if (g.env_tema && o.tema == g.env_tema_v) o.tema = g.fich.tema;
    return o;
}

} // namespace

/* ------------------------------------------------------------------ API (entreno.h) ---- */
#if defined(EO_IMAGEN) && defined(MV_APP)
/* RKO (10/12/26 17:28) — T9.18a (B): decisión del usuario (10/12/26): en la app, la resolución interna por defecto depende del aparato: 480 en la
 * Vita de mano, 544 en la PSTV (hasta T9.19). app_b.c la fija ANTES de vo_cargar (eo_cargar rehace los defectos); una línea «resolucion» del
 * entreno.ini manda. Solo en la app (MV_APP): el objeto del banco y el del PC no cambian. */
static int g_res_defecto = 544;
extern "C" void eo_res_defecto(int alto) { g_res_defecto = alto == 480 || alto == 408 || alto == 362 || alto == 272 ? alto : 544; } /* RKO (11/12/26 10:51) — T9.19 (B): + 408 y 362 */
#endif
extern "C" void eo_por_defecto(EntrenoOpciones* o) {
    *o = EntrenoOpciones{};
    o->capas = 0;     /* como T7.21a: ninguna capa sin SCON4_VENTANA_VISOR ni atajos */
    o->tarjetas = -1; /* automático: con fuente «vivo» */
    for (int k = 0; k < 4; k++) o->jugador[k] = JUGADOR_DEF[k];
    o->caja_golpea = GOLPEA_DEF;
    o->caja_ocupada = OCUPADA_DEF;
    o->relleno_esferas = RELLENO_DEF;
    o->grosor = 1.f;
    o->escala_panel = 1.f;
    o->esferas_apagadas = 1;
    o->rastro = 0;
    o->rastro_frames = RASTRO_FRAMES_DEF;
    o->acompanantes = 0;      /* decisión del usuario (12/11/26): ocultos */
    o->ocultar_con_menus = 1; /* ídem: cajas y esferas, no sobre el menú de pausa del juego */
    o->compacto_43 = 1;       /* ídem: en 4:3 sin franjas, una línea por jugador */
    o->formato = 0;
    o->proyectiles = 0; /* T7.23 (A): apagadas, como hasta ahora */
    o->proyectil_golpea = PROY_GOLPEA_DEF;
    o->agarres = 0; /* T7.23 (B): apagado, como hasta ahora */
    o->agarre_rango = AGARRE_RANGO_DEF;
    o->agarre_conecta = AGARRE_CONECTA_DEF;
    /* RKO (13/11/26 20:48) — T7.24a (A): decisiones del usuario del 13/11/26: marcador centrado; franjas negras (marco con la ventana visible:
     * eo_franjas_defecto); el marco de serie */
    o->marcador = 0;
    o->franjas = 0;
    std::memcpy(o->marco, "serie", 6);
    /* RKO (15/11/26 08:15) — T8.3 (B): el sonido, a tope y fiel */
    o->vol_general = 100;
    o->vol_musica = 100;
    o->mono = 0;          /* T8.17 (C): estéreo */
    o->reducido = 0;      /* RKO (06/12/26 17:47) — T9.14 (A): sonido completo */
    o->vol_efectos = 100; /* RKO (20/11/26 06:59) — T8.17 (C) */
    o->silencio = 0;
    o->sin_hueco = 0;
    /* RKO (15/11/26 12:25) — T8.3b (A): español y gris (la interfaz de antes) */
    o->idioma = 0;
    o->tema = 0;
    /* RKO (12/12/26 12:46) — T10.10: el puerto y el retardo de la línea de órdenes (red.h: RED_PUERTO_DEFECTO, red_opciones); sin IP recordada */
    o->red_puerto = 7654;
    o->red_retardo = 2;
#ifdef EO_IMAGEN
    /* RKO (08/12/26 15:54) — T9.16a (B): la Vita: 960×544 (con 16:9), sin ss (el defecto definitivo, T9.19), sin MSAA */
#if defined(MV_APP)
    o->res_alto = g_res_defecto; /* RKO (10/12/26 17:28) — T9.18a (B): 480 en la Vita de mano, 544 en la PSTV (eo_res_defecto) */
#else
    o->res_alto = 544;
#endif
    o->ss = 1;
    o->msaa = 0;
#endif
}

/* RKO (15/11/26 12:25) — T8.3b (A) */
extern "C" const char* eo_tema_nombre(int tema) { return tema >= 0 && tema < EO_TEMAS ? TEMAS[tema] : TEMAS[0]; }

extern "C" const EntrenoOpciones* eo_opciones(void) {
    iniciar();
    return &g.op;
}

extern "C" EntrenoOpciones* eo_mutables(void) {
    iniciar();
    return &g.op;
}

/* RKO (13/11/26 07:27) — T7.22b (C): el 16:9 existe (gxtrad y aurora, A) */
extern "C" int eo_formato_disponible(void) { return 1; }

/* RKO (13/11/26 10:52) — T7.22b (sesión con el usuario: «quiero que el port lleve por defecto 16:9, aunque la configuración puede guardarse a 4:3»):
 * el formato cuando ni entreno.ini ni SCON4_VENTANA_FORMATO lo dicen. interfaz.cpp pide 16:9 con la ventana visible y 4:3 con la oculta (las
 * pruebas, las capturas y las referencias de imagen siguen en 4:3 sin tocar nada). Es el punto de partida del fichero (g.fich), no un
 * cambio: no se guarda solo; si el jugador elige 4:3 en el menú, sí. */
/* RKO (13/11/26 21:18) — T7.24a (A): el punto de partida del fichero (g.fich) es el de la ventana también cuando manda el entorno (si el fichero no lo dice):
 * así lo del entorno, sin tocarlo en el menú, guarda «nada» (omitir) en vez del valor de serie */
extern "C" void eo_formato_defecto(int f) {
    iniciar();
    if (!g.formato_en_fichero) g.fich.formato = f ? 1 : 0;
    if (g.formato_explicito) return;
    g.op.formato = f ? 1 : 0;
}

#ifdef EO_IMAGEN
/* RKO (08/12/26 17:51) — T9.16a (A): decisión del usuario (08/12/26): en la Vita un entreno.ini con errores arranca con TODO por defecto (no «lo que vale»),
 * como si el fichero no tuviera ninguna línea: op = fich = por defecto y sin formato/franjas «en el fichero» (eo_formato_defecto manda: 16:9). El fichero
 * sigue en disco (vo_guardar lo aparta como .roto al guardar). SOLO con EO_IMAGEN: el objeto del PC no cambia. */
extern "C" void eo_olvidar_fichero(void) {
    iniciar();
    eo_por_defecto(&g.op);
    g.fich = g.op;
    g.formato_explicito = g.formato_en_fichero = false;
    g.franjas_explicitas = g.franjas_en_fichero = false;
}
#endif

/* RKO (13/11/26 20:48) — T7.24a (A): como eo_formato_defecto, para las franjas (interfaz.cpp: marco con la ventana visible, negras con la oculta) */
extern "C" void eo_franjas_defecto(int f) {
    iniciar();
    if (!g.franjas_en_fichero) g.fich.franjas = f ? 1 : 0; /* ídem */
    if (g.franjas_explicitas) return;
    g.op.franjas = f ? 1 : 0;
}

/* RKO (13/11/26 20:48) — T7.24a (A): la carpeta de los marcos (con «/» al final) y sus PNG */
extern "C" const char* eo_marcos_dir(void) {
    if (g.marcos_dir.empty()) {
        if (const char* r = env_txt("SCON4_MARCOS_DIR")) {
            g.marcos_dir = r;
        } else {
#if defined(_WIN32)
            const char* e = env_txt("APPDATA");
            g.marcos_dir = std::string(e ? e : ".") + "\\scon4\\marcos\\"; /* RKO (11/12/26 22:12) — T10.6: con «\\» al final (sin «/» añadido) */
#elif defined(__vita__)
            g.marcos_dir = "ux0:data/scon4/marcos";
#else
            if (const char* x = env_txt("XDG_CONFIG_HOME")) g.marcos_dir = std::string(x) + "/scon4/marcos";
            else g.marcos_dir = std::string(env_txt("HOME") ? env_txt("HOME") : ".") + "/.config/scon4/marcos";
#endif
        }
        if (g.marcos_dir.back() != '/' && g.marcos_dir.back() != '\\') g.marcos_dir += '/';
    }
    return g.marcos_dir.c_str();
}

extern "C" int eo_marcos_lista(char (*nombres)[64], int n) {
    std::vector<std::string> v;
    if (DIR* d = opendir(eo_marcos_dir())) {
        while (const dirent* e = readdir(d)) {
            const std::string s = e->d_name;
            char tmp[64];
            if (s.size() < 5 || minusculas(s.substr(s.size() - 4)) != ".png" || minusculas(s) == "serie") continue;
            if (!leer_marco(s, tmp)) continue; /* un nombre que el fichero no podría guardar: no se ofrece */
            v.push_back(s);
        }
        closedir(d);
    }
    std::sort(v.begin(), v.end());
    for (int i = 0; i < n && i < static_cast<int>(v.size()); i++) {
        std::memset(nombres[i], 0, 64);
        std::memcpy(nombres[i], v[i].data(), v[i].size());
    }
    return static_cast<int>(v.size());
}

extern "C" const char* eo_ruta(void) {
    if (g.ruta.empty()) {
        if (const char* r = env_txt("SCON4_ENTRENO_INI")) {
            g.ruta = r;
        } else {
#if defined(_WIN32)
            const char* e = env_txt("APPDATA");
            g.ruta = std::string(e ? e : ".") + "\\scon4\\entreno.ini";
#elif defined(__vita__)
            g.ruta = "ux0:data/scon4/entreno.ini";
#else
            if (const char* x = env_txt("XDG_CONFIG_HOME")) g.ruta = std::string(x) + "/scon4/entreno.ini";
            else g.ruta = std::string(env_txt("HOME") ? env_txt("HOME") : ".") + "/.config/scon4/entreno.ini";
#endif
        }
    }
    return g.ruta.c_str();
}

extern "C" int eo_cargar(void) {
    g = Estado{};
    iniciar();
    const std::string ruta = eo_ruta();
    int malas = 0;
    std::string texto;
    bool existe = false;
    if (!leer_fichero(ruta, texto, existe)) {
        std::fprintf(stderr, "scon4: entreno.ini: no se puede leer %s: %s\n", ruta.c_str(), std::strerror(errno));
        return -1;
    }
    if (existe) {
        std::vector<std::string> sint;
        const std::vector<Linea> ls = partir(texto, &sint);
        for (const std::string& m : sint) std::fprintf(stderr, "scon4: entreno.ini: %s:%s\n", ruta.c_str(), m.c_str()), malas++;
        for (size_t i = 0; i < ls.size(); i++) {
            const Linea& l = ls[i];
            if (l.es_clave && l.sec.empty()) {
                std::fprintf(stderr, "scon4: entreno.ini: %s:" EO_LIN ": «%s» fuera de sección ([visor], [colores], [pantalla], [sonido], [interfaz] o [red])\n", ruta.c_str(),
                             EO_N(i + 1), l.clave.c_str());
                malas++;
                continue;
            }
            if (!l.es_clave || !seccion_conocida(l.sec)) continue; /* la sección desconocida ya se ha dicho */
            const Clave* k = buscar(l.sec, l.clave);
            if (k == nullptr) {
                std::fprintf(stderr, "scon4: entreno.ini: %s:" EO_LIN ": clave desconocida «%s» en [%s]\n", ruta.c_str(), EO_N(i + 1),
                             l.clave.c_str(), l.sec.c_str());
                malas++;
                continue;
            }
            const std::string v = l.txt.substr(l.v0, l.v1 - l.v0);
            std::string err;
            if (std::strcmp(k->nombre, "formato") == 0) g.formato_explicito = g.formato_en_fichero = true; /* RKO (13/11/26 10:52) — T7.22b (sesión) */
            if (std::strcmp(k->nombre, "franjas") == 0) g.franjas_explicitas = g.franjas_en_fichero = true; /* T7.24a (A) */
            if (!leer_valor(*k, v, g.op, err)) {
                std::fprintf(stderr, "scon4: entreno.ini: %s:" EO_LIN ": %s = «%s» no vale (%s)\n", ruta.c_str(), EO_N(i + 1), k->nombre, v.c_str(),
                             err.c_str());
                malas++;
            }
        }
    }
    g.fich = g.op;
    /* el entorno de T7.21a, por encima del fichero */
    if (const char* v = env_txt("SCON4_VENTANA_VISOR")) {
        unsigned c = 0;
        if (!leer_capas(v, c)) {
            std::fprintf(stderr, "scon4: ventana: SCON4_VENTANA_VISOR=%s no vale («cajas», «panel», «historial» separadas por comas, o "
                                 "«todo»)\n", v);
            malas++;
        } else {
            g.op.capas = c, g.env_capas = true, g.env_capas_v = c;
        }
    }
    if (const char* v = env_txt("SCON4_VENTANA_TARJETAS")) {
        if (std::strcmp(v, "0") != 0 && std::strcmp(v, "1") != 0) {
            std::fprintf(stderr, "scon4: ventana: SCON4_VENTANA_TARJETAS=%s no vale (0 o 1)\n", v);
            malas++;
        } else {
            g.op.tarjetas = v[0] == '1', g.env_tarjetas = true, g.env_tarjetas_v = g.op.tarjetas;
        }
    }
    /* RKO (13/11/26 07:27) — T7.22b (C): la variable de pruebas del formato, por encima del fichero */
    if (const char* v = env_txt("SCON4_VENTANA_FORMATO")) {
        int f = 0;
        if (!leer_formato(v, f)) {
            std::fprintf(stderr, "scon4: ventana: SCON4_VENTANA_FORMATO=%s no vale (4:3 o 16:9)\n", v);
            malas++;
        } else {
            g.op.formato = f, g.env_formato = true, g.env_formato_v = f, g.formato_explicito = true;
        }
    }
    /* RKO (13/11/26 20:48) — T7.24a (A): las de pruebas del marcador, las franjas y el marco, igual */
    if (const char* v = env_txt("SCON4_VENTANA_MARCADOR")) {
        int f = 0;
        if (!leer_marcador(v, f)) {
            std::fprintf(stderr, "scon4: ventana: SCON4_VENTANA_MARCADOR=%s no vale (centrado o estirado)\n", v);
            malas++;
        } else {
            g.op.marcador = f, g.env_marcador = true, g.env_marcador_v = f;
        }
    }
    if (const char* v = env_txt("SCON4_VENTANA_FRANJAS")) {
        int f = 0;
        if (!leer_franjas(v, f)) {
            std::fprintf(stderr, "scon4: ventana: SCON4_VENTANA_FRANJAS=%s no vale (marco o negras)\n", v);
            malas++;
        } else {
            g.op.franjas = f, g.env_franjas = true, g.env_franjas_v = f, g.franjas_explicitas = true;
        }
    }
    if (const char* v = env_txt("SCON4_VENTANA_MARCO")) {
        char m[64];
        if (!leer_marco(v, m)) {
            std::fprintf(stderr, "scon4: ventana: SCON4_VENTANA_MARCO=%s no vale (serie o el nombre de un fichero de la carpeta de marcos)\n", v);
            malas++;
        } else {
            std::memcpy(g.op.marco, m, sizeof m), g.env_marco = true, g.env_marco_v = m;
        }
    }
    /* RKO (15/11/26 12:25) — T8.3b (A): las de pruebas del idioma y del color, igual */
    if (const char* v = env_txt("SCON4_VENTANA_IDIOMA")) {
        int f = 0;
        if (!leer_idioma(v, f)) {
            std::fprintf(stderr, "scon4: ventana: SCON4_VENTANA_IDIOMA=%s no vale (es o en)\n", v);
            malas++;
        } else {
            g.op.idioma = f, g.env_idioma = true, g.env_idioma_v = f;
        }
    }
    if (const char* v = env_txt("SCON4_VENTANA_TEMA")) {
        int f = 0;
        if (!leer_tema(v, f)) {
            std::fprintf(stderr, "scon4: ventana: SCON4_VENTANA_TEMA=%s no vale (gris, azul, verde, amarillo, rojo, naranja o rosa)\n", v);
            malas++;
        } else {
            g.op.tema = f, g.env_tema = true, g.env_tema_v = f;
        }
    }
    tx_idioma(g.op.idioma == 1 ? Idioma::en : Idioma::es); /* T8.3b (A): el idioma de la interfaz, desde ya */
    return malas ? -1 : 0;
}

extern "C" int eo_cambiado(void) {
    iniciar();
    return iguales(a_guardar(), g.fich) ? 0 : 1;
}

extern "C" int eo_guardar(void) {
    iniciar();
    const EntrenoOpciones o = a_guardar();
    if (iguales(o, g.fich)) return 0; /* nada que guardar */
    const std::string ruta = eo_ruta();
    std::string texto, salida;
    bool existe = false;
    if (!leer_fichero(ruta, texto, existe)) {
        std::fprintf(stderr, "scon4: entreno.ini: no se puede leer %s para guardar: %s\n", ruta.c_str(), std::strerror(errno));
        return -1;
    }
    if (!existe) {
        salida = plantilla(o);
    } else {
        std::vector<Linea> ls = partir(texto, nullptr);
        /* 1) las líneas que ya están: solo cambia el valor de las que cambian (y solo si el que tienen se lee distinto) */
        for (Linea& l : ls) {
            if (!l.es_clave) continue;
            const Clave* k = buscar(l.sec, l.clave);
            if (k == nullptr) continue;
            EntrenoOpciones viejo = o;
            std::string err;
            if (leer_valor(*k, l.txt.substr(l.v0, l.v1 - l.v0), viejo, err) && igual(*k, viejo, o)) continue;
            l.txt = l.txt.substr(0, l.v0) + valor_txt(*k, o) + l.txt.substr(l.v1);
            l.v1 = l.v0 + valor_txt(*k, o).size();
        }
        /* 2) las claves que faltan, al final de su sección (detrás de su última línea con clave, o de la cabecera) */
        for (const Clave& k : CLAVES) {
            bool esta = false;
            for (const Linea& l : ls) esta |= l.es_clave && l.sec == k.sec && l.clave == k.nombre;
            if (esta || omitir(k, o)) continue; /* T7.24a (A): formato y franjas sin tocar, sin línea */
            long donde = -1;
            for (size_t i = 0; i < ls.size(); i++)
                if (ls[i].sec == k.sec && (ls[i].es_clave || ls[i].es_seccion)) donde = static_cast<long>(i);
            Linea nueva;
            nueva.txt = std::string(k.nombre) + " = " + valor_txt(k, o);
            nueva.sec = k.sec, nueva.clave = k.nombre, nueva.es_clave = true;
            if (donde < 0) { /* la sección tampoco está: al final */
                if (!ls.empty() && !recortar(ls.back().txt).empty()) ls.push_back(Linea{});
                Linea cab;
                cab.txt = std::string("[") + k.sec + "]", cab.sec = k.sec, cab.es_seccion = true;
                ls.push_back(cab);
                ls.push_back(nueva);
            } else {
                ls.insert(ls.begin() + donde + 1, nueva);
            }
        }
        for (size_t i = 0; i < ls.size(); i++) {
            salida += ls[i].txt;
            salida += '\n'; /* también tras la última, aunque el fichero no la tuviera */
        }
    }
    crear_carpeta(ruta);
    const std::string tmp = ruta + ".tmp";
    FILE* f = std::fopen(tmp.c_str(), "wb");
    if (f == nullptr) {
        std::fprintf(stderr, "scon4: entreno.ini: no se puede escribir %s: %s\n", tmp.c_str(), std::strerror(errno));
        return -1;
    }
    const bool ok = std::fwrite(salida.data(), 1, salida.size(), f) == salida.size();
#if defined(__vita__)
    /* RKO (08/12/26 16:33) — T9.16a (B, R2): en la Vita fflush no llega al almacenamiento (fsync de newlib = sceIoSyncByFd) y sceIoRename NO pisa un
     * destino que existe (os/tarjeta.c renombrar, docs/f9/tarjeta-vita.md): sin el remove, el 2.º guardado fallaba y dejaba el .tmp. Un corte entre
     * el remove y el rename deja solo RUTA.tmp (las opciones: valores por defecto al arrancar; no son partidas). El PC, igual que antes */
    const bool sync_ok = std::fflush(f) == 0 && fsync(fileno(f)) == 0;
    if (std::fclose(f) != 0 || !ok || !sync_ok || (std::remove(ruta.c_str()), std::rename(tmp.c_str(), ruta.c_str())) != 0) {
#else
    if (std::fclose(f) != 0 || !ok || std::rename(tmp.c_str(), ruta.c_str()) != 0) {
#endif
        std::fprintf(stderr, "scon4: entreno.ini: no se puede escribir %s: %s\n", ruta.c_str(), std::strerror(errno));
        return -1;
    }
    /* T7.24a (A): lo que se ha escrito ya está en el fichero (antes de g.fich = o: omitir compara con el g.fich de antes) */
    for (const Clave& k : CLAVES)
        if (!omitir(k, o)) {
            if (k.off == offsetof(EntrenoOpciones, formato)) g.formato_en_fichero = g.formato_explicito = true;
            if (k.off == offsetof(EntrenoOpciones, franjas)) g.franjas_en_fichero = g.franjas_explicitas = true;
        }
    g.fich = o;
    /* lo que puso el entorno y ahora está en el fichero (porque se cambió en el menú) ya es del fichero */
    if (g.env_capas) g.env_capas = (g.op.capas & CAPA_TODAS) == (g.env_capas_v & CAPA_TODAS);
    if (g.env_tarjetas) g.env_tarjetas = g.op.tarjetas == g.env_tarjetas_v;
    if (g.env_formato) g.env_formato = g.op.formato == g.env_formato_v; /* T7.22b (C) */
    if (g.env_marcador) g.env_marcador = g.op.marcador == g.env_marcador_v; /* T7.24a (A) */
    if (g.env_franjas) g.env_franjas = g.op.franjas == g.env_franjas_v;
    if (g.env_marco) g.env_marco = g.env_marco_v == g.op.marco;
    if (g.env_idioma) g.env_idioma = g.op.idioma == g.env_idioma_v; /* T8.3b (A) */
    if (g.env_tema) g.env_tema = g.op.tema == g.env_tema_v;
    std::fprintf(stderr, "scon4: entreno.ini: guardado en %s\n", ruta.c_str());
    return 0;
}
