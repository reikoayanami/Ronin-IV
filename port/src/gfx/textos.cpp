/* RKO (15/11/26 12:09) — T8.3b (A): el catálogo de cadenas de la interfaz del port (textos.h): las dos lenguas de cada id, sacadas de
 * textos_a.inc (A) y textos_b.inc (B), y el idioma vigente. C++ estándar; nada de aquí toca el juego. */
#include "textos.h"

#include <cstddef>

namespace {

struct Entrada {
    const char* nombre;
    const char* es;
    const char* en;
};

const Entrada CATALOGO[] = {
#define TX(id, es, en) {#id, es, en},
#include "textos_a.inc"
#include "textos_b.inc"
#undef TX
};
static_assert(sizeof CATALOGO / sizeof CATALOGO[0] == static_cast<size_t>(TextoId::N_TEXTOS), "el catálogo y el enum no casan");

Idioma g_idioma = Idioma::es;

const Entrada* entrada(TextoId id) {
    const int i = static_cast<int>(id);
    return i >= 0 && i < tx_num() ? &CATALOGO[i] : nullptr;
}

} // namespace

void tx_idioma(Idioma i) { g_idioma = i == Idioma::en ? Idioma::en : Idioma::es; }
Idioma tx_idioma() { return g_idioma; }

const char* tx(TextoId id, Idioma i) {
    const Entrada* e = entrada(id);
    if (e == nullptr) return "";
    return i == Idioma::en ? e->en : e->es;
}

const char* tx(TextoId id) { return tx(id, g_idioma); }

const char* tx_nombre(TextoId id) {
    const Entrada* e = entrada(id);
    return e != nullptr ? e->nombre : "";
}
