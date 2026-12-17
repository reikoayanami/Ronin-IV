/* RKO (15/11/26 12:25) — T8.3b (A): el catálogo de cadenas de la interfaz del port (port/src/gfx/textos.h, textos_a.inc de A y textos_b.inc de B),
 * sin ImGui ni juego. Falla si: a una cadena le falta una lengua (vacía); los especificadores de formato (%d, %s, %.0f, %04x…) no son
 * los mismos y en el mismo orden en las dos; el inglés lleva letras o palabras del español (á, ñ, ¿, «», «de», «pulsa»…; salvo los
 * nombres propios de PROPIOS); tx() no sigue a tx_idioma() o se sale del catálogo. Antes, comprueba que esos detectores detectan de
 * verdad (casos malos a mano). Deja catalogo.tsv (id, es, en; con \n escapado) en la carpeta de trabajo para build/t83b/a/comprobar.py.
 * Argumento: la carpeta de trabajo. */
#include "textos.h"

#include <cctype>
#include <cstdio>
#include <cstring>
#include <set>
#include <string>
#include <vector>

#include <sys/stat.h>

static int fallos, pruebas;
#define OK(c, ...)                                                     \
    do {                                                               \
        pruebas++;                                                     \
        if (!(c)) {                                                    \
            fallos++;                                                  \
            std::fprintf(stderr, "FALLO %s:%d: ", __FILE__, __LINE__); \
            std::fprintf(stderr, __VA_ARGS__);                         \
            std::fputc('\n', stderr);                                  \
        }                                                              \
    } while (0)

namespace {

/* los especificadores de formato de printf, en orden («%%» no cuenta): «%s», «%04x», «%.0f», «%-16s»… */
std::vector<std::string> formatos(const char* s) {
    std::vector<std::string> v;
    for (const char* p = s; *p; p++) {
        if (*p != '%') continue;
        if (p[1] == '%') {
            p++;
            continue;
        }
        const char* q = p + 1;
        while (*q && std::strchr("-+ #0", *q)) q++;
        while (*q && (std::isdigit(static_cast<unsigned char>(*q)) || *q == '*' || *q == '.')) q++;
        while (*q && std::strchr("hlLqjzt", *q)) q++;
        if (*q) q++; /* la conversión */
        v.emplace_back(p, q);
        p = q - 1;
    }
    return v;
}

/* letras y signos que en inglés no salen (UTF-8): á é í ó ú ü ñ (y mayúsculas), ¿ ¡ « » */
const char* const MARCAS_ES[] = {"\xc3\xa1", "\xc3\xa9", "\xc3\xad", "\xc3\xb3", "\xc3\xba", "\xc3\xbc", "\xc3\xb1", "\xc3\x81", "\xc3\x89",
                                 "\xc3\x8d", "\xc3\x93", "\xc3\x9a", "\xc3\x91", "\xc2\xbf", "\xc2\xa1", "\xc2\xab", "\xc2\xbb"};
/* palabras del español que no son inglés (en minúsculas, enteras) */
const char* const PALABRAS_ES[] = {"de", "del", "la", "las", "los", "el", "con", "sin", "que", "por", "para", "una", "uno", "unos", "unas", "es",
                                   "al", "su", "sus", "se", "lo", "como", "pero", "este", "esta", "todo", "nada", "cuando", "si", "ya", "hay",
                                   "en", "y", "pulsa", "mando", "mandos", "boton", "botones", "pestana", "guardar", "volver", "cambiar",
                                   "cerrar", "jugador", "cajas", "caja", "esferas", "golpe", "agarre", "ventana", "fichero", "seguir",
                                   "paso", "pasos", "asignar", "sonido", "pantalla", "colores", "visor", "entrenamiento", "salta",
                                   "suelta", "gris", "azul", "verde", "amarillo", "rojo", "naranja", "rosa", "idioma", "marco", "franjas"};
/* RKO (15/11/26 12:39) — T8.3b (R): palabras de PALABRAS_ES que en un id concreto son inglés a propósito, no español (sin esto, el filtro obligaba a
 * abreviaturas peores: «STU» por «SU», «pos» sin ejes): «SU»/«su» = startup (frame data) y la «y» del eje en la línea de posición. Una
 * excepción vale solo en su id: en cualquier otro, «su» y «y» siguen siendo español. */
struct Permitida {
    const char* id;
    const char* palabra; /* en minúsculas */
};
const Permitida PERMITIDAS[] = {{"vp_arr", "su"}, {"vp_arr_c", "su"}, {"vp_sec_pos", "y"}};
bool permitida(const std::string& id, const std::string& w) {
    for (const Permitida& p : PERMITIDAS)
        if (id == p.id && w == p.palabra) return true;
    return false;
}
/* ids cuyo inglés puede llevar español a propósito (nombres propios) */
const char* const PROPIOS[] = {"em_v_idioma_es"};
/* fragmentos del inglés que son claves o valores de ficheros, rutas o variables (se quitan antes de buscar palabras) */
const char* const DE_FICHERO[] = {"[jugador.N] perfil", "mandos.ini", "~/.config/scon4/marcos/",
                                  "SCON4_MARCOS_DIR", "SCON4_SDL", "--mando"};

/* lo que encuentra de español en `s` («» si nada); `id`: el de la cadena (para PERMITIDAS; T8.3b, R) */
std::string espanol(std::string s, const std::string& id = "") {
    for (const char* m : MARCAS_ES)
        if (s.find(m) != std::string::npos) return std::string("la marca ") + m;
    for (const char* f : DE_FICHERO)
        for (size_t p; (p = s.find(f)) != std::string::npos;) s.replace(p, std::strlen(f), " ");
    std::string w, w0; /* en minúsculas y tal cual (una letra sola cuenta solo en minúscula: «Y» es el botón; «y», la conjunción) */
    for (size_t i = 0; i <= s.size(); i++) {
        const char c = i < s.size() ? s[i] : ' ';
        if (std::isalpha(static_cast<unsigned char>(c))) {
            w += static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
            w0 += c;
            continue;
        }
        if (!w.empty()) {
            for (const char* p : PALABRAS_ES)
                if (w == p && (w.size() > 1 || w0 == w) && !permitida(id, w)) return "la palabra «" + w0 + "»";
            w.clear(), w0.clear();
        }
    }
    return "";
}

std::string escapar(const char* s) {
    std::string r;
    for (; *s; s++) {
        if (*s == '\n') r += "\\n";
        else if (*s == '\t') r += "\\t";
        else r += *s;
    }
    return r;
}

} // namespace

