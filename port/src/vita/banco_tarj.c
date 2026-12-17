/* RKO (08/12/26 11:32) — T9.15 (A): el pase «TJ» del banco: la tarjeta de memoria en la Vita (ADR 008 §Tarjeta, filas 41, 44; build/t915/REGLAS.md
 * Hecho 3). Línea de escenarios.txt: «nombre iso frames TJ opciones…». La tarjeta va SIEMPRE en <dir>/tarjeta_prueba/<carpeta>/ (en la Vita
 * ux0:data/scon4/tarjeta_prueba/…; nunca la del usuario, ux0:data/scon4/tarjeta/A). Opciones (clave=valor, separadas por blancos):
 *   modo=guardar|cargar  (por defecto guardar) corre el juego con el guion esc/<nombre>.tsv durante «frames» frames, con SCON4_TARJETA=gci:
 *                        de esa carpeta (251 bloques en la Vita, la imagen se construye de sus .gci; lo que guarde el juego se vuelca al final de
 *                        cada operación del CARD por la secuencia .bak de tarjeta.c, en la pila del host). guardar y cargar hacen lo mismo: la
 *                        diferencia es el guion (B dice cuál guarda y cuál carga). Escribe además el SCON4_PAD_LOG (<base>.frames, montón
 *                        «heap=N», 1 por defecto) para comparar la simulación con el PC.
 *   modo=bucle           NO corre el juego: reescribe «frames» veces (o «veces=N») el primer .gci de la carpeta alternando dos versiones V0/V1 (la
 *                        V1 = la V0 con dos bytes vecinos distintos intercambiados dentro de lo que cubre la suma propia de la partida: la suma sigue
 *                        bien), con tarjeta_escribir_atomico (la secuencia de verdad) y una pausa en cada paso: la ventana larga para que el
 *                        orquestador cierre la app en medio. Sin .gci en la carpeta, uno sintético de 2 bloques (DA-SG4J-SCON4_PRUEBA_TJ.gci).
 *                        Los FNV de V0 y V1 van a res/tj_<carpeta>.conocidos.txt ANTES del bucle; cada paso, a res/tj_<carpeta>.traza.tsv.
 *   modo=comprobar       NO corre el juego: lista la carpeta (con .tmp/.bak), la carga como al arrancar (gos_tarjeta_fijar: recuperar_bak y
 *                        construir la imagen), la vuelve a listar y dice si la tarjeta está BIEN (cada .gci conocido es V0 o V1; la suma propia de
 *                        cada partida de GNT4 bien; la imagen se construye) o ROTA, y qué recuperó.
 *   dir=NOMBRE           la carpeta dentro de tarjeta_prueba/ (letras, cifras, _ y -; por defecto, el nombre de la línea)
 *   vaciar=1             antes de empezar, borra de esa carpeta los .gci, .gci.bak, .gci.tmp y .deleted (solo dentro de tarjeta_prueba/)
 *   pausa=MS             pausa en cada paso de la secuencia .bak (bucle: 100 por defecto; en el juego, 0): alarga la ventana de escritura
 *   trozo=B              escribir el .tmp en trozos de B bytes (bucle: 4096 por defecto; en el juego, de una vez)
 *   traza=1              en el juego, cada paso a res/tj_<carpeta>.traza.tsv (en bucle, siempre)
 *   heap=N               el montón del SCON4_PAD_LOG (guardar/cargar)
 *   sonido=1             (guardar/cargar; RKO 08/12/26 12:56 — T9.15 (B)) con el sonido encendido (SCON4_SONIDO=1, como los pases S): la pila del
 *                        host con tarjeta + MusyX juntos. La simulación con sonido no es la de ref/ (frames con sonido = build/ref_sonido).
 *   modo=borrar          (RKO 08/12/26 13:01 — T9.15 (B), pieza) carga la carpeta, con «bak_viejo=1» pone X.gci.bak = copia de cada X.gci, y
 *                        borra todas las partidas como CARDDelete (volcado: .deleted). Esperado: ni .gci ni .bak; ver pieza_borrar.
 *   prod=1               (guardar/cargar, solo la Vita; RKO 08/12/26 12:59 — T9.15 (B)) el camino de producción (gos_tarjeta_arranque(1):
 *                        crear_carpeta + fijar con omitir) con la raíz desviada (SCON4_TARJETA_RAIZ_PRUEBA): carpeta tarjeta_prueba/<dir>/A.
 *   corte=PASO           (bucle y guardar) cierra la app de golpe (_Exit(86)) ANTES del paso PASO de la secuencia .bak (abrir-tmp, escribir, sync,
 *                        cerrar, borrar-bak-viejo, ruta-a-bak, tmp-a-ruta, borrar-bak, hecho) en la iteración «corte_iter=K» (2 por defecto; en el
 *                        juego, el volcado K) y la vez «corte_vez=M» de ese paso en ella (1; para escribir, el trozo M); la línea «corte» va a la traza
 * Resultados: <base>.resumen.txt (y la sección «tarjeta»), <base>.tarjeta.txt (la carpeta antes y después, FNV de cada fichero, la suma de la
 * partida, las cuentas, los tiempos de cada volcado), <base>.log y, POR CARPETA (nombre fijo: no cambia entre lanzamientos), res/tj_<carpeta>.traza.tsv
 * («ms paso ruta»; la última línea dice dónde se cortó; la reescribe cada bucle o guardar con traza=1) y res/tj_<carpeta>.cortes.tsv (comprobar AÑADE
 * una fila por lanzamiento: la última línea de la traza anterior —dónde se cortó— y el veredicto). El ciclo de cortes del orquestador: un
 * escenarios.txt con «comprobar» y luego «bucle» (o un guardar con pausa=) de la MISMA carpeta, lanzado en cadena (△) y cerrado a mitad, una y
 * otra vez: cortes.tsv acumula los resultados.
 * Tiempos de los guardados: de «volcado» a «volcado-fin» (gos_tarjeta_volcar entero: construir los .gci de la imagen, compararlos y escribir los
 * que cambian por la secuencia .bak, en la pila del host); con pausa= o traza=1 incluyen las pausas y las líneas de la traza. */
