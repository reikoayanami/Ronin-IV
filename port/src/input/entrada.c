/* RKO (22/10/26 20:21) — T7.3: núcleo del módulo de entrada (entrada.h): elige la fuente de cada frame, graba y lleva
 * al backend «vivo» a la pila del host. Sin SDL: si el port se compila sin SDL3 (-DSCON4_SDL=OFF), «vivo» no existe y
 * pedirlo es un error. */
#include "entrada.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "guion.h"
#include "os/gos_host.h" /* RKO (05/11/26 17:43) — T7.14 (A): gos_host_call en vez de pila_host_llamar */

static EntradaOpciones opc = {0, NULL, NULL, -1};
static const EntradaVivo* backend;

static Guion guion;            /* SCON4_PAD_REPLAY */
static int hay_guion;
static uint32_t guion_fin;     /* último frame de la tabla: después manda el vivo («guion y después vivo») */
static uint32_t usadas, vacias; /* filas de la tabla inyectadas / con la cola vacía (no se usan) */
static const char* guion_ruta;
/* RKO (05/11/26 21:52) — T7.15 (A): tabla anclada (anclada.h) y semilla forzada */
static Anclada anclada;        /* SCON4_PAD_REPLAY con cabecera «# anclada v1» */
static int hay_anclada;
static const AncladaJuego* juego; /* lector del estado del juego (pad.c) */
static int hay_semilla;        /* SCON4_SEED */
static uint32_t semilla;

static int vivo;
static FILE* grab;             /* SCON4_PAD_RECORD */
static const char* grab_ruta;
static uint32_t grab_n;
static Guion partida;          /* todo lo inyectado desde el arranque con la fuente viva (atajo «grabar») */
static const char* guardar_en; /* atajo «grabar» pendiente: carpeta */
static int guardar_pendiente;

void entrada_opciones(const EntradaOpciones* o) { opc = *o; }
void entrada_registrar_vivo(const EntradaVivo* v) { backend = v; }
/* RKO (12/12/26 06:17) — T10.7 (F10): la red (entrada.h, EntradaRed) */
static const EntradaRed* red;
void entrada_registrar_red(const EntradaRed* r) { red = r; }
int entrada_activa(void) { return hay_guion || hay_anclada || vivo || red; }
void entrada_juego(const AncladaJuego* j) { juego = j; }
int entrada_semilla_activa(void) { return hay_semilla || hay_anclada; }

uint32_t entrada_semilla(uint32_t s) {
    if (hay_semilla) s = semilla;
    fprintf(stderr, "SEED 0x%08X\n", s);
    return s;
}

/* RKO (24/11/26 10:35) — T8.25 (orq): %zu → %lu con conversión en este fichero y en anclada.c: la newlib de VitaSDK no entiende %zu (escribe «zu» y
 * desalinea los argumentos: el %s de detrás leía un número y la Vita caía al salir, en strlen). Mismo texto en el PC. */
static void resumen_guion(void) {
    if (hay_anclada) /* T7.15 (A) */
        fprintf(stderr, "scon4: mando anclado: %u filas inyectadas, %u con la cola vacía (no se usan); %lu de %lu anclas "
                        "miradas%s\n", usadas, vacias, (unsigned long)anclada.espera, (unsigned long)anclada.na, anclada.parada ? " (parada: ANCLA-FALLO)" : "");
    else
        fprintf(stderr, "scon4: mando reproducido: %u filas inyectadas de %lu, %u con la cola vacía (no se usan)\n", usadas,
                (unsigned long)guion.n, vacias);
}

static void cerrar_grabacion(void) {
    if (!grab) return;
    fclose(grab);
    grab = NULL;
    fprintf(stderr, "scon4: mando grabado en %s: %u filas\n", grab_ruta, grab_n);
}

static int env_si(const char* v) { return v && *v && strcmp(v, "0") != 0; }

/* RKO (17/11/26 14:43) — T8.7 (A): con la tarjeta encendida su contenido entra en la simulación (ADR 007, técnica 13): las grabaciones llevan
 * en la cabecera la clave de la imagen inicial (os/tarjeta.h, gos_tarjeta_clave: «no», «ninguna» o «fnv=…»; scon4-core la da con
 * entrada_tarjeta) y, al reproducir una, si la tarjeta de ahora es otra, un aviso claro (la partida puede no repetirse). Una tabla sin la
 * línea (escenarios a mano, grabaciones de antes de T8.7) no se comprueba. Solo mira los comentarios del principio. */
