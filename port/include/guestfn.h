/* RKO (26/09/26 11:35) — T4.3: funciones del DOL en el port (tabla generada por tools/gen_guest.py) y stubs UNIMPL.
 * Modo de los stubs (variable de entorno SCON4_UNIMPL):
 *   strict   (por defecto) la primera llamada a una función sin portar aborta con su nombre y quién la llamó;
 *   tolerant devuelve 0, avisa la primera vez y cuenta llamadas; al salir escribe el informe en
 *            $SCON4_UNIMPL_REPORT (TSV: dirección, nombre, llamadas) o un resumen por stderr. */
#ifndef PORT_GUESTFN_H
#define PORT_GUESTFN_H
#include <stdint.h>

typedef struct GuestFn {
    uint32_t addr;     /* dirección en el DOL */
    const char* name;  /* nombre original (symbols.txt) */
    void* host;        /* función del port: la portada o su stub UNIMPL */
} GuestFn;

extern const GuestFn gfn_table[]; /* ordenada por addr */
extern const unsigned gfn_count;

const GuestFn* gfn_by_guest(uint32_t addr); /* NULL si no es el inicio de una función */
/* RKO (27/11/26 07:23) — T9.5 (B): O5, gfn_by_guest (y gfn_host_of) por cubos de 64 B en vez de búsqueda binaria (guestfn.c);
 * bytes de esa tabla (0 = no se pudo hacer y sigue la búsqueda binaria). */
unsigned gfn_cubos_bytes(void);
const GuestFn* gfn_by_host(const void* host);
int gfn_is_unimpl(const GuestFn* f);        /* 1 si sigue siendo el stub */

/* RKO (26/09/26 13:40) — T4.4: punteros a función guardados en RAM de consola (DISC_PTR de 32 bits).
 * gfn_guest_of: función del DOL → su dirección; función solo del port → dirección sintética 0xFFF0xxxx (nunca se
 * desreferencia: solo es un identificador). gfn_host_of hace lo contrario (NULL si no existe). 0 ↔ NULL. */
#define GFN_SYNTH_BASE 0xFFF00000u
uint32_t gfn_guest_of(void* host);
void* gfn_host_of(uint32_t guest);

unsigned long long gunimpl_hit(uint32_t addr, const char* name, void* caller);
unsigned gunimpl_distinct_hits(void);
/* RKO (26/09/26 21:05) — T5.8: escribe el informe ya (también desde un manejador de señales; solo una vez). */
void gunimpl_report(void);
#endif