#include <dirent.h>
#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#include "banco_ext.h"
#include "os/gos_host.h"
#include "os/tarjeta.h"
#include "plataforma.h"

#if defined(__vita__)
#include <psp2/kernel/threadmgr.h>
#else
#include <unistd.h>
#endif

typedef void (*PantFn)(const char* fmt, ...);
/* aquí truncar una ruta o una línea larga no rompe nada (las rutas son de tarjeta_prueba/ y caben de sobra): sin -Wformat-truncation en este fichero */
#pragma GCC diagnostic ignored "-Wformat-truncation"
#define SNP(...) ((void)snprintf(__VA_ARGS__))

static char tj_modo[16], tj_dir[64], tj_carpeta[600];
static int tj_prod; /* RKO (08/12/26 12:59) — T9.15 (B): opción prod=1 */
static unsigned tj_pausa_ms, tj_trozo, tj_veces;
static int tj_activo;
static FILE* tj_ftraza;
static FILE* tj_finfo;
static uint64_t tj_t0, tj_vol_t;
static uint32_t tj_vol_us[4096];
static unsigned tj_nvol;
static TarjetaCuentas tj_cuentas0;

/* ------------------------------------------------------------------------------------------------------------- opciones -- */
static int opcion(const char* arg, const char* clave, char* out, size_t n) {
    size_t lc = strlen(clave);
    const char* a = arg;
    while (a && *a) {
        while (*a == ' ' || *a == '\t') a++;
        if (!strncmp(a, clave, lc) && a[lc] == '=') {
            size_t k = 0;
            a += lc + 1;
            while (*a && *a != ' ' && *a != '\t' && k + 1 < n) out[k++] = *a++;
            out[k] = 0;
            return 1;
        }
        while (*a && *a != ' ' && *a != '\t') a++;
    }
    return 0;
}
static unsigned opcion_u(const char* arg, const char* clave, unsigned def) {
    char v[32];
    return opcion(arg, clave, v, sizeof v) ? (unsigned)strtoul(v, NULL, 0) : def;
}
unsigned tj_heap(const char* arg) { return opcion_u(arg, "heap", 1); }
unsigned tj_sonido(const char* arg) { return opcion_u(arg, "sonido", 0); } /* RKO (08/12/26 12:56) — T9.15 (B): sonido=1 */
int tj_es_pieza(const char* arg) {
    char m[16] = "";
    opcion(arg, "modo", m, sizeof m);
    return !strcmp(m, "bucle") || !strcmp(m, "comprobar") || !strcmp(m, "borrar"); /* RKO (08/12/26 13:01) — T9.15 (B): + borrar */
}

/* el modo, la carpeta y su ruta; -1 si el nombre de la carpeta no vale */
static int leer_opciones(const char* nombre, const char* arg) {
    if (!opcion(arg, "modo", tj_modo, sizeof tj_modo)) SNP(tj_modo, sizeof tj_modo, "guardar");
    if (!opcion(arg, "dir", tj_dir, sizeof tj_dir)) SNP(tj_dir, sizeof tj_dir, "%s", nombre);
    if (!tj_dir[0]) return -1;
    for (const char* c = tj_dir; *c; c++)
        if (!((*c >= 'a' && *c <= 'z') || (*c >= 'A' && *c <= 'Z') || (*c >= '0' && *c <= '9') || *c == '_' || *c == '-')) return -1;
    SNP(tj_carpeta, sizeof tj_carpeta, "%s/tarjeta_prueba/%s", plat_dir(), tj_dir);
    return 0;
}

/* res/tj_<carpeta>.<suf>: los ficheros por carpeta (conocidos.txt, traza.tsv, cortes.tsv) */
static void ruta_tj(char* out, size_t n, const char* suf) { SNP(out, n, "%s/res/tj_%s.%s", plat_dir(), tj_dir, suf); }
static void ruta_conocidos(char* out, size_t n) { ruta_tj(out, n, "conocidos.txt"); }

/* la etiqueta de los resultados: «-<opción sin el => …» de cada opción, como en P y TA («modo=bucle dir=x n=2» → «-modobucle-dirx-n2») */
void tj_etiqueta(const char* nombre, const char* arg, char* etq, size_t n) {
    size_t k = 0;
    const char* a = arg;
    (void)nombre;
    if (n) etq[0] = 0;
    while (*a && k + 2 < n) {
        while (*a == ' ' || *a == '\t') a++;
        if (!*a) break;
        etq[k++] = '-';
        for (; *a && *a != ' ' && *a != '\t' && k + 1 < n; a++)
            if (*a != '=') etq[k++] = *a;
        etq[k] = 0;
    }
}

static void dormir_ms(unsigned ms) {
#if defined(__vita__)
    sceKernelDelayThread(ms * 1000u);
#else
    usleep(ms * 1000u);
#endif
}

/* ----------------------------------------------------------------------------------------------------- traza y tiempos -- */
/* RKO (08/12/26 12:45) — T9.15 (A): el corte de golpe (opciones corte=PASO, corte_iter=K, corte_vez=M): en la iteración K del bucle (o el volcado K del
 * juego), la M-ésima vez que la secuencia va a hacer PASO (un nombre de tarjeta_traza_nombre: abrir-tmp, escribir, sync, cerrar, borrar-bak-viejo,
 * ruta-a-bak, tmp-a-ruta, borrar-bak, hecho…), ANTES de hacerlo: la línea «corte» a la traza (con fflush) y _Exit(86) (sin atexit ni cerrar
 * ficheros: como cerrar la app). «corte=tmp-a-ruta» = entre los dos rename (RUTA ya es .bak): el que ejercita recuperar_bak. */
