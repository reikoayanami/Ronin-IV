/* RKO (19/11/26 13:14) — T8.14 (D): la cola de la DSP para el host (contrato en include/os/dsp_cola.h; ADR 007, decisión técnica 7).
 *
 * Un anillo de DSP_COLA_HUECOS fotos con un contador de versión por hueco (seqlock): el productor (el hilo de la simulación) pone la versión
 * impar (2n − 1) antes de escribir la foto n y la par (2n) al acabar, y luego publica n; un lector copia la foto y compara la versión antes y
 * después: si cambió, la foto se pisó mientras la copiaba y se da por perdida. Ni el productor espera al lector ni al revés, y el productor
 * no lee nada de lo que escribe el lector (no hay índice del lector: con la cola llena, lo más viejo se pisa sin preguntar).
 * La memoria se reserva la primera vez que se mete una foto (solo con el sonido encendido: la llama salCtrlDsp). Nota: la copia de los
 * datos mientras el productor podría estar pisándolos es la carrera benigna de todo seqlock (se detecta con la segunda lectura y se descarta). */
#include "os/dsp_cola.h"

#include <stdatomic.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

#include "guestmem.h"
#include "os/gos.h"

typedef struct Hueco {
    _Atomic u64 ver; /* 2n − 1 escribiendo la foto n; 2n, la foto n entera */
    DspFoto f;
} Hueco;

static Hueco* cola;              /* DSP_COLA_HUECOS huecos; la reserva el productor antes de publicar la primera foto */
static u64 siguiente;            /* solo el productor: el número de la última foto metida */
static _Atomic u64 publicadas;   /* el número de la última foto entera (release del productor, acquire de los lectores) */

/* ¿[dir, dir + bytes) está dentro de MEM1? (la DSP de verdad lee la RAM principal) */
int gos_dsp_cola_en_mem1(u32 dir, u32 bytes) {
    return dir >= 0x80000000u && dir <= 0x80000000u + GMEM_MEM1_SIZE && bytes <= 0x80000000u + GMEM_MEM1_SIZE - dir;
}

/* ------------------------------------------------------------------------------------------------------------------------------------
 * RKO (20/11/26 01:18) — T8.16 (C): el flujo sin pérdidas para el renderizador del host (contrato al final de include/os/dsp_cola.h).
 * Cola SPSC de Vyukov sin cerrojos: el productor engancha el nodo nuevo en fin->sig (release) y el consumidor lo ve con un acquire
 * desde su nodo de guarda; al avanzar, el nodo visto pasa a ser la guarda y se libera la anterior. Cada nodo se reserva con malloc en el
 * hilo de la simulación y se libera en el del host (malloc del sistema, seguro entre hilos). La simulación no lee nada del consumidor
 * salvo la cuenta atómica de bytes pendientes (el tope). */
static atomic_int fl_abierto;
static DspEvento* fl_fin;       /* solo el productor: el último nodo enganchado */
static DspEvento* fl_guarda;    /* solo el consumidor: el nodo ya consumido (o la guarda inicial) */
static u64 fl_sec;              /* solo el productor: el último número de secuencia dado */
static _Atomic u64 fl_pend, fl_max_pend, fl_eventos, fl_fotos, fl_escrituras, fl_bytes_aram;
static atomic_uint fl_perd_fotos, fl_perd_aram;
static u64 fl_tope = DSP_FLUJO_TOPE; /* pruebas: gos_dsp_flujo_fijar_tope */

void gos_dsp_flujo_fijar_tope(u64 bytes) { fl_tope = bytes ? bytes : DSP_FLUJO_TOPE; }

void gos_dsp_flujo_abrir(void) {
    if (atomic_load(&fl_abierto)) return;
    fl_guarda = calloc(1, offsetof(DspEvento, datos) + 8); /* la guarda inicial: sin carga */
    if (fl_guarda == NULL) return;
    fl_fin = fl_guarda;
    fl_sec = 0;
    atomic_store(&fl_pend, 0), atomic_store(&fl_max_pend, 0), atomic_store(&fl_eventos, 0), atomic_store(&fl_fotos, 0);
    atomic_store(&fl_escrituras, 0), atomic_store(&fl_bytes_aram, 0), atomic_store(&fl_perd_fotos, 0), atomic_store(&fl_perd_aram, 0);
    atomic_store(&fl_abierto, 1);
}