static const char* tj_clave; /* entrada_tarjeta: sin ella (pruebas), nada */
static const char* tj_desc;

void entrada_tarjeta(const char* clave, const char* descripcion) { tj_clave = clave, tj_desc = descripcion; }

static void tarjeta_escribir(FILE* f) {
    if (tj_clave) fprintf(f, "# tarjeta: %s%s%.300s%s\n", tj_clave, tj_desc ? " (" : "", tj_desc ? tj_desc : "", tj_desc ? ")" : "");
}

static void tarjeta_comprobar(const char* ruta) {
    FILE* f = fopen(ruta, "r");
    char ln[512];

    if (!tj_clave || !f) {
        if (f) fclose(f);
        return;
    }
    while (fgets(ln, sizeof ln, f) && ln[0] == '#') {
        if (strncmp(ln, "# tarjeta: ", 11) == 0) {
            char* c = ln + 11;
            c[strcspn(c, " \r\n")] = '\0';
            if (strcmp(c, tj_clave) != 0)
                fprintf(stderr, "scon4: AVISO: %s se grabó con la tarjeta «%s» y esta ejecución tiene «%s» (SCON4_TARJETA): lo que el "
                                "juego lea de la tarjeta, y lo que venga después, puede no repetirse; usa la misma carpeta o imagen\n",
                        ruta, c, tj_clave);
            break;
        }
    }
    fclose(f);
}

typedef struct LlamadaIniciar {
    EntradaConfig c;
    int r;
} LlamadaIniciar;
static void llamar_iniciar(void* p) {
    LlamadaIniciar* l = p;
    l->r = backend->iniciar(&l->c);
}

