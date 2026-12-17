/* RKO (12/12/26 06:16) — T10.7 (F10, red local por retardo; ADR 009): el protocolo de entradas. Contrato en port/include/red/red.h.
 * Paquetes UDP, little-endian explícito (los dos PC son x86-64, pero así no depende de ello):
 *   cabecera  «SCN4» · versión (2 desde T10.8) · tipo · 2 bytes de relleno
 *   HOLA     (1)  rol (0 crea, 1 se une) · retardo · veredicto · forzar · huella (HUELLA_BYTES)
 *   HOLA_OK  (2)  lo mismo, del que crea; veredicto 0 = se juega, 1 = no (las huellas no coinciden)
 *   ENT      (3)  necesito (u32: el primer frame que me falta de ti) · n (u32, 1-8) · hay_hash (u32) · frame del hash (u32) · hash (u64) ·
 *                 parar (u32, T10.9: 0, o el frame en el que paran los dos por una desincronía) · frame de la desincronía (u32) ·
 *                 n × {frame u32 · hay u32 · ranura[3] · fila[13]}
 *   ADIOS    (4)
 *   TJ       (5)  (RKO 12/12/26 07:51 — T10.8) modo · relleno 3 · len (u32) · fnv (u64) · n (u16) · relleno 2 · n × {trozo u32 · tipo u8 ·
 *                 (TROZO bytes si tipo 0; tipo 1 = todo 0x00, 2 = todo 0xFF)}
 *   TJ_ACK   (6)  primer trozo que falta (u32) · total (u32)
 * Redundancia: cada ENT lleva todas las entradas propias que el otro aún no ha confirmado (como mucho 8 por paquete; si hay más,
 * varios paquetes). Se reenvía cada 16 ms mientras se espera. Sin hilos: todo pasa dentro de red_fila, en la pila del host. */
#include "red/red.h"

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

#include <dirent.h>
#include <errno.h>
#include <sys/stat.h>
#include <sys/types.h>
#ifdef _WIN32
#include <direct.h>
#else
#include <unistd.h> /* rmdir (T10.9) */
#endif

#include "red/red_udp.h"

#define VERSION 4 /* T10.9: ENT lleva «parar»; RKO (12/12/26 18:17) — T10.11b: HOLA y HOLA_OK llevan el nombre del PC */
#define T_HOLA 1
#define T_HOLA_OK 2
#define T_ENT 3
#define T_ADIOS 4
#define T_TJ 5
#define T_TJ_ACK 6
#define ENT_CAB (CAB + 32)
#define HUELLA_BYTES (RED_CODIGO_MAX + 8 + 8 + 4 + RED_OPCIONES_MAX)
#define HOLA_BYTES (CAB + 4 + HUELLA_BYTES + RED_NOMBRE_MAX) /* T10.11b: + el nombre */
/* RKO (12/12/26 18:17) — T10.11b: la búsqueda en la LAN (red.h), con su cabecera propia y estable: «SC4B»/«SC4A», versión de la búsqueda (1)
 *   BUSCA    «SC4B» · 1 · 0 0 0                                                                                    (8 bytes)
 *   ANUNCIO  «SC4A» · 1 · VERSION del protocolo · retardo · 0 · id de la partida (8) · puerto (2) · 0 0 · nombre · huella
 *   SUELTA   «SC4S» · 1 · 0 0 0   el que crea, si su puerto está ocupado, a 127.0.0.1: la búsqueda de otra ventana de este PC lo tiene (se
 *            abre en el puerto de la partida para que la respuesta pase el cortafuegos); lo suelta y sigue en uno cualquiera (8 bytes) */
#define BUSCA_VER 1
#define BUSCA_BYTES 8
#define ANUNCIO_BYTES (8 + 8 + 4 + RED_NOMBRE_MAX + HUELLA_BYTES)
#define BUSCA_CADA_US 1000000u
#define BUSCA_OLVIDO_US 3500000u
#define BUSCA_MAX 16
#define TROZO 1024u
#define TJ_CAB (CAB + 20)
#define TJ_MAX 1400u      /* bytes por paquete de la tarjeta (sin fragmentar en una LAN) */
#define TJ_VENTANA 2048u  /* trozos por delante del primero que falta (los uniformes caben de 270 en 270 por paquete) */
#define CAB 8
#define POR_PAQUETE 8
#define ENTRADA_BYTES (4 + 4 + 3 * 4 + RED_PALABRAS * 4) /* 72 */
#define ANILLO 1024u                                       /* frames guardados (>> retardo + pérdidas) */
#define REENVIO_MS 16
#define ESPERA_FRAME_S 10
#define HASHES 64u /* T10.9: los últimos hashes propios (el otro va como mucho D frames por detrás o por delante) */

typedef struct Entrada {
    uint32_t frame;
    int valida; /* hay entrada guardada para `frame` */
    uint32_t hay;
    uint32_t ranura[3];
    uint32_t fila[RED_PALABRAS];
} Entrada;

static struct {
    RedOpciones o;
    RedUdp* u;
    RedDir otro;
    int activa;
    int iniciada;      /* ya pasó el primer frame lógico (f0) */
    int otro_fuera;    /* el otro se despidió: se gastan sus entradas ya recibidas y, cuando falte una, se termina */
    uint32_t f0;       /* primer frame lógico visto */
    uint32_t mi_ultimo; /* último frame (objetivo) con entrada propia */
    uint32_t su_necesita; /* el primer frame que el otro dice que le falta de mí */
    uint32_t mi_necesito; /* el primer frame que me falta de él (solo avanza; no se recalcula desde f0: el anillo da la vuelta) */
    /* T10.8 */
    uint8_t hola_ok[HOLA_BYTES]; /* el HOLA_OK enviado (el que crea lo repite si el otro vuelve a saludar) */
    int hola_ok_n;
    uint32_t tj_total;           /* el que se une: trozos de la tarjeta (para contestar a un TJ repetido) */
    /* T10.9: los hashes del estado. Los míos, en un anillo (el frame y el valor); del otro, el último que ha llegado */
    struct {
        uint32_t frame;
        int hay, comparado;
        uint64_t h;
    } mis_hashes[HASHES], sus_hashes[HASHES];
    uint32_t frame_actual, prueba_frame;     /* el frame de red_fila en curso; SCON4_RED_PRUEBA_DESINC_FRAME */
    uint32_t mi_hash_frame; /* el último mío (va en cada ENT) */
    uint64_t mi_hash;
    int mi_hash_hay;
    uint32_t parar, desinc_frame;            /* el frame en el que se para (0 = no) y el primero con hashes distintos */
    int desinc;                              /* hubo desincronía: no se borra nada al salir */
    char carpeta[1100], grabacion[1200];     /* la carpeta de esta partida y la grabación de la carpeta («» si es del usuario) */
    char grabacion_ajena[1024];              /* la del usuario (SCON4_PAD_RECORD o --grabar), para info.txt */
    char iso[1024];                          /* la ruta de la ISO (info.txt) */
    RedHuella yo, el;
    uint8_t* tj_img;                         /* la tarjeta con la que empieza la partida (copia; NULL sin tarjeta) */
    uint32_t tj_len;
    int tj_modo;
    uint64_t comparaciones, distintos, us_hash, hashes; /* estadística */
    uint32_t us_hash_max;
    Entrada mia[ANILLO], suya[ANILLO];
    /* estadística */
    uint64_t frames, esperas, us_espera, paquetes_env, paquetes_rec, reenvios;
    uint32_t us_max;
    /* RKO (12/12/26 12:51) — T10.10: los mensajes (red_mensajes: la pantalla de aviso del menú) y el gancho de la espera */
    char mensajes[4096];
    uint32_t mensajes_n;
    uint64_t prox_gancho;
    /* RKO (12/12/26 18:17) — T10.11b: los nombres (el mío, del sistema o de --red-nombre; el del otro, del saludo) y el id de esta partida (anuncio) */
    char mi_nombre[RED_NOMBRE_MAX], su_nombre[RED_NOMBRE_MAX];
    uint64_t id_partida;
} R;

#ifdef _WIN32
static uint64_t ahora_us(void) {
    LARGE_INTEGER f, c; /* sin static: así estado_host no ve una variable más solo en Windows */
    QueryPerformanceFrequency(&f);
    QueryPerformanceCounter(&c);
    return (uint64_t)(c.QuadPart / f.QuadPart) * 1000000u + (uint64_t)(c.QuadPart % f.QuadPart) * 1000000u / (uint64_t)f.QuadPart;
}
#else
static uint64_t ahora_us(void) {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return (uint64_t)t.tv_sec * 1000000u + (uint64_t)t.tv_nsec / 1000u;
}
#endif

/* RKO (12/12/26 12:51) — T10.10: cada mensaje de la red, a stderr («scon4: red: …», como siempre) y a R.mensajes (sin el prefijo; si no cabe, fuera los más viejos).
 * Devuelve lo que fprintf, para los «return decir(…), -1» de siempre. */