static char tj_corte[24];
static unsigned tj_corte_iter = 2, tj_corte_vez = 1, tj_iter, tj_vez;
static void tj_gancho(int paso, const char* ruta) {
    uint64_t t = plat_us();
    if (paso == TARJETA_TRAZA_VOLCADO) tj_iter++, tj_vez = 0; /* en el juego, cada volcado es una «iteración» */
    if (tj_corte[0] && tj_iter == tj_corte_iter && !strcmp(tarjeta_traza_nombre(paso), tj_corte) && ++tj_vez == tj_corte_vez) {
        if (tj_ftraza) {
            fprintf(tj_ftraza, "%.3f\t%s\t%s\n%.3f\tcorte\tantes de %s (iteración %u, vez %u): _Exit(86)\n", (double)(t - tj_t0) / 1000.0,
                    tarjeta_traza_nombre(paso), ruta ? ruta : "", (double)(t - tj_t0) / 1000.0, tj_corte, tj_iter, tj_vez);
            fflush(tj_ftraza);
        }
        fprintf(stderr, "scon4-banco: TJ: corte antes de %s (iteración %u, vez %u)\n", tj_corte, tj_iter, tj_vez);
        fflush(stderr);
        _Exit(86);
    }
    if (paso == TARJETA_TRAZA_VOLCADO) tj_vol_t = t;
    else if (paso == TARJETA_TRAZA_VOLCADO_FIN && tj_nvol < sizeof tj_vol_us / sizeof tj_vol_us[0]) tj_vol_us[tj_nvol++] = (uint32_t)(t - tj_vol_t);
    if (tj_ftraza) {
        fprintf(tj_ftraza, "%.3f\t%s\t%s\n", (double)(t - tj_t0) / 1000.0, tarjeta_traza_nombre(paso), ruta ? ruta : "");
        fflush(tj_ftraza);
    }
    if (tj_pausa_ms && paso >= TARJETA_TRAZA_ABRIR && paso <= TARJETA_TRAZA_BORRAR_BAK) dormir_ms(tj_pausa_ms);
}

static int cmp_u32(const void* a, const void* b) {
    uint32_t x = *(const uint32_t*)a, y = *(const uint32_t*)b;
    return x < y ? -1 : x > y;
}

/* p50 y máximo en ms de v[0..n) (ordena v) */
static void p50_max(uint32_t* v, unsigned n, double* p50, double* max) {
    *p50 = *max = 0;
    if (!n) return;
    qsort(v, n, sizeof *v, cmp_u32);
    *p50 = v[(n - 1) / 2] / 1000.0;
    *max = v[n - 1] / 1000.0;
}

/* ------------------------------------------------------------------------------------------------------ ficheros -- */
static uint8_t* leer_fichero(const char* ruta, uint32_t* len) {
    FILE* f = fopen(ruta, "rb");
    long l;
    uint8_t* b;
    if (!f) return NULL;
    if (fseek(f, 0, SEEK_END) != 0 || (l = ftell(f)) < 0 || fseek(f, 0, SEEK_SET) != 0) {
        fclose(f);
        return NULL;
    }
    b = malloc(l ? (size_t)l : 1);
    if (b && fread(b, 1, (size_t)l, f) != (size_t)l) free(b), b = NULL;
    fclose(f);
    if (b) *len = (uint32_t)l;
    return b;
}

static uint32_t be32(const uint8_t* p) { return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) | ((uint32_t)p[2] << 8) | p[3]; }

/* la suma propia de la partida de GNT4 (fn_8008D480, tools/tarjeta.py suma_juego): -1 si no es una partida de 2 bloques de G4NJ/SG4J, 1 bien, 0 mal */
static int suma_partida(const uint8_t* g, uint32_t len) {
    const uint8_t* d = g + 0x40;
    uint32_t s = 0, i;
    if (len != 0x40 + 0x4000 || (memcmp(g, "G4NJ", 4) && memcmp(g, "SG4J", 4))) return -1;
    for (i = 0; i < 0x3FFC; i++) s += d[i];
    return s == be32(d + 0x3FFC);
}

static int termina(const char* s, const char* suf) {
    size_t a = strlen(s), b = strlen(suf);
    return a >= b && strcasecmp(s + a - b, suf) == 0;
}

static int cmp_txt(const void* a, const void* b) { return strcmp(*(char* const*)a, *(char* const*)b); }

/* los nombres de la carpeta, ordenados (malloc); -1 si no se puede abrir */
static int nombres_carpeta(const char* carpeta, char*** out) {
    DIR* dh = opendir(carpeta);
    struct dirent* de;
    char** v = NULL;
    int n = 0, cap = 0;
    *out = NULL;
    if (!dh) return -1;
    while ((de = readdir(dh)) != NULL) {
        if (!strcmp(de->d_name, ".") || !strcmp(de->d_name, "..")) continue;
        if (n == cap) {
            char** v2 = realloc(v, (size_t)(cap = cap ? cap * 2 : 16) * sizeof *v);
            if (!v2) break;
            v = v2;
        }
        v[n++] = strdup(de->d_name);
    }
    closedir(dh);
    if (n) qsort(v, (size_t)n, sizeof *v, cmp_txt);
    *out = v;
    return n;
}

typedef struct {
    int gci, tmp, bak, otros, sumas_mal, largos_mal;
    char fnvs[240]; /* «fnv16[,…]» de los .gci (para cortes.tsv) */
} Listado;