int entrada_init(void) {
    static int hecho;
    const char* v;

    if (hecho++) return entrada_activa();
    if ((v = getenv("SCON4_SEED")) != NULL && *v) { /* T7.15 (A) */
        char* e;
        unsigned long long x = strtoull(v, &e, 16);

        if (*v == '-' || *v == '+' || e == v || *e || x > 0xFFFFFFFFull) {
            fprintf(stderr, "scon4: SCON4_SEED: «%s» no es una semilla (hexadecimal de 32 bits, con o sin 0x)\n", v);
            exit(2);
        }
        hay_semilla = 1;
        semilla = (uint32_t)x;
    }
    if ((v = getenv("SCON4_PAD_REPLAY")) != NULL && *v && anclada_es(v)) { /* T7.15 (A): tabla anclada */
        anclada_cargar(&anclada, v, "SCON4_PAD_REPLAY");
        anclada.log = stderr;
        guion_ruta = v;
        hay_anclada = 1;
        fprintf(stderr, "scon4: mando anclado de %s: %lu anclas, %lu segmentos, %u mando(s)\n", v, (unsigned long)anclada.na, (unsigned long)anclada.ns,
                anclada.puertos);
        tarjeta_comprobar(v); /* T8.7 (A) */
        atexit(resumen_guion);
    } else if ((v = getenv("SCON4_PAD_REPLAY")) != NULL && *v) {
        guion_cargar(&guion, v, "SCON4_PAD_REPLAY");
        guion_ruta = v;
        hay_guion = 1;
        guion_fin = guion_ultimo(&guion);
        fprintf(stderr, "scon4: mando reproducido de %s: %lu filas (frames %u-%u)\n", v, (unsigned long)guion.n,
                guion.n ? guion.filas[0].frame : 0, guion_fin);
        tarjeta_comprobar(v); /* T8.7 (A) */
        atexit(resumen_guion);
    }
    vivo = opc.vivo || env_si(getenv("SCON4_PAD_LIVE")) || ((v = getenv("SCON4_MANDO_VIRTUAL")) != NULL && *v);
    if (vivo) {
        /* RKO (06/11/26 07:40) — T7.16 (B): estática por lo mismo que `LlamadaFila` (entrada_fila): entrada_init corre desde
         * PADInit, en la corrutina del juego, y el host escribe `l.r` dentro de gos_host_call */
        static LlamadaIniciar l;

        if (!backend) {
            fprintf(stderr, "scon4: mando en vivo (SCON4_PAD_LIVE / --mando): este scon4-core está compilado sin SDL3 "
                            "(-DSCON4_SDL=OFF)\n");
            exit(2);
        }
        memset(&l, 0, sizeof l);
        l.c.mandos = opc.mandos;
        v = getenv("SCON4_MANDO_VIRTUAL");
        l.c.virtual_tabla = v && *v ? v : NULL;
        l.c.solo_virtuales = l.c.virtual_tabla != NULL;
        l.c.ritmo = opc.ritmo >= 0 ? opc.ritmo : 1;
        if ((v = getenv("SCON4_MANDO_RITMO")) != NULL && *v) l.c.ritmo = env_si(v);
        l.c.pausa = red ? 0 : 1; /* T10.7: en red, sin la pausa del port (congelaría un solo PC) */
        l.c.red = red ? 1 : 0;   /* T10.10: y «salir» sin pregunta */
        l.c.silencio = 0;
        /* RKO (06/11/26 10:25) — T7.16: los puertos conectados de la tabla anclada (err = 0 en su w2) siguen conectados en el vivo */
        if (hay_anclada)
            for (uint32_t k = 0; k < 4; k++)
                if (((anclada.w2[k] >> 8) & 0xFF) == 0) l.c.puertos_tabla |= 1u << k;
        gos_host_call(llamar_iniciar, &l);
        if (l.r != 0) {
            fprintf(stderr, "scon4: mando en vivo: SDL3 no se ha podido iniciar\n");
            exit(2);
        }
        if (hay_guion)
            fprintf(stderr, "scon4: guion y después vivo: la tabla manda hasta el frame %u y el mando desde el %u\n",
                    guion_fin, guion_fin + 1);
        if (hay_anclada)
            fprintf(stderr, "scon4: guion anclado y después vivo: la tabla manda hasta su última acción tras la última ancla\n");
    }
    v = opc.grabar ? opc.grabar : getenv("SCON4_PAD_RECORD");
    if (v && *v) {
        grab = fopen(v, "w");
        if (!grab) {
            fprintf(stderr, "scon4: SCON4_PAD_RECORD: no se puede crear %s\n", v);
            exit(2);
        }
        /* RKO (23/10/26 16:28) — T7.4: búfer por línea. Con el de bloque, un Ctrl+C dejaba la última fila a medias
         * (el manejador de SIGINT no vacía stdio) y SCON4_PAD_REPLAY rechazaba la grabación entera por fila mal formada.
         * Una escritura por frame lógico (60 por segundo) no se nota. */
        setvbuf(grab, NULL, _IOLBF, 0);
        grab_ruta = v;
        /* RKO (22/10/26 21:10) — T7.3 (rev-entrada): la ruta del guion, como mucho 300 bytes. guion_cargar lee con
         * fgets(512): una cabecera más larga partía la línea, el resto se leía como una fila mal formada y la grabación no
         * se podía reproducir (probado con una ruta de 469 caracteres: cabecera de 555 bytes, salida 2). */
        fprintf(grab, "# RKO — SCON4_PAD_RECORD: filas inyectadas (%s%.300s%s); se reproduce con SCON4_PAD_REPLAY\n",
                hay_guion || hay_anclada ? "guion " : "", hay_guion || hay_anclada ? guion_ruta : "",
                vivo ? (hay_guion || hay_anclada ? " y vivo" : "vivo") : "");
        tarjeta_escribir(grab); /* T8.7 (A) */
        atexit(cerrar_grabacion);
    }
    return entrada_activa();
}

typedef struct LlamadaFila {
    uint32_t frame;
    const uint32_t* motor;
    EntradaFila* out;
    uint32_t atajos;
} LlamadaFila;
static void llamar_fila(void* p) {
    LlamadaFila* l = p;
    l->atajos = backend->fila(l->frame, l->motor, l->out);
}