static int decir(const char* fmt, ...) {
    char t[1200];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(t, sizeof t, fmt, ap);
    va_end(ap);
    const int r = fprintf(stderr, "scon4: red: %s", t);
    size_t n = strlen(t);
    if (n >= sizeof R.mensajes) n = sizeof R.mensajes - 1;
    if (R.mensajes_n + n >= sizeof R.mensajes) { /* fuera las líneas más viejas, enteras */
        size_t quita = R.mensajes_n + n + 1 - sizeof R.mensajes;
        while (quita < R.mensajes_n && R.mensajes[quita - 1] != '\n') quita++;
        if (quita > R.mensajes_n) quita = R.mensajes_n;
        memmove(R.mensajes, R.mensajes + quita, R.mensajes_n - quita);
        R.mensajes_n -= (uint32_t)quita;
    }
    memcpy(R.mensajes + R.mensajes_n, t, n);
    R.mensajes_n += (uint32_t)n;
    R.mensajes[R.mensajes_n] = 0;
    return r;
}

const char* red_mensajes(void) { return R.mensajes; }

/* RKO (12/12/26 12:51) — T10.10: el gancho de la espera (RedOpciones.esperando), como mucho cada 100 ms. 1 = el usuario ha cancelado (ya dicho) */
static int gancho(int fase) {
    const uint64_t t = ahora_us();
    if (!R.o.esperando || t < R.prox_gancho) return 0;
    R.prox_gancho = t + 100000u;
    if (!R.o.esperando(fase)) return 0;
    decir("cancelado por el usuario\n");
    return 1;
}

static void pon32(uint8_t* p, uint32_t v) { p[0] = (uint8_t)v, p[1] = (uint8_t)(v >> 8), p[2] = (uint8_t)(v >> 16), p[3] = (uint8_t)(v >> 24); }
static uint32_t lee32(const uint8_t* p) { return p[0] | (uint32_t)p[1] << 8 | (uint32_t)p[2] << 16 | (uint32_t)p[3] << 24; }
static void pon64(uint8_t* p, uint64_t v) { pon32(p, (uint32_t)v), pon32(p + 4, (uint32_t)(v >> 32)); }
static uint64_t lee64(const uint8_t* p) { return lee32(p) | (uint64_t)lee32(p + 4) << 32; }

static void cabecera(uint8_t* b, int tipo) {
    memcpy(b, "SCN4", 4);
    b[4] = VERSION, b[5] = (uint8_t)tipo, b[6] = b[7] = 0;
}
static int cabecera_ok(const uint8_t* b, int n) { return n >= CAB && memcmp(b, "SCN4", 4) == 0 && b[4] == VERSION; }

/* ------------------------------------------------------------------------------------------------------------- opciones ---- */
static int numero(const char* s, long min, long max, long* v) {
    char* e;
    long x = strtol(s, &e, 10);
    if (!*s || *e || x < min || x > max) return -1;
    *v = x;
    return 0;
}

static int poner_unirse(RedOpciones* o, const char* s) {
    static char host[256];
    const char* dos = strrchr(s, ':');
    long p = RED_PUERTO_DEFECTO;
    size_t n = dos ? (size_t)(dos - s) : strlen(s);
    if (n == 0 || n >= sizeof host) return -1;
    if (dos && numero(dos + 1, 1, 65535, &p) < 0) return -1;
    memcpy(host, s, n), host[n] = 0;
    o->crear = 0, o->host = host, o->puerto = (uint16_t)p;
    return 0;
}

int red_opciones(int* argc, char** argv, RedOpciones* o) {
    static char nombre[RED_NOMBRE_MAX]; /* T10.11b: --red-nombre / SCON4_RED_NOMBRE */
    int pedida = 0;
    long v;
    const char* e;
    memset(o, 0, sizeof *o);
    o->puerto = RED_PUERTO_DEFECTO, o->retardo = 2, o->espera_s = 120, o->comprobar = RED_COMPROBAR_DEFECTO;
    if ((e = getenv("SCON4_RED_CREAR")) && *e) {
        if (numero(e, 1, 65535, &v) < 0) return fprintf(stderr, "scon4: SCON4_RED_CREAR=%s: un puerto (1-65535)\n", e), -1;
        o->crear = 1, o->puerto = (uint16_t)v, pedida = 1;
    }
    if ((e = getenv("SCON4_RED_UNIRSE")) && *e) {
        if (poner_unirse(o, e) < 0) return fprintf(stderr, "scon4: SCON4_RED_UNIRSE=%s: HOST o HOST:PUERTO\n", e), -1;
        pedida = 1;
    }
    if ((e = getenv("SCON4_RED_RETARDO")) && *e) {
        if (numero(e, 0, 15, &v) < 0) return fprintf(stderr, "scon4: SCON4_RED_RETARDO=%s: de 0 a 15 frames\n", e), -1;
        o->retardo = (int)v;
    }
    if ((e = getenv("SCON4_RED_COMPROBAR")) && *e) { /* T10.9 */
        if (numero(e, 0, 3600, &v) < 0) return fprintf(stderr, "scon4: SCON4_RED_COMPROBAR=%s: cada cuántos frames (0-3600; 0 = solo el primero)\n", e), -1;
        o->comprobar = (int)v;
    }
    if ((e = getenv("SCON4_RED_NOMBRE")) && *e) snprintf(nombre, sizeof nombre, "%s", e), o->nombre = nombre; /* RKO (12/12/26 18:17) — T10.11b */
    if ((e = getenv("SCON4_RED_ORIGEN")) && *e) {
        if (numero(e, 1, 4, &v) < 0) return fprintf(stderr, "scon4: SCON4_RED_ORIGEN=%s: el puerto local, de 1 a 4\n", e), -1;
        o->origen = (int)v - 1;
    }
    for (int i = 1; i < *argc; i++) {
        int quita = 0;
        const char* a = argv[i];
        const char* sig = i + 1 < *argc ? argv[i + 1] : NULL;
        if (strcmp(a, "--red-crear") == 0) {
            o->crear = 1, pedida = 1, quita = 1;
            if (sig && numero(sig, 1, 65535, &v) == 0) o->puerto = (uint16_t)v, quita = 2;
        } else if (strcmp(a, "--red-unirse") == 0) {
            if (!sig || poner_unirse(o, sig) < 0) return fprintf(stderr, "scon4: --red-unirse HOST o HOST:PUERTO\n"), -1;
            pedida = 1, quita = 2;
        } else if (strcmp(a, "--red-retardo") == 0) {
            if (!sig || numero(sig, 0, 15, &v) < 0) return fprintf(stderr, "scon4: --red-retardo N (de 0 a 15 frames)\n"), -1;
            o->retardo = (int)v, quita = 2;
        } else if (strcmp(a, "--red-comprobar") == 0) { /* T10.9 */
            if (!sig || numero(sig, 0, 3600, &v) < 0) return fprintf(stderr, "scon4: --red-comprobar N (cada cuántos frames, 0-3600; 0 = solo el primero)\n"), -1;
            o->comprobar = (int)v, quita = 2;
        } else if (strcmp(a, "--red-forzar") == 0) {
            o->forzar = 1, quita = 1;
        } else if (strcmp(a, "--red-menu") == 0) { /* T10.10: la puso el menú al relanzar (core/red_menu.c) */
            o->menu = 1, quita = 1;
        } else if (strcmp(a, "--red-nombre") == 0) { /* RKO (12/12/26 18:17) — T10.11b */
            if (!sig || !*sig) return fprintf(stderr, "scon4: --red-nombre NOMBRE (el de este PC para el otro jugador)\n"), -1;
            snprintf(nombre, sizeof nombre, "%s", sig), o->nombre = nombre, quita = 2;
        } else if (strcmp(a, "--red-origen") == 0) {
            if (!sig || numero(sig, 1, 4, &v) < 0) return fprintf(stderr, "scon4: --red-origen K (el puerto local, de 1 a 4)\n"), -1;
            o->origen = (int)v - 1, quita = 2;
        }
        if (quita) {
            memmove(&argv[i], &argv[i + quita], (size_t)(*argc - i - quita + 1) * sizeof(*argv));
            *argc -= quita, i--;
        }
    }
    if ((e = getenv("SCON4_RED_SILENCIO")) && *e && strcmp(e, "0") != 0) o->silencio = 1;
    if ((e = getenv("SCON4_RED_FORZAR")) && *e && strcmp(e, "0") != 0) o->forzar = 1;
    return pedida;
}

/* --------------------------------------------------------------------------------------------------------------- saludo ---- */
/* SCON4_RED_PERDIDA=P (0-90): tira el P % de los paquetes de entradas (y de la tarjeta) al enviarlos (solo pruebas: la redundancia y el reenvío) */
static int perdida(void) {
    static int p = -1;
    static uint32_t x = 2463534242u;
    if (p < 0) {
        const char* e = getenv("SCON4_RED_PERDIDA");
        p = e ? atoi(e) : 0;
        if (p < 0) p = 0;
        if (p > 90) p = 90;
    }
    if (!p) return 0;
    x ^= x << 13, x ^= x >> 17, x ^= x << 5;
    return (int)(x % 100u) < p;
}