/* una línea por fichero (tamaño, FNV y, en las partidas, la suma propia) a f y al .log */
static Listado listar(FILE* f, const char* titulo) {
    char** v;
    Listado L = {0, 0, 0, 0, 0, 0, ""};
    int n = nombres_carpeta(tj_carpeta, &v), i;
    if (f) fprintf(f, "%s: %s (%d entradas)\n", titulo, tj_carpeta, n < 0 ? 0 : n);
    fprintf(stderr, "scon4-banco: tarjeta: %s: %s (%d entradas)\n", titulo, tj_carpeta, n < 0 ? 0 : n);
    for (i = 0; i < n; i++) {
        char ruta[800], linea[300];
        uint32_t len = 0;
        uint8_t* b;
        int s = -1;
        SNP(ruta, sizeof ruta, "%s/%s", tj_carpeta, v[i]);
        b = leer_fichero(ruta, &len);
        if (termina(v[i], ".gci")) {
            L.gci++;
            if (b && (len < 0x40 || (len - 0x40) % 0x2000 != 0 || (len - 0x40) / 0x2000 != ((uint32_t)b[0x38] << 8 | b[0x39]))) L.largos_mal++;
            if (b) s = suma_partida(b, len);
            if (s == 0) L.sumas_mal++;
            if (strlen(L.fnvs) + 18 < sizeof L.fnvs)
                SNP(L.fnvs + strlen(L.fnvs), sizeof L.fnvs - strlen(L.fnvs), "%s%016llx", L.fnvs[0] ? "," : "",
                    b ? (unsigned long long)tarjeta_fnv(b, len) : 0ull);
        } else if (termina(v[i], ".tmp")) {
            L.tmp++;
        } else if (termina(v[i], ".bak")) {
            L.bak++;
        } else {
            L.otros++;
        }
        SNP(linea, sizeof linea, "  %-48s %7u B  fnv=%016llx%s", v[i], (unsigned)len, b ? (unsigned long long)tarjeta_fnv(b, len) : 0ull,
                 s == 1 ? "  suma de la partida: bien" : s == 0 ? "  suma de la partida: MAL" : "");
        if (f) fprintf(f, "%s\n", linea);
        fprintf(stderr, "%s\n", linea);
        free(b);
        free(v[i]);
    }
    free(v);
    return L;
}

static void vaciar(PantFn pant) {
    char** v;
    int n = nombres_carpeta(tj_carpeta, &v), i, k = 0;
    for (i = 0; i < n; i++) {
        if (termina(v[i], ".gci") || termina(v[i], ".gci.bak") || termina(v[i], ".gci.tmp") || termina(v[i], ".deleted")) {
            char ruta[800];
            SNP(ruta, sizeof ruta, "%s/%s", tj_carpeta, v[i]);
            if (remove(ruta) == 0) k++;
        }
        free(v[i]);
    }
    free(v);
    pant("tarjeta: vaciada %s (%d ficheros fuera)\n", tj_carpeta, k);
    fprintf(stderr, "scon4-banco: tarjeta: vaciada %s (%d ficheros fuera)\n", tj_carpeta, k);
}

static int preparar_carpeta(PantFn pant) {
    char raiz[600];
    SNP(raiz, sizeof raiz, "%s/tarjeta_prueba", plat_dir());
    plat_mkdir(raiz);
    plat_mkdir(tj_carpeta);
    {
        DIR* dh = opendir(tj_carpeta);
        if (!dh) {
            pant("tarjeta: no se puede crear ni abrir %s\n", tj_carpeta);
            return -1;
        }
        closedir(dh);
    }
    return 0;
}

/* --------------------------------------------------------------------------------------------- el juego (guardar/cargar) -- */
/* antes de gos_init (y después de on_exit(fin): el atexit de la tarjeta corre antes que fin). 0, o 2 sin poder seguir. */
int tj_preparar(const char* nombre, const char* arg, const char* base, PantFn pant) {
    char ruta[700], v[8];
    if (leer_opciones(nombre, arg) != 0) {
        pant("TJ: «dir=» no vale (letras, cifras, _ y -)\n");
        return 2;
    }
    /* RKO (08/12/26 12:59) — T9.15 (B): prod=1 = el camino de producción de la Vita (gos_tarjeta_arranque: crear_carpeta con mkdir + EEXIST y
     * fijar con omitir) con la raíz desviada a <dir>/tarjeta_prueba/<dir> (SCON4_TARJETA_RAIZ_PRUEBA): la carpeta es <raíz>/A, que el 1.er arranque
     * crea (la raíz incluida) y el 2.º encuentra. Solo en la Vita (en el PC la carpeta por defecto sería la del usuario). */
    tj_prod = opcion_u(arg, "prod", 0) != 0;
    if (tj_prod) {
#if defined(__vita__)
        char raiz[600];
        SNP(raiz, sizeof raiz, "%s/tarjeta_prueba", plat_dir());
        plat_mkdir(raiz);
        setenv("SCON4_TARJETA_RAIZ_PRUEBA", tj_carpeta, 1);
        SNP(tj_carpeta + strlen(tj_carpeta), sizeof tj_carpeta - strlen(tj_carpeta), "/A");
#else
        pant("TJ: prod=1 solo en la Vita\n");
        return 2;
#endif
    } else if (preparar_carpeta(pant) != 0) return 2;
    if (opcion_u(arg, "vaciar", 0)) vaciar(pant);
    tj_pausa_ms = opcion_u(arg, "pausa", 0);
    tj_trozo = opcion_u(arg, "trozo", 0);
    if (!opcion(arg, "corte", tj_corte, sizeof tj_corte)) tj_corte[0] = 0;
    tj_corte_iter = opcion_u(arg, "corte_iter", 2), tj_corte_vez = opcion_u(arg, "corte_vez", 1), tj_iter = 0;
    tj_t0 = plat_us();
    SNP(ruta, sizeof ruta, "%s.tarjeta.txt", base);
    tj_finfo = fopen(ruta, "w");
    if (tj_finfo) fprintf(tj_finfo, "# RKO — scon4-banco (T9.15) pase TJ %s, modo %s, carpeta %s, opciones «%s»\n", nombre, tj_modo, tj_carpeta, arg);
    listar(tj_finfo, "antes");
    if (opcion(arg, "traza", v, sizeof v) && !strcmp(v, "1")) {
        ruta_tj(ruta, sizeof ruta, "traza.tsv");
        tj_ftraza = fopen(ruta, "w");
        if (tj_ftraza) fprintf(tj_ftraza, "# ms\tpaso\truta\n");
    }
    gos_tarjeta_trozo_es(tj_trozo);
    gos_tarjeta_traza = tj_gancho;
    tj_cuentas0 = *gos_tarjeta_cuentas();
    if (tj_prod) { /* T9.15 (B): prod=1, el camino de producción (ventana visible = la regla de encendido de jugar) */
        int rp;
        unsetenv("SCON4_TARJETA");
        rp = gos_tarjeta_arranque(1);
        unsetenv("SCON4_TARJETA_RAIZ_PRUEBA");
        pant("TJ prod: gos_tarjeta_arranque(1) = %d, %s\n", rp, gos_tarjeta_descripcion());
        if (tj_finfo) fprintf(tj_finfo, "prod: gos_tarjeta_arranque(1) = %d (carpeta %s)\n", rp, tj_carpeta);
        if (rp != 0) return 2;
    } else if (gos_tarjeta_fijar(TARJETA_GCI, tj_carpeta) != 0) {
        pant("TJ: no se puede cargar la tarjeta de %s (mira el .log)\n", tj_carpeta);
        return 2;
    }
    pant("tarjeta: %s\n", gos_tarjeta_descripcion());
    fprintf(stderr, "scon4-banco: tarjeta: %s (clave inicial %s)\n", gos_tarjeta_descripcion(), gos_tarjeta_clave());
    if (tj_finfo) fprintf(tj_finfo, "al arrancar: %s; clave inicial %s; .bak recuperados al cargar %u\n", gos_tarjeta_descripcion(),
                          gos_tarjeta_clave(), gos_tarjeta_cuentas()->recuperados - tj_cuentas0.recuperados);
    tj_activo = 1;
    return 0;
}