int main(int argc, char** argv) {
    if (argc < 2) {
        std::fprintf(stderr, "uso: test_textos DIR\n");
        return 2;
    }
    const std::string dir = argv[1];
    mkdir(dir.c_str(), 0777);

    /* 0) los detectores detectan (si no, el resto no prueba nada) */
    OK(formatos("a %d b %s c %%  %.0f %04x %-16s").size() == 5 && formatos("a %d b %s c %%  %.0f %04x %-16s")[3] == "%04x", "formatos()");
    OK(formatos("Paso %d de %d") == formatos("Step %d of %d"), "formatos iguales");
    OK(formatos("Paso %d de %d") != formatos("Step %d of %s"), "formatos distintos (conversión)");
    OK(formatos("%s: %s") != formatos("%s"), "formatos distintos (número)");
    OK(formatos("%s y %d") != formatos("%d and %s"), "formatos distintos (orden)");
    OK(formatos("100%% sí").empty(), "%% no cuenta");
    OK(!espanol("Pulsa el botón").empty() && !espanol("Step 1 de 16").empty() && !espanol("«hola»").empty() && !espanol("Cancel y back").empty(),
       "espanol() no detecta");
    OK(espanol("Press: stick up").empty() && espanol("A, B, X, Y, Z").empty() && espanol("Controller: %s  (%04x:%04x)").empty() && espanol("16:9 only").empty() &&
       espanol("change it by hand in mandos.ini").empty(), "espanol() da falsos positivos");
    /* T8.3b (R): las excepciones valen solo en su id y solo para su palabra */
    OK(espanol("SU", "vp_arr").empty() && espanol("su 5", "vp_arr_c").empty() && espanol("x 1  y 2  z 3", "vp_sec_pos").empty(),
       "PERMITIDAS no se aplica en su id");
    OK(!espanol("SU", "vp_act").empty() && !espanol("su 5").empty() && !espanol("x 1  y 2", "vp_arr").empty() &&
           !espanol("pulsa y suelta", "vp_sec_pos").empty() && !espanol("su golpe", "vp_arr_c").empty(),
       "PERMITIDAS se cuela fuera de su id o de su palabra");

    /* 1) tx() y el idioma */
    OK(tx_idioma() == Idioma::es, "el idioma por defecto no es es");
    OK(tx_num() > 0, "catálogo vacío");
    OK(std::strcmp(tx(TextoId::em_pestana_visor), "Visor") == 0, "em_pestana_visor en es: %s", tx(TextoId::em_pestana_visor));
    tx_idioma(Idioma::en);
    OK(tx_idioma() == Idioma::en && std::strcmp(tx(TextoId::em_pestana_visor), tx(TextoId::em_pestana_visor, Idioma::en)) == 0 &&
           std::strcmp(tx(TextoId::em_pestana_visor), "Visor") != 0,
       "tx() no sigue a tx_idioma(en)");
    OK(std::strcmp(tx(TextoId::em_titulo, Idioma::es), "Entrenamiento") == 0, "tx(id, es) con el idioma en en");
    tx_idioma(Idioma::es);
    OK(std::strcmp(tx(TextoId::em_titulo), "Entrenamiento") == 0, "vuelta a es");
    OK(*tx(TextoId::N_TEXTOS) == 0 && *tx(static_cast<TextoId>(-1)) == 0 && *tx_nombre(TextoId::N_TEXTOS) == 0, "fuera del catálogo no da \"\"");

    /* 2) el catálogo entero */
    std::set<std::string> nombres;
    int n_es = 0, n_en = 0, n_a = 0, n_b = 0;
    FILE* f = std::fopen((dir + "/catalogo.tsv").c_str(), "wb");
    OK(f != nullptr, "no se escribe %s/catalogo.tsv", dir.c_str());
    for (int i = 0; i < tx_num(); i++) {
        const TextoId id = static_cast<TextoId>(i);
        const std::string nom = tx_nombre(id);
        const char* es = tx(id, Idioma::es);
        const char* en = tx(id, Idioma::en);
        OK(!nom.empty() && nombres.insert(nom).second, "id %d sin nombre o repetido (%s)", i, nom.c_str());
        (nom.rfind("em_", 0) == 0 || nom.rfind("ea_", 0) == 0) ? n_a++ : n_b++;
        OK(*es != 0, "%s: falta el español", nom.c_str());
        OK(*en != 0, "%s: falta el inglés", nom.c_str());
        n_es += *es != 0, n_en += *en != 0;
        OK(formatos(es) == formatos(en), "%s: los formatos no casan («%s» / «%s»)", nom.c_str(), es, en);
        bool propio = false;
        for (const char* p : PROPIOS) propio |= nom == p;
        if (!propio) {
            const std::string m = espanol(en, nom);
            OK(m.empty(), "%s: el inglés lleva %s: «%s»", nom.c_str(), m.c_str(), en);
        }
        OK(std::strchr(es, '\t') == nullptr && std::strchr(en, '\t') == nullptr, "%s: tabulador", nom.c_str());
        if (f) std::fprintf(f, "%s\t%s\t%s\n", nom.c_str(), escapar(es).c_str(), escapar(en).c_str());
    }
    if (f) std::fclose(f);
    std::printf("test_textos: %d cadenas (%d de A: em_/ea_, %d de B), %d en español, %d en inglés\n", tx_num(), n_a, n_b, n_es, n_en);

    if (fallos) {
        std::fprintf(stderr, "test_textos: %d fallos de %d\n", fallos, pruebas);
        return 1;
    }
    std::printf("test_textos: OK (%d comprobaciones)\n", pruebas);
    return 0;
}