static void enviar(const uint8_t* b, size_t n) {
    if ((b[5] == T_ENT || b[5] == T_TJ || b[5] == T_TJ_ACK) && perdida()) { /* T10.8: también la tarjeta */
        R.paquetes_env++;
        return;
    }
    if (red_udp_enviar(R.u, &R.otro, b, n) < 0) decir("%s\n", red_udp_error());
    R.paquetes_env++;
}

/* ------------------------------------------------------------------------------------------------- huella (T10.8) ---- */
static uint64_t fnv64(uint64_t h, const uint8_t* p, size_t n) {
    for (size_t i = 0; i < n; i++) h = (h ^ p[i]) * 1099511628211ull;
    return h;
}
#define FNV0 1469598103934665603ull

static void ruta_huellas(char* out, size_t n) {
    const char* e = getenv("SCON4_RED_HUELLAS");
    out[0] = 0;
    if (e && *e) {
        if (strcmp(e, "0") != 0) snprintf(out, n, "%s", e);
        return;
    }
#ifdef _WIN32
    if ((e = getenv("APPDATA")) && *e) {
        char d[1024];
        snprintf(d, sizeof d, "%s\\scon4", e);
        _mkdir(d);
        snprintf(out, n, "%s\\huellas_iso.tsv", d);
    }
#else
    char d[1024];
    if ((e = getenv("XDG_DATA_HOME")) && *e) snprintf(d, sizeof d, "%s/scon4", e);
    else if ((e = getenv("HOME")) && *e) snprintf(d, sizeof d, "%s/.local/share/scon4", e);
    else return;
    mkdir(d, 0777); /* si ya está, nada; si no se puede, la caché no se escribe */
    snprintf(out, n, "%s/huellas_iso.tsv", d);
#endif
}

int red_huella_iso(const char* ruta, uint64_t* hash, uint64_t* tam) {
    char cache[1100], linea[2300];
#ifdef _WIN32
    struct _stati64 st;
    if (_stati64(ruta, &st) != 0) return decir("no se puede leer la ISO «%s»\n", ruta), -1;
#else
    struct stat st;
    if (stat(ruta, &st) != 0) return decir("no se puede leer la ISO «%s»\n", ruta), -1;
#endif
    const unsigned long long t = (unsigned long long)st.st_size, m = (unsigned long long)st.st_mtime;
    ruta_huellas(cache, sizeof cache);
    if (cache[0]) { /* «ruta \t tamaño \t fecha \t hash»; la última línea que case manda */
        FILE* f = fopen(cache, "r");
        int ok = 0;
        while (f && fgets(linea, sizeof linea, f)) {
            char* t1 = strchr(linea, '\t');
            unsigned long long ct, cm, ch;
            if (!t1) continue;
            *t1 = 0;
            if (strcmp(linea, ruta) == 0 && sscanf(t1 + 1, "%llu\t%llu\t%llx", &ct, &cm, &ch) == 3 && ct == t && cm == m) *hash = ch, ok = 1;
        }
        if (f) fclose(f);
        if (ok) return *tam = t, 0;
    }
    FILE* f = fopen(ruta, "rb");
    if (!f) return decir("no se puede abrir la ISO «%s»\n", ruta), -1;
    uint8_t* b = malloc(1u << 20); /* sin static: es solo del arranque (y estado_host no tiene que verlo) */
    if (!b) return fclose(f), decir("sin memoria\n"), -1;
    uint64_t h = FNV0, total = 0;
    size_t n;
    uint64_t t0 = ahora_us();
    while ((n = fread(b, 1, 1u << 20, f)) > 0) {
        size_t w = n / 8;
        for (size_t i = 0; i < w; i++) {
            uint64_t x;
            memcpy(&x, b + 8 * i, 8);
            h = (h ^ x) * 1099511628211ull;
        }
        h = fnv64(h, b + 8 * w, n - 8 * w);
        total += n;
    }
    fclose(f);
    free(b);
    if (total != t) return decir("la ISO «%s» se ha leído a medias\n", ruta), -1;
    *hash = h, *tam = t;
    decir("huella de la ISO calculada en %.1f s%s\n", (ahora_us() - t0) / 1e6, cache[0] ? " (se guarda)" : "");
    if (cache[0] && (f = fopen(cache, "a")) != NULL) {
        fprintf(f, "%s\t%llu\t%llu\t%016llx\n", ruta, t, m, (unsigned long long)h);
        fclose(f);
    }
    return 0;
}

static const char* const OPC_SIMULACION[] = {"SCON4_O1", "SCON4_O2", "SCON4_O4", "SCON4_O7", "SCON4_MUSYX", "SCON4_MUSYX_AUX", "SCON4_UNIMPL"};

void red_huella_opciones(char* out, size_t n) {
    size_t k = 0;
    out[0] = 0;
    for (size_t i = 0; i < sizeof OPC_SIMULACION / sizeof *OPC_SIMULACION && k < n; i++) {
        const char* v = getenv(OPC_SIMULACION[i]);
        int w = snprintf(out + k, n - k, "%s%s=%s", i ? ";" : "", OPC_SIMULACION[i], v ? v : "");
        if (w < 0) break;
        k += (size_t)w;
    }
}

static void huella_pon(uint8_t* p, const RedHuella* h) {
    memset(p, 0, HUELLA_BYTES);
    memcpy(p, h->codigo, strnlen(h->codigo, RED_CODIGO_MAX - 1));
    p += RED_CODIGO_MAX;
    pon64(p, h->iso_hash), pon64(p + 8, h->iso_tam);
    p[16] = h->sonido, p[17] = h->videos;
    memcpy(p + 20, h->opciones, strnlen(h->opciones, RED_OPCIONES_MAX - 1));
}

static void huella_lee(const uint8_t* p, RedHuella* h) {
    memset(h, 0, sizeof *h);
    memcpy(h->codigo, p, RED_CODIGO_MAX - 1);
    p += RED_CODIGO_MAX;
    h->iso_hash = lee64(p), h->iso_tam = lee64(p + 8);
    h->sonido = p[16], h->videos = p[17];
    memcpy(h->opciones, p + 20, RED_OPCIONES_MAX - 1);
}

/* compara la huella de este PC (yo) con la del otro: 0 = se juega; 1 = no. Escribe las diferencias en stderr. */
static int huella_comparar(const RedHuella* yo, const RedHuella* otro, int forzar) {
    int mal = 0;
    const int desconocido = strcmp(yo->codigo, "desconocido") == 0 || strcmp(otro->codigo, "desconocido") == 0;
    const int sucio = strstr(yo->codigo, "sucio") != NULL || strstr(otro->codigo, "sucio") != NULL;
    if (strcmp(yo->codigo, otro->codigo) != 0 || desconocido || sucio) {
        decir("%s el código: este PC «%s», el otro «%s»%s\n", forzar ? "AVISO, se juega con --red-forzar aunque no casa" : "NO CASA",
                yo->codigo, otro->codigo,
                desconocido ? " (una huella «desconocido» nunca casa: falta git al compilar)"
                : sucio     ? " (con cambios sin commit no se sabe si es el mismo código)"
                            : " (los dos tienen que compilar el mismo port/)");
        if (!forzar) mal = 1;
    }
    if (yo->iso_hash != otro->iso_hash || yo->iso_tam != otro->iso_tam) {
        decir("NO CASA la ISO: este PC %016llx (%llu bytes), el otro %016llx (%llu bytes); los dos tienen que usar la misma "
                        "(SCON4 2.1.0 o el mismo G4NJDA)\n",
                (unsigned long long)yo->iso_hash, (unsigned long long)yo->iso_tam, (unsigned long long)otro->iso_hash,
                (unsigned long long)otro->iso_tam);
        mal = 1;
    }
    if (yo->sonido != otro->sonido || yo->videos != otro->videos) {
        decir("NO CASAN el sonido o los vídeos: este PC sonido=%d vídeos=%d, el otro sonido=%d vídeos=%d\n", yo->sonido,
                yo->videos, otro->sonido, otro->videos);
        mal = 1;
    }
    if (strcmp(yo->opciones, otro->opciones) != 0) {
        decir("NO CASAN las opciones que cambian la partida: este PC «%s», el otro «%s»\n", yo->opciones, otro->opciones);
        mal = 1;
    }
    return mal;
}

/* RKO (12/12/26 18:17) — T10.11b (red.h): lo mismo que huella_comparar, sin mensajes y por partes */
unsigned red_huella_casa(const RedHuella* yo, const RedHuella* otro, int forzar) {
    unsigned c = 0;
    const int desconocido = strcmp(yo->codigo, "desconocido") == 0 || strcmp(otro->codigo, "desconocido") == 0;
    const int sucio = strstr(yo->codigo, "sucio") != NULL || strstr(otro->codigo, "sucio") != NULL;
    if (!forzar && (strcmp(yo->codigo, otro->codigo) != 0 || desconocido || sucio)) c |= RED_CASA_CODIGO;
    if (yo->iso_hash != otro->iso_hash || yo->iso_tam != otro->iso_tam) c |= RED_CASA_ISO;
    if (yo->sonido != otro->sonido || yo->videos != otro->videos || strcmp(yo->opciones, otro->opciones) != 0) c |= RED_CASA_OPCIONES;
    return c;
}