/* en fin(): la sección de la tarjeta (al resumen y al .tarjeta.txt) */
void tj_resumen(FILE* f, PantFn pant) {
    const TarjetaCuentas* c;
    char txt[900];
    double p50, max;
    u32 len = 0;
    u8* img;
    int nf = -1;
    char err[160];
    unsigned nvol;
    if (!tj_activo) return;
    tj_activo = 0;
    gos_tarjeta_traza = NULL;
    c = gos_tarjeta_cuentas();
    nvol = tj_nvol;
    p50_max(tj_vol_us, nvol, &p50, &max);
    img = gos_tarjeta_imagen(0, &len);
    if (img) {
        TarjetaFichero fs[TARJETA_MAX_FICHEROS];
        nf = tarjeta_listar(img, len, fs, err, sizeof err);
    }
    SNP(txt, sizeof txt,
             "tarjeta (TJ %s, %s): operaciones del CARD acabadas %u; volcados %u; ficheros escritos %u; errores de E/S %u; .bak recuperados %u; "
             "volcados (ms, de «volcado» a «volcado-fin»%s): n %u, p50 %.2f, máx %.2f; imagen al final fnv=%016llx (%u bloques útiles, %d ficheros); "
             "clave inicial %s; pila del host usada %u de %u B, guarda %s\n",
             tj_modo, tj_carpeta, c->operaciones - tj_cuentas0.operaciones, c->volcados - tj_cuentas0.volcados, c->escritos - tj_cuentas0.escritos,
             c->errores - tj_cuentas0.errores, c->recuperados - tj_cuentas0.recuperados, tj_pausa_ms || tj_ftraza ? ", CON pausas/traza" : "", nvol,
             p50, max, img ? (unsigned long long)tarjeta_fnv(img, len) : 0ull, img ? len / TARJETA_BLOQUE - 5u : 0u, nf, gos_tarjeta_clave(),
             gos_host_pila_usada(), (unsigned)GOS_HOST_PILA, gos_host_guarda_ok() ? "intacta" : "PISADA");
    if (f) fputs(txt, f);
    if (tj_finfo) fputs(txt, tj_finfo);
    fputs(txt, stderr);
    pant("%s", txt);
    if (tj_finfo) {
        unsigned i;
        fprintf(tj_finfo, "volcados uno a uno (ms, ordenados):");
        for (i = 0; i < nvol; i++) fprintf(tj_finfo, " %.2f", tj_vol_us[i] / 1000.0);
        fprintf(tj_finfo, "\n");
    }
    listar(tj_finfo, "después");
    if (tj_finfo) fclose(tj_finfo), tj_finfo = NULL;
    if (tj_ftraza) fclose(tj_ftraza), tj_ftraza = NULL;
}

/* ------------------------------------------------------------------------------------------- las piezas (bucle, comprobar) -- */

/* el .gci sintético: 2 bloques de SG4J/DA «SCON4_PRUEBA_TJ» con un patrón y la suma de la partida bien */
static uint8_t* sintetico(uint32_t* len) {
    uint8_t* g = calloc(1, 0x40 + 0x4000);
    uint32_t i, s = 0;
    if (!g) return NULL;
    memcpy(g, "SG4JDA", 6);
    g[6] = 0xFF;
    memcpy(g + 8, "SCON4_PRUEBA_TJ", 15);
    g[0x34] = 0x04;
    g[0x39] = 2; /* bloques */
    g[0x3A] = g[0x3B] = 0xFF;
    for (i = 0; i < 0x3FFC; i++) g[0x40 + i] = (uint8_t)(i * 7u + 3u + (i >> 8));
    for (i = 0; i < 0x3FFC; i++) s += g[0x40 + i];
    g[0x40 + 0x3FFC] = (uint8_t)(s >> 24), g[0x40 + 0x3FFD] = (uint8_t)(s >> 16), g[0x40 + 0x3FFE] = (uint8_t)(s >> 8), g[0x40 + 0x3FFF] = (uint8_t)s;
    *len = 0x40 + 0x4000;
    return g;
}

