/* RKO (15/11/26 12:09) — T8.3b (A): el idioma de la interfaz del port (Español / English; build/t83b/REGLAS.md). Todas las cadenas que la
 * interfaz dibuja sobre la imagen (menú F10, asistente de mandos, tarjetas, avisos, paneles del visor, pausa) pasan por tx(): un id por
 * cadena, con su texto en las dos lenguas. NO pasan por aquí: el texto del juego, los mensajes de la terminal (stderr, siguen en
 * español), las claves y valores de los ficheros (entreno.ini, mandos.ini) ni los ids de ImGui («##…»).
 *
 * C++ estándar, sin ImGui ni SDL (lo enlazan las pruebas tal cual; biblioteca scon4_textos en port/src/gfx/CMakeLists.txt).
 *
 * EL CATÁLOGO: una X-macro TX(id, "español", "english") por cadena, repartida en ficheros por dueño para que A y B no se pisen:
 *     textos_a.inc  A: entreno_menu.cpp (em_*) y entreno_asistente.cpp (ea_*)
 *     textos_b.inc  B: interfaz.cpp, visor_paneles.cpp, visor_sobre.cpp, sobre_soft.cpp, sobre.h
 * Cada uno edita solo el suyo. Los ids llevan el prefijo de su fichero (em_, ea_, iz_, vp_, vs_, ss_…): el enum es uno solo.
 * Reglas de cada entrada (las comprueba test_textos): las dos cadenas existen y no están vacías; los especificadores de formato
 * (%d, %s, %.0f…) son los mismos y en el mismo orden; el inglés no lleva letras ni palabras del español (á, ñ, «», «de»…).
 * El idioma vigente lo fija eo_cargar (entreno.ini [interfaz] idioma, o SCON4_VENTANA_IDIOMA) y el menú al cambiarlo; cambia al
 * momento: quien dibuja llama a tx() en cada frame (no guarda punteros a las cadenas de un idioma). */
#ifndef SCON4_GFX_TEXTOS_H
#define SCON4_GFX_TEXTOS_H

#ifndef __cplusplus
#error "textos.h es C++ (tx() con enum class): desde C, pide la cadena a un .cpp"
#endif

enum class Idioma { es, en };

enum class TextoId : int {
#define TX(id, es, en) id,
#include "textos_a.inc"
#include "textos_b.inc"
#undef TX
    N_TEXTOS
};

/* el idioma vigente (por defecto es) */
void tx_idioma(Idioma i);
Idioma tx_idioma();
/* la cadena en el idioma vigente (nunca NULL; "" si el id no existe) */
const char* tx(TextoId id);
/* la cadena en un idioma concreto (p. ej. es para lo que va además a stderr; las pruebas) */
const char* tx(TextoId id, Idioma i);
/* SOLO PRUEBAS: el nombre del id («em_pestana_visor») y cuántos hay */
const char* tx_nombre(TextoId id);
constexpr int tx_num() { return static_cast<int>(TextoId::N_TEXTOS); }

#endif