/* --------------------------------------------------------------------------------------------------------------- saludo ---- */
static void hola(uint8_t* b, int tipo, int rol, int veredicto, const RedHuella* h) {
    cabecera(b, tipo);
    b[8] = (uint8_t)rol, b[9] = (uint8_t)R.o.retardo, b[10] = (uint8_t)veredicto, b[11] = (uint8_t)R.o.forzar;
    huella_pon(b + 12, h);
    memset(b + 12 + HUELLA_BYTES, 0, RED_NOMBRE_MAX); /* T10.11b */
    memcpy(b + 12 + HUELLA_BYTES, R.mi_nombre, strnlen(R.mi_nombre, RED_NOMBRE_MAX - 1));
}

/* RKO (12/12/26 18:17) — T10.11b: el nombre del otro, del saludo */
static void su_nombre(const uint8_t* b) {
    memcpy(R.su_nombre, b + 12 + HUELLA_BYTES, RED_NOMBRE_MAX - 1);
    R.su_nombre[RED_NOMBRE_MAX - 1] = 0;
    if (!R.su_nombre[0]) snprintf(R.su_nombre, sizeof R.su_nombre, "?");
}

/* RKO (12/12/26 18:17) — T10.11b: el anuncio de esta partida, para quien la busca (solo el que crea, mientras espera) */
static void anunciar(const RedDir* a, const RedHuella* yo) {
    uint8_t b[ANUNCIO_BYTES];
    memset(b, 0, sizeof b);
    memcpy(b, "SC4A", 4);
    b[4] = BUSCA_VER, b[5] = VERSION, b[6] = (uint8_t)R.o.retardo;
    pon64(b + 8, R.id_partida);
    const uint16_t p = red_udp_puerto(R.u);
    b[16] = (uint8_t)p, b[17] = (uint8_t)(p >> 8);
    memcpy(b + 20, R.mi_nombre, strnlen(R.mi_nombre, RED_NOMBRE_MAX - 1));
    huella_pon(b + 20 + RED_NOMBRE_MAX, yo);
    if (red_udp_enviar(R.u, a, b, sizeof b) < 0) decir("%s\n", red_udp_error());
}
static int es_busca(const uint8_t* b, int n) { return n >= BUSCA_BYTES && memcmp(b, "SC4B", 4) == 0 && b[4] == BUSCA_VER; }

/* RKO (12/12/26 18:28) — T10.11b: el puerto de la partida, ocupado: ¿es la búsqueda de otra ventana de este PC? SUELTA a 127.0.0.1 y otra vez,
 * durante 2 s como mucho (la búsqueda lo atiende en cada vuelta del menú, ~16 ms). NULL si sigue ocupado (red_udp_error: el último bind) */
static RedUdp* abrir_cediendo(uint16_t puerto) {
    RedUdp* t = red_udp_abrir(0);
    if (!t) return NULL;
    const uint8_t q[BUSCA_BYTES] = {'S', 'C', '4', 'S', BUSCA_VER, 0, 0, 0};
    const RedDir local = {0x7F000001u, puerto};
    const uint64_t fin = ahora_us() + 2000000u;
    uint64_t prox = 0;
    RedUdp* u = NULL;
    uint8_t b[64];
    while (!u && ahora_us() < fin) {
        if (ahora_us() >= prox) (void)red_udp_enviar(t, &local, q, sizeof q), prox = ahora_us() + 200000u;
        (void)red_udp_recibir(t, b, sizeof b, 30, NULL); /* (como pausa: aquí no llega nada) */
        u = red_udp_abrir(puerto);
    }
    red_udp_cerrar(t);
    if (u && !R.o.silencio) decir("el puerto %u lo tenía la búsqueda de partidas de otra ventana de este PC: lo ha soltado\n", puerto);
    return u;
}

static void adios(void) {
    uint8_t b[CAB];
    cabecera(b, T_ADIOS);
    for (int i = 0; i < 3; i++) enviar(b, sizeof b);
}

int red_iniciar(const RedOpciones* o, const RedHuella* hu) {
    char txt[32];
    uint8_t b[1500];
    uint64_t fin;
    RedHuella yo = *hu, otro;
    const char* pc = getenv("SCON4_RED_PRUEBA_CODIGO");
    if (pc && *pc) snprintf(yo.codigo, sizeof yo.codigo, "%s", pc);
    R.o = *o;
    if (red_udp_iniciar() < 0) return decir("%s\n", red_udp_error()), -1;
    /* T10.11b: el nombre (el de --red-nombre o el del sistema) y un id para el anuncio (distinto en cada partida: reloj y dirección de la pila) */
    if (o->nombre && *o->nombre) snprintf(R.mi_nombre, sizeof R.mi_nombre, "%s", o->nombre);
    else if (red_udp_nombre(R.mi_nombre, sizeof R.mi_nombre) != 0) snprintf(R.mi_nombre, sizeof R.mi_nombre, "?");
    R.id_partida = (ahora_us() * 0x9E3779B97F4A7C15ull) ^ (uint64_t)time(NULL) ^ ((uint64_t)(uintptr_t)&yo << 16);
    R.u = red_udp_abrir(o->crear ? o->puerto : 0);
    if (!R.u && o->crear) R.u = abrir_cediendo(o->puerto); /* T10.11b */
    if (!R.u) return decir("no se puede abrir el puerto %u: %s\n", o->crear ? o->puerto : 0, red_udp_error()), -1;
    atexit(red_terminar);
    fin = ahora_us() + (uint64_t)o->espera_s * 1000000u;
    if (o->crear) {
        if (!o->silencio)
            decir("partida creada en el puerto UDP %u, retardo %d; esperando al otro jugador (%d s)…\n",
                    red_udp_puerto(R.u), o->retardo, o->espera_s);
        for (;;) {
            RedDir de;
            int n = red_udp_recibir(R.u, b, sizeof b, 100, &de); /* T10.10: 100 ms (antes 200): el gancho de la espera */
            if (n < 0) return decir("%s\n", red_udp_error()), -1;
            if (gancho(0)) return RED_CANCELADA;
            if (n > 0 && es_busca(b, n)) { /* T10.11b: alguien busca partidas: esta */
                anunciar(&de, &yo);
                continue;
            }
            if (n > 0 && !cabecera_ok(b, n)) {
                decir("paquete ajeno o de otra versión del protocolo (¿el otro tiene otro scon4-core?) de %s: ignorado\n",
                        red_dir_texto(&de, txt, sizeof txt));
            } else if (n >= HOLA_BYTES && b[5] == T_HOLA && b[8] == 1) {
                R.otro = de;
                huella_lee(b + 12, &otro);
                su_nombre(b); /* T10.11b */
                R.yo = yo, R.el = otro; /* T10.9: para info.txt */
                const int mal = huella_comparar(&yo, &otro, o->forzar);
                hola(R.hola_ok, T_HOLA_OK, 0, mal, &yo);
                R.hola_ok_n = HOLA_BYTES;
                for (int i = 0; i < (mal ? 3 : 1); i++) enviar(R.hola_ok, HOLA_BYTES);
                if (mal) return decir("no se juega: las dos partidas no serían la misma (arriba, qué no casa)\n"), 2;
                break;
            }
            if (ahora_us() > fin) return decir("nadie se ha unido en %d s\n", o->espera_s), -1;
        }
    } else {
        if (red_udp_resolver(o->host, o->puerto, &R.otro) < 0) return decir("%s\n", red_udp_error()), -1;
        if (!o->silencio) decir("uniéndose a %s…\n", red_dir_texto(&R.otro, txt, sizeof txt));
        uint64_t prox = 0;
        uint8_t mio[HOLA_BYTES];
        hola(mio, T_HOLA, 1, 0, &yo);
        for (;;) {
            if (ahora_us() >= prox) enviar(mio, sizeof mio), prox = ahora_us() + 100000u;
            RedDir de;
            int n = red_udp_recibir(R.u, b, sizeof b, 50, &de);
            if (n < 0) return decir("%s\n", red_udp_error()), -1;
            if (gancho(1)) return RED_CANCELADA; /* T10.10 */
            if (n > 0 && de.ip == R.otro.ip && de.puerto == R.otro.puerto && !cabecera_ok(b, n))
                return decir("el otro PC habla otra versión del protocolo (¿otro scon4-core?)\n"), 2;
            if (n >= HOLA_BYTES && cabecera_ok(b, n) && b[5] == T_HOLA_OK && de.ip == R.otro.ip && de.puerto == R.otro.puerto) {
                R.o.retardo = b[9]; /* manda el del que crea (b[8] es el rol) */
                huella_lee(b + 12, &otro);
                su_nombre(b); /* T10.11b */
                R.yo = yo, R.el = otro; /* T10.9: para info.txt */
                const int mal = huella_comparar(&yo, &otro, o->forzar);
                if (b[10] || mal) {
                    if (!mal) decir("el que crea la partida no quiere jugar con este PC (en su consola dice por qué)\n");
                    if (mal && !b[10]) adios(); /* él sí quería: que no se quede esperando la tarjeta */
                    return decir("no se juega: las dos partidas no serían la misma\n"), 2;
                }
                break;
            }
            if (ahora_us() > fin) return decir("sin respuesta de %s en %d s\n", txt, o->espera_s), -1;
        }
    }
    if (!o->silencio)
        decir("conectados con «%s» en %s (%s), retardo %d frames; este PC («%s») aporta su puerto %d como puerto %d; huellas "
                        "comprobadas (código %s)\n",
                R.su_nombre, red_dir_texto(&R.otro, txt, sizeof txt), o->crear ? "se ha unido" : "crea la partida", R.o.retardo, R.mi_nombre,
                o->origen + 1,
                o->crear ? 1 : 2, yo.codigo);
    R.activa = 1;
    return 0;
}