static int pieza_bucle(const BancoCtx* ctx) {
    char ruta[800], rc_txt[700], nom[256] = "";
    char** v;
    uint8_t *v0 = NULL, *v1;
    uint32_t len = 0, i, k, ini;
    int n, j, errores = 0, nuevo = 0;
    uint64_t fnv0, fnv1, t0;
    uint32_t* it_us;
    FILE* fc;
    double p50, max;

    tj_pausa_ms = opcion_u(ctx->arg, "pausa", 100);
    tj_trozo = opcion_u(ctx->arg, "trozo", 4096);
    if (!opcion(ctx->arg, "corte", tj_corte, sizeof tj_corte)) tj_corte[0] = 0;
    tj_corte_iter = opcion_u(ctx->arg, "corte_iter", 2), tj_corte_vez = opcion_u(ctx->arg, "corte_vez", 1), tj_iter = 0;
    tj_veces = opcion_u(ctx->arg, "veces", ctx->frames ? ctx->frames : 100);
    if (opcion_u(ctx->arg, "vaciar", 0)) vaciar(ctx->pant);
    n = nombres_carpeta(tj_carpeta, &v);
    for (j = 0; j < n; j++) {
        if (!nom[0] && termina(v[j], ".gci")) SNP(nom, sizeof nom, "%s", v[j]);
        free(v[j]);
    }
    free(v);
    if (nom[0]) {
        SNP(ruta, sizeof ruta, "%s/%s", tj_carpeta, nom);
        v0 = leer_fichero(ruta, &len);
        if (!v0 || len < 0x40 + 0x2000) {
            ctx->pant("bucle: %s no se puede leer o es corto\n", ruta);
            free(v0);
            return 2;
        }
    } else {
        v0 = sintetico(&len);
        if (!v0) return 2;
        tarjeta_nombre_gci(v0, nom, sizeof nom);
        SNP(ruta, sizeof ruta, "%s/%s", tj_carpeta, nom);
        nuevo = 1;
    }
    v1 = malloc(len);
    if (!v1) return 2;
    memcpy(v1, v0, len);
    /* dos bytes vecinos distintos, dentro de los 0x3FFC que cubre la suma propia (y después de la cabecera del comentario): intercambiarlos no la cambia */
    for (i = 0x40 + 0x200; i + 1 < 0x40 + 0x3FFC && i + 1 < len && v0[i] == v0[i + 1]; i++) {}
    if (i + 1 >= 0x40 + 0x3FFC || i + 1 >= len) {
        ctx->pant("bucle: %s no tiene dos bytes vecinos distintos donde cambiar\n", ruta);
        return 2;
    }
    v1[i] = v0[i + 1], v1[i + 1] = v0[i];
    fnv0 = tarjeta_fnv(v0, len), fnv1 = tarjeta_fnv(v1, len);
    ruta_conocidos(rc_txt, sizeof rc_txt);
    fc = fopen(rc_txt, "w");
    if (!fc) {
        ctx->pant("bucle: no se puede escribir %s\n", rc_txt);
        return 2;
    }
    fprintf(fc, "%s\t%016llx\t%016llx\t%u\n", nom, (unsigned long long)fnv0, (unsigned long long)fnv1, (unsigned)len);
    fclose(fc);
    ruta_tj(rc_txt, sizeof rc_txt, "traza.tsv");
    tj_ftraza = fopen(rc_txt, "w");
    tj_t0 = plat_us();
    if (tj_ftraza) {
        fprintf(tj_ftraza, "# RKO — scon4-banco (T9.15) TJ bucle: %s, V0 fnv=%016llx, V1 fnv=%016llx (bytes %u y %u intercambiados), %u veces, pausa %u ms, "
                           "trozo %u B\n# ms\tpaso\truta\n", ruta, (unsigned long long)fnv0, (unsigned long long)fnv1, (unsigned)i, (unsigned)i + 1, tj_veces,
                tj_pausa_ms, tj_trozo);
        fflush(tj_ftraza);
    }
    fprintf(stderr, "scon4-banco: TJ bucle %s: V0 %016llx V1 %016llx, %u veces, pausa %u ms, trozo %u B\n", ruta, (unsigned long long)fnv0,
            (unsigned long long)fnv1, tj_veces, tj_pausa_ms, tj_trozo);
    gos_tarjeta_trozo_es(tj_trozo);
    gos_tarjeta_traza = tj_gancho;
    if (nuevo) { /* el sintético: V0 en su sitio, sin pausas */
        unsigned p = tj_pausa_ms;
        tj_pausa_ms = 0;
        if (tarjeta_escribir_atomico(ruta, v0, len) != 0) errores++;
        tj_pausa_ms = p;
    }
    it_us = malloc((tj_veces ? tj_veces : 1) * sizeof *it_us);
    ctx->pant("bucle: %s, %u veces (V0/V1 alternas), pausa %u ms por paso: cierra la app cuando quieras\n", ruta, tj_veces, tj_pausa_ms);
    t0 = plat_us();
    ini = 1;
    for (k = ini; k < ini + tj_veces; k++) {
        uint64_t t = plat_us();
        tj_iter = k, tj_vez = 0; /* T9.15 (A): para corte_iter */
        if (tj_ftraza) {
            fprintf(tj_ftraza, "%.3f\titer\t%u escribe V%u fnv=%016llx\n", (double)(t - tj_t0) / 1000.0, k, k & 1u,
                    (unsigned long long)(k & 1u ? fnv1 : fnv0));
            fflush(tj_ftraza);
        }
        if (tarjeta_escribir_atomico(ruta, k & 1u ? v1 : v0, len) != 0) {
            errores++;
            fprintf(stderr, "scon4-banco: TJ bucle: iteración %u: error de E/S (%s)\n", k, strerror(errno));
        }
        if (it_us) it_us[k - ini] = (uint32_t)(plat_us() - t);
        ctx->pant("\x1b[8;1H  iteración %u / %u (escrita V%u), errores %d   \n", k, tj_veces, k & 1u, errores);
        ctx->despierta();
    }
    gos_tarjeta_traza = NULL;
    p50_max(it_us, it_us ? tj_veces : 0, &p50, &max);
    SNP(rc_txt, sizeof rc_txt, "bucle acabado: %u escrituras, errores %d, %.1f s; por escritura (con pausas) p50 %.1f ms, máx %.1f ms; al final en el "
             "disco V%u\n", tj_veces, errores, (double)(plat_us() - t0) / 1e6, p50, max, (ini + tj_veces - 1) & 1u);
    ctx->pant("%s", rc_txt);
    fputs(rc_txt, stderr);
    if (tj_ftraza) fprintf(tj_ftraza, "# %s", rc_txt), fclose(tj_ftraza), tj_ftraza = NULL;
    free(it_us), free(v0), free(v1);
    return errores ? 1 : 0;
}