void gos_dsp_flujo_cerrar(void) {
    DspEvento* e;

    if (!atomic_load(&fl_abierto)) return;
    atomic_store(&fl_abierto, 0);
    while ((e = fl_guarda) != NULL) {
        fl_guarda = atomic_load_explicit(&e->sig, memory_order_acquire);
        free(e);
    }
    fl_fin = NULL;
}

int gos_dsp_flujo_abierto(void) { return atomic_load_explicit(&fl_abierto, memory_order_relaxed); }

u64 gos_dsp_flujo_secuencia(void) { return atomic_load_explicit(&fl_abierto, memory_order_relaxed) ? ++fl_sec : 0; }

/* reserva un nodo de tam bytes de carga; con el tope pasado (o sin memoria) devuelve un PERDIDO pequeño del mismo número */
static DspEvento* fl_nuevo(u32 tipo, u32 tam) {
    u64 pend = atomic_load_explicit(&fl_pend, memory_order_relaxed);
    size_t total = offsetof(DspEvento, datos) + tam;
    DspEvento* e = NULL;

    if (pend + total <= fl_tope) e = malloc(total);
    if (e == NULL) {
        e = malloc(offsetof(DspEvento, datos) + 8); /* un PERDIDO sin carga (no se reserva la unión entera) */
        if (e == NULL) return NULL; /* ni eso: el consumidor verá un hueco de numeración y lo saltará al cerrar */
        if (tipo == DSP_EV_FOTO) atomic_fetch_add(&fl_perd_fotos, 1);
        else atomic_fetch_add(&fl_perd_aram, 1);
        e->aram = tipo;
        e->bytes = 0;
        tipo = DSP_EV_PERDIDO;
        total = offsetof(DspEvento, datos) + 8;
    }
    atomic_store_explicit(&e->sig, NULL, memory_order_relaxed);
    e->secuencia = ++fl_sec;
    e->tipo = tipo;
    e->tam = (u32)total;
    return e;
}

static void fl_enganchar(DspEvento* e) {
    u64 p = atomic_fetch_add_explicit(&fl_pend, e->tam, memory_order_relaxed) + e->tam;

    if (p > atomic_load_explicit(&fl_max_pend, memory_order_relaxed)) atomic_store_explicit(&fl_max_pend, p, memory_order_relaxed);
    atomic_fetch_add_explicit(&fl_eventos, 1, memory_order_relaxed);
    atomic_store_explicit(&fl_fin->sig, e, memory_order_release);
    fl_fin = e;
}

static void flujo_foto(const DspFoto* f) {
    DspEvento* e;
    u32 tam;

    if (!atomic_load_explicit(&fl_abierto, memory_order_relaxed)) return;
    tam = (u32)offsetof(DspFoto, datos) + f->bytes;
    e = fl_nuevo(DSP_EV_FOTO, tam);
    if (e == NULL) return;
    if (e->tipo == DSP_EV_FOTO) {
        memcpy(e->datos, f, tam);
        atomic_fetch_add_explicit(&fl_fotos, 1, memory_order_relaxed);
    }
    fl_enganchar(e);
}

void gos_dsp_flujo_aram(u32 aram, const u8* src, u32 bytes) {
    DspEvento* e;

    if (!atomic_load_explicit(&fl_abierto, memory_order_relaxed) || bytes == 0) return;
    e = fl_nuevo(DSP_EV_ARAM, bytes);
    if (e == NULL) return;
    if (e->tipo == DSP_EV_ARAM) {
        e->aram = aram;
        e->bytes = bytes;
        memcpy(e->datos, src, bytes);
        atomic_fetch_add_explicit(&fl_escrituras, 1, memory_order_relaxed);
        atomic_fetch_add_explicit(&fl_bytes_aram, bytes, memory_order_relaxed);
    } else {
        e->bytes = 0; /* PERDIDO: aram = el tipo perdido; la dirección y la longitud ya no importan (la ARAM del host queda sucia) */
    }
    fl_enganchar(e);
}

const DspEvento* gos_dsp_flujo_mirar(void) {
    if (fl_guarda == NULL) return NULL;
    return atomic_load_explicit(&fl_guarda->sig, memory_order_acquire);
}