/* ------------------------------------------------------------------------------------------------------- tarjeta (T10.8) ---- */
static int trozo_tipo(const uint8_t* p, uint32_t n) { /* 0 datos, 1 todo 0x00, 2 todo 0xFF */
    int t = p[0] == 0x00 ? 1 : p[0] == 0xFF ? 2 : 0;
    for (uint32_t i = 1; t && i < n; i++)
        if (p[i] != p[0]) t = 0;
    return t;
}

/* T10.9: la tarjeta con la que empieza la partida, para el volcado de una desincronía (la del juego cambia al guardar) */
static void guardar_tarjeta(int modo, const uint8_t* img, uint32_t len) {
    R.tj_modo = modo, R.tj_len = 0;
    if (img && len && (R.tj_img = malloc(len)) != NULL) memcpy(R.tj_img, img, len), R.tj_len = len;
}

int red_tarjeta_enviar(int modo, const uint8_t* img, uint32_t len) {
    uint8_t b[1500];
    const uint32_t total = (len + TROZO - 1) / TROZO;
    const uint64_t fnv = img ? fnv64(FNV0, img, len) : 0;
    uint32_t base = 0, envios = 0;
    int confirmado = 0;
    uint64_t t0 = ahora_us(), fin = t0 + (uint64_t)R.o.espera_s * 1000000u;
    guardar_tarjeta(modo, img, len);
    while (!confirmado) {
        if (gancho(2)) return adios(), RED_CANCELADA; /* T10.10: el otro lo ve como «se ha ido» */
        /* una ventana desde el primero que le falta */
        uint32_t k = base;
        const uint32_t tope = base + TJ_VENTANA < total ? base + TJ_VENTANA : total;
        do {
            uint8_t* p = b + TJ_CAB;
            uint32_t n = 0;
            cabecera(b, T_TJ);
            b[8] = (uint8_t)modo, b[9] = b[10] = b[11] = 0;
            pon32(b + 12, len), pon64(b + 16, fnv);
            for (; k < tope; k++) {
                const uint32_t tn = len - k * TROZO < TROZO ? len - k * TROZO : TROZO;
                const int t = trozo_tipo(img + (size_t)k * TROZO, tn);
                const uint32_t sz = 5 + (t ? 0 : tn);
                if ((uint32_t)(p - b) + sz > TJ_MAX) break;
                pon32(p, k), p[4] = (uint8_t)t;
                if (!t) memcpy(p + 5, img + (size_t)k * TROZO, tn);
                p += sz, n++;
            }
            b[24] = (uint8_t)n, b[25] = (uint8_t)(n >> 8), b[26] = b[27] = 0;
            enviar(b, (size_t)(p - b));
            envios++;
        } while (k < tope);
        /* las confirmaciones */
        uint64_t hasta = ahora_us() + 20000u;
        for (;;) {
            RedDir de;
            int n = red_udp_recibir(R.u, b, sizeof b, 5, &de);
            if (n > 0 && cabecera_ok(b, n) && de.ip == R.otro.ip && de.puerto == R.otro.puerto) {
                R.paquetes_rec++;
                if (b[5] == T_ADIOS) return decir("el otro jugador se ha ido mientras recibía la tarjeta\n"), -1;
                if (b[5] == T_HOLA && R.hola_ok_n) enviar(R.hola_ok, (size_t)R.hola_ok_n);
                if (b[5] == T_ENT) confirmado = 1; /* ya está jugando: la tiene (sus entradas se repiten solas) */
                if (b[5] == T_TJ_ACK && n >= CAB + 8 && lee32(b + 12) == total) {
                    const uint32_t a = lee32(b + 8);
                    if (a == total) confirmado = 1;
                    if (a > base) {
                        base = a;
                        break; /* ha avanzado: la ventana siguiente ya, sin esperar los 20 ms */
                    }
                }
            }
            if (confirmado || ahora_us() >= hasta) break;
        }
        if (!confirmado && ahora_us() > fin) return decir("la tarjeta no ha llegado en %d s\n", R.o.espera_s), -1;
    }
    if (!R.o.silencio)
        decir("tarjeta enviada (%u bytes en %u paquetes, %.1f s)\n", len, envios, (ahora_us() - t0) / 1e6);
    return 0;
}

static void tj_ack(uint32_t primero, uint32_t total) {
    uint8_t b[CAB + 8];
    cabecera(b, T_TJ_ACK);
    pon32(b + 8, primero), pon32(b + 12, total);
    enviar(b, sizeof b);
}

int red_tarjeta_recibir(int* modo, uint8_t** img, uint32_t* len) {
    uint8_t b[1500];
    uint8_t* im = NULL;
    uint8_t* tengo = NULL;
    uint32_t total = 0, primero = 0, l = 0;
    uint64_t fnv = 0;
    int info = 0;
    uint64_t t0 = ahora_us(), fin = t0 + (uint64_t)R.o.espera_s * 1000000u;
    *img = NULL, *len = 0;
    while (!info || primero < total) {
        RedDir de;
        int n = red_udp_recibir(R.u, b, sizeof b, 50, &de);
        if (gancho(2)) { /* T10.10 */
            free(im), free(tengo);
            adios();
            return RED_CANCELADA;
        }
        if (ahora_us() > fin) {
            free(im), free(tengo);
            return decir("la tarjeta del otro PC no ha llegado en %d s\n", R.o.espera_s), -1;
        }
        if (n <= 0 || !cabecera_ok(b, n) || de.ip != R.otro.ip || de.puerto != R.otro.puerto) continue;
        R.paquetes_rec++;
        if (b[5] == T_ADIOS) {
            free(im), free(tengo);
            return decir("el que crea la partida se ha ido\n"), -1;
        }
        if (b[5] != T_TJ || n < TJ_CAB) continue;
        if (!info) {
            *modo = b[8], l = lee32(b + 12), fnv = lee64(b + 16);
            total = (l + TROZO - 1) / TROZO;
            if (l > 64u << 20 || (l && (!(im = malloc(l)) || !(tengo = calloc(total, 1))))) {
                free(im), free(tengo);
                return decir("la tarjeta del otro PC no cabe (%u bytes)\n", l), -1;
            }
            info = 1;
        }
        const uint32_t cuantos = b[24] | (uint32_t)b[25] << 8;
        const uint8_t* p = b + TJ_CAB;
        for (uint32_t i = 0; i < cuantos; i++) {
            if (p + 5 > b + n) break;
            const uint32_t k = lee32(p);
            const int t = p[4];
            if (k >= total) break;
            const uint32_t tn = l - k * TROZO < TROZO ? l - k * TROZO : TROZO;
            if (!t && p + 5 + tn > b + n) break;
            if (!tengo[k]) {
                if (t == 0) memcpy(im + (size_t)k * TROZO, p + 5, tn);
                else memset(im + (size_t)k * TROZO, t == 1 ? 0x00 : 0xFF, tn);
                tengo[k] = 1;
            }
            p += 5 + (t ? 0 : tn);
        }
        while (primero < total && tengo[primero]) primero++;
        tj_ack(primero, total);
    }
    free(tengo);
    if (im && fnv64(FNV0, im, l) != fnv) {
        free(im);
        return decir("la tarjeta ha llegado mal (la suma no casa)\n"), -1;
    }
    for (int i = 0; i < 2; i++) tj_ack(total, total);
    R.tj_total = total;
    *img = im, *len = l;
    guardar_tarjeta(*modo, im, l);
    if (!R.o.silencio) decir("tarjeta del otro PC recibida (%u bytes, %.1f s)\n", l, (ahora_us() - t0) / 1e6);
    return 0;
}

/* -------------------------------------------------------------------------------------------------------------- entradas ---- */
static Entrada* hueco(Entrada* a, uint32_t f) { return &a[f % ANILLO]; }