static int pieza_comprobar(const BancoCtx* ctx) {
    char rc_txt[700], nom[256] = "", linea[400];
    unsigned long long k0 = 0, k1 = 0;
    unsigned klen = 0;
    FILE* fc;
    Listado antes, despues;
    TarjetaCuentas c0 = *gos_tarjeta_cuentas();
    int rc, rota = 0, nf = -1;
    char motivo[300] = "";
    const char* version = "-";

    SNP(rc_txt, sizeof rc_txt, "%s.tarjeta.txt", ctx->base);
    tj_finfo = fopen(rc_txt, "w");
    if (tj_finfo) fprintf(tj_finfo, "# RKO — scon4-banco (T9.15) TJ comprobar: %s\n", tj_carpeta);
    antes = listar(tj_finfo, "antes de cargar");
    rc = gos_tarjeta_fijar(TARJETA_GCI, tj_carpeta); /* como al arrancar: recuperar_bak de cada .gci.bak y construir la imagen */
    if (rc != 0) {
        rota = 1;
        SNP(motivo, sizeof motivo, "la imagen no se construye (gos_tarjeta_fijar %d; mira el .log)", rc);
    } else {
        u32 len;
        u8* img = gos_tarjeta_imagen(0, &len);
        char err[160];
        TarjetaFichero fs[TARJETA_MAX_FICHEROS];
        nf = img ? tarjeta_listar(img, len, fs, err, sizeof err) : -1;
        if (nf < 0) rota = 1, SNP(motivo, sizeof motivo, "la imagen construida no se lista");
    }
    despues = listar(tj_finfo, "después de cargar");
    if (despues.sumas_mal) rota = 1, SNP(motivo + strlen(motivo), sizeof motivo - strlen(motivo), " %d partidas con la suma MAL;", despues.sumas_mal);
    if (despues.largos_mal) rota = 1, SNP(motivo + strlen(motivo), sizeof motivo - strlen(motivo), " %d .gci de largo imposible;", despues.largos_mal);
    ruta_conocidos(rc_txt, sizeof rc_txt);
    if ((fc = fopen(rc_txt, "r")) != NULL) {
        if (fgets(linea, sizeof linea, fc) && sscanf(linea, "%255[^\t]\t%llx\t%llx\t%u", nom, &k0, &k1, &klen) == 4) {
            char ruta[800];
            uint32_t len = 0;
            uint8_t* b;
            SNP(ruta, sizeof ruta, "%s/%s", tj_carpeta, nom);
            b = leer_fichero(ruta, &len);
            if (!b) {
                rota = 1, version = "FALTA";
                SNP(motivo + strlen(motivo), sizeof motivo - strlen(motivo), " %s no está;", nom);
            } else {
                unsigned long long h = (unsigned long long)tarjeta_fnv(b, len);
                version = h == k0 ? "V0" : h == k1 ? "V1" : "NINGUNA";
                if (h != k0 && h != k1) rota = 1, SNP(motivo + strlen(motivo), sizeof motivo - strlen(motivo), " %s no es V0 ni V1 (fnv=%016llx);", nom, h);
                free(b);
            }
        }
        fclose(fc);
    } else {
        SNP(linea, sizeof linea, "(sin %s: no se comparan versiones)", rc_txt);
        version = "sin conocidos";
    }
    SNP(rc_txt, sizeof rc_txt,
             "comprobar %s: TARJETA %s%s%s; fichero del bucle «%s»: %s; .bak recuperados al cargar %u; antes: %d .gci, %d .tmp, %d .bak; después: %d .gci, "
             "%d .tmp, %d .bak; imagen %d ficheros%s%s\n",
             tj_carpeta, rota ? "ROTA" : "BIEN", rota ? ": " : "", motivo, nom, version, gos_tarjeta_cuentas()->recuperados - c0.recuperados, antes.gci,
             antes.tmp, antes.bak, despues.gci, despues.tmp, despues.bak, nf, rc == 0 ? ", clave " : "", rc == 0 ? gos_tarjeta_clave() : "");
    ctx->pant("%s", rc_txt);
    fputs(rc_txt, stderr);
    if (tj_finfo) fputs(rc_txt, tj_finfo), fclose(tj_finfo), tj_finfo = NULL;
    {
        /* el registro acumulado de los cortes (una fila por lanzamiento): dónde se cortó lo anterior (la última línea y la última «iter» de
         * res/tj_<carpeta>.traza.tsv) y lo que hay ahora */
        char ult[300] = "-", iter[200] = "-", l2[400];
        FILE* ft;
        int vez = 1, nueva;
        ruta_tj(rc_txt, sizeof rc_txt, "traza.tsv");
        if ((ft = fopen(rc_txt, "r")) != NULL) {
            while (fgets(l2, sizeof l2, ft)) {
                size_t n = strlen(l2);
                while (n && (l2[n - 1] == '\n' || l2[n - 1] == '\r')) l2[--n] = 0;
                for (char* c = l2; *c; c++)
                    if (*c == '\t') *c = ' ';
                if (l2[0] == '#' || !l2[0]) continue;
                SNP(ult, sizeof ult, "%s", l2);
                if (strstr(l2, " iter ")) SNP(iter, sizeof iter, "%s", l2);
            }
            fclose(ft);
        }
        ruta_tj(rc_txt, sizeof rc_txt, "cortes.tsv");
        if ((ft = fopen(rc_txt, "r")) != NULL) {
            while (fgets(l2, sizeof l2, ft))
                if (l2[0] != '#') vez++;
            fclose(ft);
        }
        nueva = vez == 1;
        if ((ft = fopen(rc_txt, "a")) != NULL) {
            if (nueva)
                fprintf(ft, "# RKO — scon4-banco (T9.15) TJ comprobar: una fila por lanzamiento de «comprobar» de %s\n# vez\tveredicto\tversión\t"
                            "recuperados\tantes gci/tmp/bak\tdespués gci/tmp/bak\tfnv de los .gci\túltima línea de la traza anterior\túltima iter\tmotivo\n",
                        tj_carpeta);
            fprintf(ft, "%d\t%s\t%s\t%u\t%d/%d/%d\t%d/%d/%d\t%s\t%s\t%s\t%s\n", vez, rota ? "ROTA" : "BIEN", version,
                    gos_tarjeta_cuentas()->recuperados - c0.recuperados, antes.gci, antes.tmp, antes.bak, despues.gci, despues.tmp, despues.bak,
                    despues.fnvs[0] ? despues.fnvs : "-", ult, iter, motivo[0] ? motivo : "-");
            fclose(ft);
        }
        ctx->pant("registro de cortes: %s (fila %d)\n", rc_txt, vez);
    }
    gos_tarjeta_fijar(TARJETA_NO, NULL);
    return rota ? 1 : 0;
}

