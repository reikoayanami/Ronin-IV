/* RKO (23/10/26 17:25) — T7.5: el backend de aurora (docs/f7/imagen.md §3.2 y §3.4; solo preset linux-gcc-ventana). La FIFO
 * de hardware de cada frame pasa por gxtrad (el traductor en C99) y sus bytes van a la FIFO de aurora con
 * aurora::gx::fifo::write_data; al final, publish (el hilo «Aurora FIFO processor» empieza) y drain (espera a que termine:
 * ese hilo lee la RAM de consola y el juego no puede seguir cambiándola, imagen.md §3.5 punto 2).
 *
 * Todavía no está enganchado al bucle del juego (T7.14): aurora la inicia ventana.c (va_iniciar) y enviar tiene que llamarse
 * entre aurora_begin_frame y aurora_end_frame, en la pila del host. presentar no hace nada: el frame lo presenta
 * aurora_end_frame. El registro de gxdec vive en el traductor y persiste entre frames, como en el backend nulo. */
#include "gfx_backend.h"
#include "gxtrad.h"

#include "gx/fifo.hpp" /* interna de aurora (lib/gx): la FIFO que lee su procesador de órdenes */

namespace {

GxTrad g_trad;
bool g_iniciado = false;

void sumidero(void*, const void* datos, uint32_t len) { aurora::gx::fifo::write_data(datos, len); }

int ba_iniciar(const GxBackendConfig*) {
    if (g_iniciado) gxtrad_cerrar(&g_trad);
    gxtrad_iniciar(&g_trad, sumidero, nullptr);
    g_iniciado = true;
    return 0;
}

int ba_enviar(const uint8_t* fifo, uint32_t len, const GxMemView* mem) {
    const int rc = gxtrad_frame(&g_trad, fifo, len, mem);
    aurora::gx::fifo::publish();
    aurora::gx::fifo::drain();
    return rc;
}

void ba_presentar() {}

void ba_restaurar(const GxRegFile* r) {
    if (r != nullptr) gxtrad_restaurar(&g_trad, r);
}

uint64_t ba_hash_frame() { return g_trad.es.dec.hash; }

void ba_cerrar() {
    if (g_iniciado) gxtrad_cerrar(&g_trad);
    g_iniciado = false;
}

} // namespace

extern "C" const GxBackend gx_backend_aurora = {
    "aurora", ba_iniciar, ba_enviar, ba_presentar, ba_restaurar, ba_hash_frame, ba_cerrar,
};