static void enviar_entradas(void) {
    uint8_t b[ENT_CAB + POR_PAQUETE * ENTRADA_BYTES];
    uint32_t desde = R.su_necesita;
    /* lo que el otro aún no tiene, de `desde` a mi último; nunca más atrás de lo que guarda el anillo */
    if (R.mi_ultimo >= ANILLO && desde < R.mi_ultimo - ANILLO + 1) desde = R.mi_ultimo - ANILLO + 1;
    for (uint32_t f = desde; f <= R.mi_ultimo;) {
        uint32_t n = 0;
        uint8_t* p = b + ENT_CAB;
        cabecera(b, T_ENT);
        /* «necesito»: el primer frame que me falta de ti */
        pon32(b + 8, R.mi_necesito);
        /* T10.8: el hash del estado; T10.9: el último (cada N frames) y, si hay desincronía, dónde se para */
        pon32(b + 16, (uint32_t)R.mi_hash_hay), pon32(b + 20, R.mi_hash_frame), pon64(b + 24, R.mi_hash);
        pon32(b + 32, R.parar), pon32(b + 36, R.desinc_frame);
        for (; f <= R.mi_ultimo && n < POR_PAQUETE; f++) {
            const Entrada* e = hueco(R.mia, f);
            if (!e->valida || e->frame != f) continue;
            pon32(p, f), pon32(p + 4, e->hay);
            for (int k = 0; k < 3; k++) pon32(p + 8 + 4 * k, e->ranura[k]);
            for (int k = 0; k < RED_PALABRAS; k++) pon32(p + 20 + 4 * k, e->fila[k]);
            p += ENTRADA_BYTES, n++;
        }
        if (n == 0) break;
        pon32(b + 12, n);
        enviar(b, (size_t)(p - b));
    }
}

static void fin_de_partida(uint32_t frame) {
    decir("el otro jugador ha cerrado la partida (frame %u)\n", frame);
    R.activa = 0;
    if (R.o.al_terminar) R.o.al_terminar(3); /* T10.10: la pantalla de aviso (partida desde el menú) */
    exit(3);
}

/* ------------------------------------------------------------------------------------------------- desincronías (T10.9) ---- */
/* los hashes van en los frames f0, f0 + N, f0 + 2N…: el k-ésimo, en la ranura k % HASHES (sin choques entre los 64 últimos) */
static int paso_hash(void) { return R.o.comprobar > 0 ? R.o.comprobar : 1; }
static int toca_hash(uint32_t f) { return f == R.f0 || (R.o.comprobar > 0 && (f - R.f0) % (uint32_t)R.o.comprobar == 0); }
static uint32_t ranura_hash(uint32_t f) { return ((f - R.f0) / (uint32_t)paso_hash()) % HASHES; }

static void anunciar_parada(uint32_t frame_desinc, uint64_t mio, uint64_t suyo) {
    R.desinc_frame = frame_desinc;
    R.parar = R.frame_actual + (uint32_t)R.o.retardo + 2u; /* el otro no puede pasar de aquí sin mis entradas, que ya lo dicen */
    decir("DESINCRONÍA en el frame %u: el estado de este PC (%016llx) no es el del otro (%016llx). Las dos partidas ya no "
                    "son la misma: se para en el frame %u para volcar el estado\n",
            frame_desinc, (unsigned long long)mio, (unsigned long long)suyo, R.parar);
}

/* los dos hashes del frame f, si ya están los dos y no se han comparado */
static void comparar(uint32_t f) {
    const uint32_t k = ranura_hash(f);
    if (!R.mis_hashes[k].hay || R.mis_hashes[k].frame != f || !R.sus_hashes[k].hay || R.sus_hashes[k].frame != f || R.mis_hashes[k].comparado)
        return;
    R.mis_hashes[k].comparado = 1, R.comparaciones++;
    if (R.mis_hashes[k].h == R.sus_hashes[k].h) {
        if (f == R.f0 && !R.o.silencio)
            decir("mismo estado en el frame %u (%016llx)\n", f, (unsigned long long)R.mis_hashes[k].h);
        return;
    }
    R.distintos++;
    if (!R.parar) anunciar_parada(f, R.mis_hashes[k].h, R.sus_hashes[k].h);
}

static void hash_propio(uint32_t frame) {
    const uint64_t t0 = ahora_us();
    uint64_t h = R.o.hash_estado();
    const uint32_t us = (uint32_t)(ahora_us() - t0);
    const uint32_t k = ranura_hash(frame);
    R.us_hash += us, R.hashes++;
    if (us > R.us_hash_max) R.us_hash_max = us;
    if (frame == R.f0 && getenv("SCON4_RED_PRUEBA_DESINCRONIA")) h ^= 1; /* T10.8, pruebas: el aviso de desincronía (red_dos.sh -c desinc) */
    R.mis_hashes[k].frame = frame, R.mis_hashes[k].h = h, R.mis_hashes[k].hay = 1, R.mis_hashes[k].comparado = 0;
    R.mi_hash = h, R.mi_hash_frame = frame, R.mi_hash_hay = 1;
    comparar(frame);
}

static void recibir(int espera_ms) {
    uint8_t b[1500];
    RedDir de;
    for (int primera = 1;; primera = 0) {
        int n = red_udp_recibir(R.u, b, sizeof b, primera ? espera_ms : 0, &de);
        if (n < 0) decir("%s\n", red_udp_error());
        if (n <= 0) return;
        if (!cabecera_ok(b, n) || de.ip != R.otro.ip || de.puerto != R.otro.puerto) continue;
        R.paquetes_rec++;
        if (b[5] == T_ADIOS) R.otro_fuera = 1;
        if (b[5] == T_HOLA && R.o.crear && R.hola_ok_n) { /* nuestro HOLA_OK se perdió: otra vez */
            enviar(R.hola_ok, (size_t)R.hola_ok_n);
            continue;
        }
        if (b[5] == T_TJ && !R.o.crear) { /* nuestra última confirmación de la tarjeta se perdió */
            tj_ack(R.tj_total, R.tj_total);
            continue;
        }
        if (b[5] != T_ENT || n < ENT_CAB) continue;
        uint32_t nec = lee32(b + 8), cuantas = lee32(b + 12);
        if (cuantas > POR_PAQUETE || (size_t)n < ENT_CAB + cuantas * ENTRADA_BYTES) continue;
        if (nec > R.su_necesita) R.su_necesita = nec;
        if (lee32(b + 16) && R.iniciada) { /* T10.9: su último hash, a su ranura (si es nuevo) */
            const uint32_t hf = lee32(b + 20), k = ranura_hash(hf);
            if (hf >= R.f0 && (!R.sus_hashes[k].hay || R.sus_hashes[k].frame != hf)) {
                R.sus_hashes[k].frame = hf, R.sus_hashes[k].h = lee64(b + 24), R.sus_hashes[k].hay = 1;
                comparar(hf);
            }
        }
        {
            const uint32_t pa = lee32(b + 32);
            if (pa && (!R.parar || pa < R.parar)) { /* T10.9: el otro ha visto una desincronía: se para donde diga (el primero que lo dijo) */
                if (!R.parar)
                    decir("el otro PC ha visto una DESINCRONÍA en el frame %u: se para en el frame %u para volcar el estado\n",
                            lee32(b + 36), pa);
                R.parar = pa;
                if (!R.desinc_frame || lee32(b + 36) < R.desinc_frame) R.desinc_frame = lee32(b + 36);
            }
        }
        const uint8_t* p = b + ENT_CAB;
        for (uint32_t i = 0; i < cuantas; i++, p += ENTRADA_BYTES) {
            Entrada* e = hueco(R.suya, lee32(p));
            e->frame = lee32(p), e->valida = 1, e->hay = lee32(p + 4);
            for (int k = 0; k < 3; k++) e->ranura[k] = lee32(p + 8 + 4 * k);
            for (int k = 0; k < RED_PALABRAS; k++) e->fila[k] = lee32(p + 20 + 4 * k);
        }
        while (hueco(R.suya, R.mi_necesito)->valida && hueco(R.suya, R.mi_necesito)->frame == R.mi_necesito) R.mi_necesito++;
    }
}

#ifdef _WIN32
#define SEP "\\"
#define CREAR_DIR(d) _mkdir(d)
#define BORRAR_DIR(d) _rmdir(d)
#else
#define SEP "/"
#define CREAR_DIR(d) mkdir(d, 0777)
#define BORRAR_DIR(d) rmdir(d)
#endif