/* RKO (08/12/26 13:00) — T9.15 (B): modo=borrar (el hallazgo 1 de R en el aparato): carga la carpeta como al arrancar (recuperar_bak), con
 * «bak_viejo=1» deja al lado de cada .gci una copia X.gci.bak (lo que queda si el sceIoRemove del .bak falla o un corte tras tmp→ruta en esta
 * sesión) y BORRA todas las partidas de la imagen como CARDDelete (tarjeta_quitar + fin de operación → volcado: .deleted, y antes quitar_bak_viejo).
 * Esperado: sin .gci ni .bak después; un «comprobar» siguiente no las resucita (0 partidas). 0 bien, 1 si quedan .gci o .bak, 2 sin carpeta. */
static int pieza_borrar(const BancoCtx* ctx) {
    char ruta[800], err[160];
    TarjetaFichero fs[TARJETA_MAX_FICHEROS];
    TarjetaCuentas c0 = *gos_tarjeta_cuentas();
    Listado d;
    u32 len = 0;
    u8* img;
    int n, i, borrados = 0, copias = 0;

    SNP(ruta, sizeof ruta, "%s.tarjeta.txt", ctx->base);
    tj_finfo = fopen(ruta, "w");
    if (tj_finfo) fprintf(tj_finfo, "# RKO — scon4-banco (T9.15) TJ borrar: %s, opciones «%s»\n", tj_carpeta, ctx->arg);
    listar(tj_finfo, "antes de cargar");
    if (gos_tarjeta_fijar(TARJETA_GCI, tj_carpeta) != 0) {
        ctx->pant("TJ borrar: no se puede cargar %s (mira el .log)\n", tj_carpeta);
        if (tj_finfo) fclose(tj_finfo), tj_finfo = NULL;
        return 2;
    }
    listar(tj_finfo, "después de cargar");
    if (opcion_u(ctx->arg, "bak_viejo", 0)) {
        char** v;
        int k = nombres_carpeta(tj_carpeta, &v);
        for (i = 0; i < k; i++) {
            if (termina(v[i], ".gci")) {
                uint32_t l = 0;
                uint8_t* b;
                FILE* f;
                SNP(ruta, sizeof ruta, "%s/%s", tj_carpeta, v[i]);
                b = leer_fichero(ruta, &l);
                SNP(ruta, sizeof ruta, "%s/%s.bak", tj_carpeta, v[i]);
                f = b ? fopen(ruta, "wb") : NULL;
                if (f && fwrite(b, 1, l, f) == l) copias++;
                if (f) fclose(f);
                free(b);
            }
            free(v[i]);
        }
        if (k > 0) free(v);
        listar(tj_finfo, "con el .bak viejo al lado");
    }
    img = gos_tarjeta_imagen(0, &len);
    n = img ? tarjeta_listar(img, len, fs, err, sizeof err) : -1;
    for (i = 0; i < n; i++)
        if (tarjeta_quitar(img, len, fs[i].slot, err, sizeof err) == 0) borrados++;
    tarjeta_marcar_sucia(0);
    tarjeta_operacion_acabada(0); /* el volcado: lo de CARDDelete */
    d = listar(tj_finfo, "después de borrar");
    SNP(ruta, sizeof ruta, "TJ borrar %s: %d partidas en la imagen, %d borradas, %d .bak viejos puestos; errores de E/S %u; quedan .gci %d, .bak %d, "
                           ".tmp %d → %s\n", tj_carpeta, n, borrados, copias, gos_tarjeta_cuentas()->errores - c0.errores, d.gci, d.bak, d.tmp,
        d.gci || d.bak ? "MAL (quedan)" : "BIEN");
    ctx->pant("%s", ruta);
    fputs(ruta, stderr);
    if (tj_finfo) fputs(ruta, tj_finfo), fclose(tj_finfo), tj_finfo = NULL;
    gos_tarjeta_fijar(TARJETA_NO, NULL);
    return d.gci || d.bak ? 1 : 0;
}

/* el pase TJ con modo=bucle o modo=comprobar (banco.c: ejecutar_pieza) */
int banco_tarj(const BancoCtx* ctx) {
    if (leer_opciones(ctx->nombre, ctx->arg) != 0) {
        ctx->pant("TJ: «dir=» no vale (letras, cifras, _ y -)\n");
        return 2;
    }
    if (preparar_carpeta(ctx->pant) != 0) return 2;
    if (!strcmp(tj_modo, "bucle")) return pieza_bucle(ctx);
    if (!strcmp(tj_modo, "comprobar")) return pieza_comprobar(ctx);
    if (!strcmp(tj_modo, "borrar")) return pieza_borrar(ctx); /* RKO (08/12/26 13:01) — T9.15 (B) */
    ctx->pant("TJ: modo «%s» no es una pieza\n", tj_modo);
    return 2;
}
