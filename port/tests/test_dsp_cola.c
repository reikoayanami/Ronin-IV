/* RKO (19/11/26 13:16) — T8.14 (D): la cola de la DSP para el host (port/src/os/dsp_cola.c, os/dsp_cola.h; ADR 007, decisión técnica 7):
 *   - vacía al empezar (última 0; leer da 0); una foto con lista, PB y SPB copiados tal cual de la RAM de consola, con su número, la hora
 *     virtual, el tamaño del correo y los desplazamientos; leer el número siguiente da 0;
 *   - NI EL PRODUCTOR NI EL LECTOR ESCRIBEN LA RAM DE CONSOLA (MEM1 entera igual antes y después) ni la simulación lee nada de la cola (el
 *     productor no tiene índice del lector: aquí se meten fotos sin leer ninguna y nada se bloquea);
 *   - un trozo fuera de MEM1 se omite y uno que no cabe se corta (recortada = 1);
 *   - LLENA, SE DESCARTA LO MÁS VIEJO: con 40 fotos en 32 huecos, las 8 primeras dan -1 y las 32 últimas se leen enteras;
 *   - con un hilo lector a la vez que el productor (50 000 fotos), cada foto leída con 1 es coherente (todos sus bytes con el patrón de su
 *     número) y las pisadas dan -1: ni el productor espera ni el lector ve una foto a medias. */
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "guestmem.h"
#include "os/dsp_cola.h"
#include "os/gos.h"

static int fails;
#define CHECK(c)                                                                         \
    do {                                                                                 \
        if (!(c)) fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c), fails++; \
    } while (0)

#define LISTA 0x80920000u
#define PB0   0x80930000u
#define SPB0  0x80940000u
#define TAM   0x6000u /* datos por foto (DSP_COLA_DATOS) */

static DspFoto foto; /* grande: fuera de la pila */

static void patron(u32 dir, u32 bytes, u32 semilla) {
    u8* p = gmem_host(dir);
    for (u32 i = 0; i < bytes; i++) p[i] = (u8)(semilla * 31u + i * 7u);
}

/* una foto «normal»: la lista de 2 KiB, 3 PB de 0xC0 y un SPB de 0x40 */
static u64 meter_normal(void) {
    DspColaTrozo t[5] = {{DSP_TROZO_LISTA, 0, LISTA, 0x800, 0},
                         {DSP_TROZO_PB, 0, PB0, 0xC0, 0},
                         {DSP_TROZO_PB, 1, PB0 + 0x100, 0xC0, 0},
                         {DSP_TROZO_PB, 2, PB0 + 0x200, 0xC0, 0},
                         {DSP_TROZO_SPB, 0, SPB0, 0x40, 0}};
    return gos_dsp_cola_meter(LISTA, 0x1A4, 5, t);
}

/* ---- el hilo lector ---- */
static volatile int parar;
static u64 inicio; /* la primera foto del lector (las de antes son de otras partes de la prueba) */
static u64 leidas, perdidas, raras;
static DspFoto foto_l;
static void* lector(void* arg) {
    u64 n = inicio;
    (void)arg;
    while (!parar) {
        u64 ult = gos_dsp_cola_ultima();
        if (n > ult) continue;
        int r = gos_dsp_cola_leer(n, &foto_l);
        if (r == 1) {
            int ok = foto_l.numero == n && foto_l.n_trozos == 1 && foto_l.bytes == 0x400 && foto_l.lista == (u32)n;
            for (u32 i = 0; ok && i < foto_l.bytes; i++) ok = foto_l.datos[i] == (u8)n;
            if (!ok) raras++;
            leidas++;
            n++;
        } else if (r == -1) {
            perdidas++;
            n = ult > n ? ult : n + 1; /* se saltó: a la última */
        } else {
            raras += (n <= ult); /* 0 con n ≤ última no puede pasar */
        }
    }
    return NULL;
}