int red_desinc_preparar(const char* iso, const char* grabacion, char* ruta, size_t n) {
    char base[1000], d[900];
    const char* e = getenv("SCON4_RED_DESINC");
    if (n) ruta[0] = 0;
    if (e && *e) {
        if (strcmp(e, "0") == 0) return -1;
        snprintf(base, sizeof base, "%s", e);
    } else {
#ifdef _WIN32
        if (!(e = getenv("APPDATA")) || !*e) return -1;
        snprintf(d, sizeof d, "%s\\scon4", e);
#else
        if ((e = getenv("XDG_DATA_HOME")) && *e) snprintf(d, sizeof d, "%s/scon4", e);
        else if ((e = getenv("HOME")) && *e) snprintf(d, sizeof d, "%s/.local/share/scon4", e);
        else return -1;
#endif
        CREAR_DIR(d); /* si ya está, nada */
        snprintf(base, sizeof base, "%s" SEP "desinc", d);
    }
    CREAR_DIR(base);
    { /* lo que dejaron otras partidas: se avisa, no se borra (las desincronías son para mirarlas; las demás, partidas que se cortaron) */
        DIR* dir = opendir(base);
        int restos = 0;
        if (!dir) return decir("no se puede crear la carpeta de desincronías %s: sin volcados\n", base), -1;
        for (struct dirent* x; (x = readdir(dir)) != NULL;)
            if (x->d_name[0] != '.') restos++;
        closedir(dir);
        if (restos)
            decir("en %s hay %d carpeta%s de partidas anteriores (con info.txt, una desincronía; sin él, una partida que se "
                            "cortó a medias); no se borran solas\n",
                    base, restos, restos == 1 ? "" : "s");
    }
    {
        char sello[32];
        const time_t t = time(NULL);
        const struct tm* lt = localtime(&t);
        if (!lt || !strftime(sello, sizeof sello, "%Y%m%d-%H%M%S", lt)) snprintf(sello, sizeof sello, "%lld", (long long)t);
        for (int k = 1;; k++) {
            if (k == 1) snprintf(R.carpeta, sizeof R.carpeta, "%s" SEP "%s-%s", base, sello, R.o.crear ? "crea" : "une");
            else snprintf(R.carpeta, sizeof R.carpeta, "%s" SEP "%s-%s-%d", base, sello, R.o.crear ? "crea" : "une", k);
            if (CREAR_DIR(R.carpeta) == 0) break;
            if (errno != EEXIST || k == 99) {
                decir("no se puede crear %s: sin volcados\n", R.carpeta);
                R.carpeta[0] = 0;
                return -1;
            }
        }
    }
    snprintf(R.iso, sizeof R.iso, "%s", iso ? iso : "");
    if (grabacion && *grabacion) snprintf(R.grabacion_ajena, sizeof R.grabacion_ajena, "%s", grabacion);
    else {
        snprintf(R.grabacion, sizeof R.grabacion, "%s" SEP "partida.tsv", R.carpeta);
        if (n) snprintf(ruta, n, "%s", R.grabacion);
    }
    return 0;
}

/* en el frame de la parada: la RAM de consola, la tarjeta del principio y info.txt (lo que necesita tools/verify/red_desinc.sh) */
static void escribir_volcado(uint32_t frame, uint64_t h) {
    char ruta[1300];
    FILE* f;
    if (!R.carpeta[0]) {
        decir("sin carpeta de desincronías (SCON4_RED_DESINC): no se vuelca nada\n");
        return;
    }
    snprintf(ruta, sizeof ruta, "%s" SEP "%u.ram", R.carpeta, frame);
    if (!R.o.volcar_estado || R.o.volcar_estado(ruta) != 0) decir("no se puede escribir %s\n", ruta);
    if (R.tj_img) {
        snprintf(ruta, sizeof ruta, "%s" SEP "tarjeta.raw", R.carpeta);
        if (!(f = fopen(ruta, "wb")) || fwrite(R.tj_img, 1, R.tj_len, f) != R.tj_len) decir("no se puede escribir %s\n", ruta);
        if (f) fclose(f);
    }
    snprintf(ruta, sizeof ruta, "%s" SEP "info.txt", R.carpeta);
    if (!(f = fopen(ruta, "w"))) {
        decir("no se puede escribir %s\n", ruta);
        return;
    }
    {
        const uint32_t k = ranura_hash(R.desinc_frame);
        const int mio = R.mis_hashes[k].hay && R.mis_hashes[k].frame == R.desinc_frame;
        const int suyo = R.sus_hashes[k].hay && R.sus_hashes[k].frame == R.desinc_frame;
        fprintf(f, "# RKO — T10.9: desincronía de la red local (scon4-core). Diagnóstico: tools/verify/red_desinc.sh ESTA_CARPETA LA_DEL_OTRO_PC\n");
        fprintf(f, "rol: %s\nretardo: %d\ncomprobar: %d\nprimer_frame: %u\n", R.o.crear ? "crea" : "une", R.o.retardo, R.o.comprobar, R.f0);
        fprintf(f, "desinc_frame: %u\n", R.desinc_frame);
        if (mio) fprintf(f, "desinc_hash: %016llx\n", (unsigned long long)R.mis_hashes[k].h);
        if (suyo) fprintf(f, "desinc_hash_otro: %016llx\n", (unsigned long long)R.sus_hashes[k].h);
        fprintf(f, "parar: %u\nframe: %u\nhash: %016llx\nram: %u.ram\n", R.parar, frame, (unsigned long long)h, frame);
        fprintf(f, "codigo: %s\ncodigo_otro: %s\n", R.yo.codigo, R.el.codigo);
        fprintf(f, "iso_ruta: %s\n", R.iso);
        fprintf(f, "iso: %016llx %llu\nsonido: %d\nvideos: %d\nopciones: %s\n", (unsigned long long)R.yo.iso_hash, (unsigned long long)R.yo.iso_tam,
                R.yo.sonido, R.yo.videos, R.yo.opciones);
        fprintf(f, "tarjeta_modo: %d\ntarjeta: %s\n", R.tj_modo, R.tj_img ? "tarjeta.raw" : "-");
        fprintf(f, "grabacion: %s\n", R.grabacion[0] ? "partida.tsv" : R.grabacion_ajena[0] ? R.grabacion_ajena : "-");
        fprintf(f, "comparaciones: %llu\n", (unsigned long long)R.comparaciones);
    }
    fclose(f);
    decir("estado del frame %u volcado en %s (diagnóstico: tools/verify/red_desinc.sh con la carpeta del otro PC)\n", frame,
            R.carpeta);
}

/* los dos PC llegan aquí en el mismo frame: vuelcan, esperan a que el otro tenga lo que le falta para llegar y salen con 5 */
static void parar_por_desinc(uint32_t frame) {
    const uint64_t h = R.o.hash_estado ? R.o.hash_estado() : 0;
    uint64_t fin = ahora_us() + ESPERA_FRAME_S * 1000000ull, prox = 0;
    R.desinc = 1;
    if (frame != R.parar) decir("AVISO: se para en el frame %u y no en el %u (el otro volcará otro frame)\n", frame, R.parar);
    escribir_volcado(frame, h);
    while (R.su_necesita < frame && !R.otro_fuera && ahora_us() < fin) {
        if (ahora_us() >= prox) enviar_entradas(), prox = ahora_us() + REENVIO_MS * 1000u;
        recibir(2);
    }
    adios();
    R.activa = 0;
    decir("partida parada por la desincronía (frame %u)\n", frame);
    if (R.o.al_terminar) R.o.al_terminar(5); /* T10.10 */
    exit(5);
}

static const Entrada VACIA = {0, 1, 0, {0, 0, 0}, {0}};

/* la entrada (mía o suya) para el frame f: los D primeros frames no tienen (vacía) */
static const Entrada* de(Entrada* a, uint32_t f) {
    if (f < R.f0 + (uint32_t)R.o.retardo) return &VACIA;
    const Entrada* e = hueco(a, f);
    return e->valida && e->frame == f ? e : NULL;
}