void gos_dsp_flujo_avanzar(void) {
    DspEvento* sig;

    if (fl_guarda == NULL) return;
    sig = atomic_load_explicit(&fl_guarda->sig, memory_order_acquire);
    if (sig == NULL) return;
    atomic_fetch_sub_explicit(&fl_pend, sig->tam, memory_order_relaxed);
    free(fl_guarda);
    fl_guarda = sig;
}

void gos_dsp_flujo_cuentas(DspFlujoCuentas* c) {
    c->eventos = atomic_load(&fl_eventos);
    c->fotos = atomic_load(&fl_fotos);
    c->escrituras = atomic_load(&fl_escrituras);
    c->bytes_aram = atomic_load(&fl_bytes_aram);
    c->perdidas_fotos = atomic_load(&fl_perd_fotos);
    c->perdidas_aram = atomic_load(&fl_perd_aram);
    c->pendientes = atomic_load(&fl_pend);
    c->max_pendientes = atomic_load(&fl_max_pend);
}

u64 gos_dsp_cola_meter(u32 lista, u32 tam_primera, u32 n, const DspColaTrozo* trozos) {
    Hueco* h;
    DspFoto* f;
    u64 num;
    u32 i, k = 0, off = 0;

    if (cola == NULL) {
        cola = calloc(DSP_COLA_HUECOS, sizeof *cola);
        if (cola == NULL) return 0;
    }
    num = ++siguiente;
    h = &cola[(num - 1) % DSP_COLA_HUECOS];
    atomic_store_explicit(&h->ver, 2 * num - 1, memory_order_relaxed);
    atomic_thread_fence(memory_order_release);
    f = &h->f;
    f->numero = num;
    f->tiempo = OSGetTime();
    f->lista = lista;
    f->tam_primera = tam_primera;
    f->recortada = 0;
    for (i = 0; i < n; i++) {
        u32 b = trozos[i].bytes;
        if (k == DSP_COLA_TROZOS || !gos_dsp_cola_en_mem1(trozos[i].dir, b)) {
            f->recortada = 1;
            continue;
        }
        if (b > DSP_COLA_DATOS - off) {
            b = DSP_COLA_DATOS - off;
            f->recortada = 1;
        }
        f->trozo[k].tipo = trozos[i].tipo;
        f->trozo[k].indice = trozos[i].indice;
        f->trozo[k].dir = trozos[i].dir;
        f->trozo[k].bytes = b;
        f->trozo[k].off = off;
        memcpy(f->datos + off, gmem_host(trozos[i].dir), b);
        off += b;
        k++;
    }
    f->n_trozos = k;
    f->bytes = off;
    atomic_store_explicit(&h->ver, 2 * num, memory_order_release);
    atomic_store_explicit(&publicadas, num, memory_order_release);
    flujo_foto(f); /* RKO (20/11/26 01:18) — T8.16 (C): y al flujo sin pérdidas, si el host lo tiene abierto */
    return num;
}

u64 gos_dsp_cola_ultima(void) { return atomic_load_explicit(&publicadas, memory_order_acquire); }

int gos_dsp_cola_leer(u64 numero, DspFoto* f) {
    u64 ult = atomic_load_explicit(&publicadas, memory_order_acquire), v1, v2;
    const Hueco* h;
    u32 bytes, n;

    if (numero == 0 || numero > ult) return 0;
    if (ult - numero >= DSP_COLA_HUECOS) return -1;
    h = &cola[(numero - 1) % DSP_COLA_HUECOS]; /* cola ya está reservada: publicadas ≥ 1 se publicó después (release/acquire) */
    v1 = atomic_load_explicit(&h->ver, memory_order_acquire);
    if (v1 != 2 * numero) return -1; /* ya la está pisando (o la pisó) una foto más nueva */
    memcpy(f, &h->f, offsetof(DspFoto, trozo));
    n = f->n_trozos < DSP_COLA_TROZOS ? f->n_trozos : DSP_COLA_TROZOS;
    bytes = f->bytes < DSP_COLA_DATOS ? f->bytes : DSP_COLA_DATOS;
    memcpy(f->trozo, h->f.trozo, n * sizeof f->trozo[0]);
    memcpy(f->datos, h->f.datos, bytes);
    atomic_thread_fence(memory_order_acquire);
    v2 = atomic_load_explicit(&h->ver, memory_order_relaxed);
    if (v2 != v1) return -1;
    f->n_trozos = n;
    f->bytes = bytes;
    return 1;
}