int main(void) {
    static u8 antes[GMEM_MEM1_SIZE];
    u64 n;
    int r;

    if (gmem_init() != 0) return 1;
    /* vacía */
    CHECK(gos_dsp_cola_ultima() == 0);
    CHECK(gos_dsp_cola_leer(1, &foto) == 0);
    CHECK(gos_dsp_cola_leer(0, &foto) == 0);

    /* una foto */
    patron(LISTA, 0x800, 1);
    patron(PB0, 0x300, 2);
    patron(SPB0, 0x40, 3);
    memcpy(antes, gmem_host(0x80000000u), GMEM_MEM1_SIZE);
    n = meter_normal();
    CHECK(n == 1 && gos_dsp_cola_ultima() == 1);
    CHECK(gos_dsp_cola_leer(1, &foto) == 1);
    CHECK(foto.numero == 1 && foto.lista == LISTA && foto.tam_primera == 0x1A4 && foto.tiempo == OSGetTime());
    CHECK(foto.n_trozos == 5 && foto.bytes == 0x800 + 3 * 0xC0 + 0x40 && foto.recortada == 0);
    CHECK(foto.trozo[0].tipo == DSP_TROZO_LISTA && foto.trozo[0].off == 0 && foto.trozo[0].bytes == 0x800);
    CHECK(foto.trozo[2].tipo == DSP_TROZO_PB && foto.trozo[2].indice == 1 && foto.trozo[2].dir == PB0 + 0x100 && foto.trozo[2].off == 0x8C0);
    CHECK(foto.trozo[4].tipo == DSP_TROZO_SPB && foto.trozo[4].off == 0x800 + 3 * 0xC0);
    CHECK(memcmp(foto.datos, gmem_host(LISTA), 0x800) == 0);
    CHECK(memcmp(foto.datos + 0x8C0, gmem_host(PB0 + 0x100), 0xC0) == 0);
    CHECK(memcmp(foto.datos + 0xA40, gmem_host(SPB0), 0x40) == 0);
    CHECK(gos_dsp_cola_leer(2, &foto) == 0);
    CHECK(memcmp(antes, gmem_host(0x80000000u), GMEM_MEM1_SIZE) == 0); /* ni meter ni leer escriben la RAM de consola */

    /* fuera de MEM1 y demasiado grande */
    {
        DspColaTrozo t[3] = {{DSP_TROZO_LISTA, 0, LISTA, 0x800, 0},
                             {DSP_TROZO_PB, 0, 0x81800000u, 0xC0, 0},  /* la ventana de pilas: fuera de MEM1 */
                             {DSP_TROZO_PB, 1, PB0, 0x10000, 0}};      /* no cabe entero */
        n = gos_dsp_cola_meter(LISTA, 0x40, 3, t);
        CHECK(gos_dsp_cola_leer(n, &foto) == 1);
        CHECK(foto.recortada == 1 && foto.n_trozos == 2 && foto.bytes == TAM && foto.trozo[1].bytes == TAM - 0x800);
        CHECK(memcmp(foto.datos + 0x800, gmem_host(PB0), TAM - 0x800) == 0);
        CHECK(gos_dsp_cola_en_mem1(0x817FFFF0u, 0x10) && !gos_dsp_cola_en_mem1(0x817FFFF0u, 0x11) && !gos_dsp_cola_en_mem1(0x7FFFFFFCu, 4));
        CHECK(!gos_dsp_cola_en_mem1(0xFFFFFFF0u, 0x20));
    }

    /* llena: 40 fotos más sin leer ninguna (el productor nunca espera); se descarta lo más viejo */
    {
        u64 base = gos_dsp_cola_ultima();
        for (int i = 0; i < 40; i++) {
            patron(LISTA, 0x800, (u32)(100 + i));
            n = meter_normal();
            CHECK(n == base + 1 + (u64)i);
        }
        for (int i = 0; i < 40; i++) {
            r = gos_dsp_cola_leer(base + 1 + (u64)i, &foto);
            if (i < 40 - DSP_COLA_HUECOS) {
                CHECK(r == -1);
            } else {
                patron(LISTA, 0x800, (u32)(100 + i));
                CHECK(r == 1 && foto.numero == base + 1 + (u64)i && memcmp(foto.datos, gmem_host(LISTA), 0x800) == 0);
            }
        }
        CHECK(gos_dsp_cola_leer(base + 41, &foto) == 0);
    }

    /* un lector a la vez: cada foto n lleva 0x400 bytes con el valor (u8)n y lista = n */
    {
        pthread_t th;
        u64 base = gos_dsp_cola_ultima(), total = 50000;
        inicio = base + 1;
        CHECK(pthread_create(&th, NULL, lector, NULL) == 0);
        for (u64 i = 1; i <= total; i++) {
            u64 num = base + i;
            DspColaTrozo t = {DSP_TROZO_LISTA, 0, LISTA, 0x400, 0};
            memset(gmem_host(LISTA), (u8)num, 0x400);
            CHECK(gos_dsp_cola_meter((u32)num, 0, 1, &t) == num);
        }
        while (gos_dsp_cola_leer(gos_dsp_cola_ultima(), &foto) != 1) {
        }
        parar = 1;
        pthread_join(th, NULL);
        printf("lector: %llu leídas, %llu saltos por pisadas, %llu raras\n", (unsigned long long)leidas, (unsigned long long)perdidas,
               (unsigned long long)raras);
        CHECK(raras == 0 && leidas > 0);
    }

    if (fails) {
        fprintf(stderr, "test_dsp_cola: %d fallos\n", fails);
        return 1;
    }
    printf("test_dsp_cola: OK\n");
    return 0;
}