int red_fila(uint32_t frame, int hay_local, const uint32_t local[RED_PALABRAS], uint32_t out[RED_PALABRAS]) {
    if (!R.activa) return 0;
    if (!R.iniciada) {
        const char* pd = getenv("SCON4_RED_PRUEBA_DESINC_FRAME");
        R.iniciada = 1, R.f0 = frame, R.su_necesita = R.mi_necesito = frame + (uint32_t)R.o.retardo;
        R.prueba_frame = pd && *pd ? (uint32_t)strtoul(pd, NULL, 10) : 0;
    }
    R.frame_actual = frame;
    /* T10.9: el frame de la parada (lo ha anunciado uno de los dos): antes de nada, con el estado tal cual llega a este frame */
    if (R.parar && frame >= R.parar) parar_por_desinc(frame);
    if (R.prueba_frame && frame == R.prueba_frame && R.o.alterar_estado) { /* pruebas: una desincronía de verdad (red_dos.sh -c desinc-n) */
        R.o.alterar_estado();
        decir("PRUEBA: este PC cambia una palabra de su estado en el frame %u (SCON4_RED_PRUEBA_DESINC_FRAME)\n", frame);
    }
    if (R.o.hash_estado && toca_hash(frame)) hash_propio(frame); /* T10.8 el primero; T10.9 cada N */
    /* la mía, para frame + D */
    uint32_t t = frame + (uint32_t)R.o.retardo;
    Entrada* m = hueco(R.mia, t);
    m->frame = t, m->valida = 1, m->hay = hay_local ? 1u : 0u;
    for (int k = 0; k < 3; k++) m->ranura[k] = hay_local ? local[3 * R.o.origen + k] : 0;
    for (int k = 0; k < RED_PALABRAS; k++) m->fila[k] = hay_local ? local[k] : 0;
    R.mi_ultimo = t;
    /* la suya, para frame */
    enviar_entradas();
    recibir(0);
    const Entrada* s = de(R.suya, frame);
    if (!s) {
        /* el primer frame espera lo del saludo: cada uno arranca el juego por su cuenta y uno puede cargar más despacio */
        uint64_t t0 = ahora_us(), prox = t0 + REENVIO_MS * 1000u;
        uint64_t fin = t0 + (R.frames == 0 ? (uint64_t)R.o.espera_s : ESPERA_FRAME_S) * 1000000ull;
        R.esperas++;
        while (!(s = de(R.suya, frame))) {
            uint64_t ya = ahora_us();
            if (R.otro_fuera) fin_de_partida(frame);
            if (ya >= fin) {
                decir("el otro jugador no responde (%d s sin su entrada del frame %u)\n",
                        R.frames == 0 ? R.o.espera_s : ESPERA_FRAME_S, frame);
                R.activa = 0;
                if (R.o.al_terminar) R.o.al_terminar(3); /* T10.10 */
                exit(3);
            }
            /* T10.10: tras 1 s sin su entrada, la pantalla de espera (el otro carga más despacio, o se ha colgado); cancelar es irse */
            if (ya - t0 >= 1000000u && gancho(3)) {
                adios();
                R.activa = 0;
                if (R.o.al_terminar) R.o.al_terminar(3);
                exit(3);
            }
            if (ya >= prox) enviar_entradas(), R.reenvios++, prox = ya + REENVIO_MS * 1000u;
            recibir(2);
        }
        uint32_t us = (uint32_t)(ahora_us() - t0);
        R.us_espera += us;
        if (us > R.us_max) R.us_max = us;
    }
    R.frames++;
    const Entrada* mi = de(R.mia, frame);
    const Entrada* crea = R.o.crear ? mi : s;
    const Entrada* une = R.o.crear ? s : mi;
    if (!crea->hay) return 0;
    memcpy(out, crea->fila, sizeof crea->fila);
    for (int k = 0; k < 3; k++) out[k] = crea->ranura[k];
    if (une->hay)
        for (int k = 0; k < 3; k++) out[3 + k] = une->ranura[k];
    return 1;
}

void red_terminar(void) {
    if (!R.u) return;
    if (R.activa) {
        adios();
        R.activa = 0;
    }
    if (!R.o.silencio || getenv("SCON4_RED_RESUMEN"))
        decir("%llu frames; esperó en %llu (%.1f ms en total, máx. %.1f ms); paquetes %llu enviados, %llu recibidos; "
                        "%llu reenvíos; estado comparado %llu veces (%llu distintas; hash %.2f ms de media, máx. %.2f ms, cada %d frames)\n",
                (unsigned long long)R.frames, (unsigned long long)R.esperas, R.us_espera / 1000.0, R.us_max / 1000.0,
                (unsigned long long)R.paquetes_env, (unsigned long long)R.paquetes_rec, (unsigned long long)R.reenvios,
                (unsigned long long)R.comparaciones, (unsigned long long)R.distintos, R.hashes ? R.us_hash / 1000.0 / (double)R.hashes : 0.0,
                R.us_hash_max / 1000.0, R.o.comprobar);
    /* T10.9: sin desincronía, la grabación y la carpeta de esta partida sobran (la grabación ya está cerrada: su atexit es posterior al de
     * red_iniciar, y los atexit van al revés). Las de la desincronía se quedan. */
    if (!R.desinc && R.carpeta[0]) {
        if (R.grabacion[0]) remove(R.grabacion);
        BORRAR_DIR(R.carpeta);
    }
    free(R.tj_img);
    R.tj_img = NULL;
    red_udp_cerrar(R.u);
    R.u = NULL;
    red_udp_terminar();
}

/* ------------------------------------------------------------------------------------------ buscar partidas (T10.11b) ---- */
/* RKO (12/12/26 18:17) — T10.11b (red.h, buzón 20261212-1814): el lado del que busca. Todo en la pila del menú: sin hilos ni esperas */
struct RedBusca {
    RedUdp* u;
    uint16_t puerto; /* el de la partida (al que se pregunta) */
    RedHuella yo;
    int forzar;
    uint64_t prox;   /* el próximo BUSCA */
    RedPartida p[BUSCA_MAX];
    int n;
};

RedBusca* red_buscar_abrir(uint16_t puerto, const RedHuella* yo, int forzar) {
    RedBusca* b = calloc(1, sizeof *b);
    if (!b) return NULL;
    if (red_udp_iniciar() < 0) return free(b), NULL;
    /* en el puerto de la partida, que ya está abierto en el cortafuegos (la respuesta vuelve a él); si está ocupado (la partida creada en
     * este mismo PC, en otra ventana), en uno cualquiera: por 127.0.0.1 no hay cortafuegos */
    b->u = red_udp_abrir(puerto);
    if (!b->u) b->u = red_udp_abrir(0);
    if (!b->u) return red_udp_terminar(), free(b), NULL;
    b->puerto = puerto, b->yo = *yo, b->forzar = forzar;
    return b;
}

uint16_t red_buscar_puerto(const RedBusca* b) { return b && b->u ? red_udp_puerto(b->u) : 0; }

void red_buscar_cerrar(RedBusca* b) {
    if (!b) return;
    if (b->u) red_udp_cerrar(b->u);
    red_udp_terminar();
    free(b);
}

static void buscar_anuncio(RedBusca* b, const uint8_t* d, int n, const RedDir* de, uint64_t t) {
    RedPartida q;
    memset(&q, 0, sizeof q);
    if (n < 20 + RED_NOMBRE_MAX || memcmp(d, "SC4A", 4) != 0 || d[4] != BUSCA_VER) return;
    q.id = lee64(d + 8);
    q.puerto = (uint16_t)(d[16] | d[17] << 8);
    q.retardo = d[6];
    memcpy(q.nombre, d + 20, RED_NOMBRE_MAX - 1);
    q.ip = de->ip, q.visto_us = t;
    if (d[5] != VERSION || n < ANUNCIO_BYTES) {
        q.casa = RED_CASA_PROTOCOLO;
    } else {
        RedHuella el;
        huella_lee(d + 20 + RED_NOMBRE_MAX, &el);
        q.casa = red_huella_casa(&b->yo, &el, b->forzar);
    }
    if (!q.nombre[0]) snprintf(q.nombre, sizeof q.nombre, "?");
    for (int i = 0; i < b->n; i++) {
        if (b->p[i].id != q.id) continue;
        /* la misma partida: si contesta por 127.0.0.1 y por la LAN (está en este PC), se queda la de la LAN */
        const uint32_t ip = (q.ip >> 24) == 127 ? b->p[i].ip : q.ip;
        b->p[i] = q, b->p[i].ip = ip;
        return;
    }
    if (b->n < BUSCA_MAX) b->p[b->n++] = q;
}

int red_buscar(RedBusca* b, RedPartida* out, int cap) {
    if (!b) return 0;
    uint8_t d[1500];
    const uint64_t t = ahora_us();
    if (!b->u && !(b->u = red_udp_abrir(0))) return 0; /* tras soltar el puerto, sin otro (raro): la vuelta siguiente */
    if (t >= b->prox) {
        uint8_t q[BUSCA_BYTES] = {'S', 'C', '4', 'B', BUSCA_VER, 0, 0, 0};
        RedDir yo = {0x7F000001u, b->puerto};
        (void)red_udp_difusion(b->u, b->puerto, q, sizeof q); /* sin red (o sin difusión), al menos este PC */
        (void)red_udp_enviar(b->u, &yo, q, sizeof q);
        b->prox = t + BUSCA_CADA_US;
    }
    for (int k = 0; k < 64; k++) {
        RedDir de;
        const int n = red_udp_recibir(b->u, d, sizeof d, 0, &de);
        if (n <= 0) break;
        if (n >= BUSCA_BYTES && memcmp(d, "SC4S", 4) == 0 && d[4] == BUSCA_VER && (de.ip >> 24) == 127) {
            /* otra ventana de este PC quiere crear en este puerto: a uno cualquiera (la partida local se sigue viendo por 127.0.0.1) */
            red_udp_cerrar(b->u);
            b->u = red_udp_abrir(0);
            b->prox = 0;
            break;
        }
        buscar_anuncio(b, d, n, &de, t);
    }
    int j = 0;
    for (int i = 0; i < b->n; i++)
        if (t - b->p[i].visto_us < BUSCA_OLVIDO_US) b->p[j++] = b->p[i];
    b->n = j;
    for (int i = 0; i < b->n && i < cap; i++) out[i] = b->p[i];
    return b->n < cap ? b->n : cap;
}