static char fila_local(uint32_t frame, const uint32_t motor[4], EntradaFila* out) {
    if (hay_anclada && juego && (!vivo || !anclada_terminada(&anclada, frame))) /* T7.15 (A) */
        return anclada_fila(&anclada, frame, juego, out) ? 'R' : 0;
    if (hay_guion && (!vivo || frame <= guion_fin)) {
        const EntradaFila* r = guion_buscar(&guion, frame);

        if (!r) return 0;
        *out = *r;
        return 'R';
    }
    if (vivo) {
        /* RKO (06/11/26 07:40) — T7.16 (B): estática, no local (como el VaFrame de ventana.c en T7.14): entrada_fila corre en la
         * corrutina del juego, cuya pila está en la RAM de consola, y el host escribe en `l` (atajos) dentro de gos_host_call.
         * Así lo que el host escribe queda en su memoria (gos_host.h). Un solo hilo del juego pide la fila en cada momento. */
        static LlamadaFila l;

        l = (LlamadaFila){frame, motor, out, 0};
        gos_host_call(llamar_fila, &l);
        return 'V';
    }
    return 0;
}

/* RKO (12/12/26 06:17) — T10.7 (F10): con la red, la fila local pasa por ella en la pila del host (las dos son estáticas, como `LlamadaFila`:
 * esta función corre en la corrutina del juego, con la pila en la RAM de consola) */
typedef struct LlamadaRed {
    uint32_t frame;
    int hay;
    EntradaFila local, out;
    int r;
} LlamadaRed;
static void llamar_red(void* p) {
    LlamadaRed* l = p;
    l->r = red->fila(l->frame, l->hay, l->local.w, l->out.w);
}

char entrada_fila(uint32_t frame, const uint32_t motor[4], EntradaFila* out) {
    if (!red) return fila_local(frame, motor, out);
    static LlamadaRed l;
    memset(&l, 0, sizeof l);
    l.frame = frame;
    l.hay = fila_local(frame, motor, &l.local) != 0;
    gos_host_call(llamar_red, &l);
    if (!l.r) return 0;
    *out = l.out;
    return 'N';
}

static void guardar_partida(void) {
    char ruta[1200];
    FILE* f;
    uint32_t ult = guion_ultimo(&partida);
    const char* c = guardar_en && *guardar_en ? guardar_en : ".";

    guardar_pendiente = 0;
    if (grab) fflush(grab);
    snprintf(ruta, sizeof ruta, "%s/scon4-partida-%06u.tsv", c, ult);
    f = fopen(ruta, "w");
    if (!f) {
        fprintf(stderr, "scon4: atajo grabar: no se puede crear %s\n", ruta);
        return;
    }
    fprintf(f, "# RKO — scon4 (atajo grabar): %lu filas inyectadas desde el arranque hasta el frame %u; "
               "se reproduce con SCON4_PAD_REPLAY\n", (unsigned long)partida.n, ult);
    tarjeta_escribir(f); /* T8.7 (A) */
    for (size_t i = 0; i < partida.n; i++) guion_escribir_fila(f, partida.filas[i].frame, &partida.filas[i].f);
    fclose(f);
    fprintf(stderr, "scon4: partida guardada en %s (%lu filas, hasta el frame %u)%s%s\n", ruta, (unsigned long)partida.n, ult,
            grab ? "; la grabación sigue en " : "", grab ? grab_ruta : "");
}

/* RKO (23/10/26 16:21) — T7.4: el port se pausa (atajo o mando desconectado): la grabación al disco, por si se sale con
 * Ctrl+C (el manejador de SIGINT no vacía los búferes de stdio) */
void entrada_vaciar(void) {
    if (grab) fflush(grab);
}

void entrada_atajo_grabar(const char* carpeta) {
    guardar_en = carpeta;
    guardar_pendiente = 1;
}

/* RKO (23/10/26 16:23) — T7.4: el atajo «grabar» con el port en pausa (LB): se guarda ya, sin esperar al frame siguiente */
void entrada_atajo_grabar_ya(const char* carpeta) {
    guardar_en = carpeta;
    if (vivo) guardar_partida();
}

void entrada_inyectada(uint32_t frame, const EntradaFila* f, char origen) {
    if (origen == 'R') usadas++;
    if (grab) {
        guion_escribir_fila(grab, frame, f);
        if (++grab_n % 60 == 0) fflush(grab); /* un segundo de juego: poco se pierde si el port cae */
    }
    if (vivo) {
        (void)guion_anadir(&partida, frame, f);
        if (guardar_pendiente) guardar_partida();
    }
}

void entrada_perdida(uint32_t frame, char origen) {
    (void)frame;
    if (origen == 'R') vacias++;
}
