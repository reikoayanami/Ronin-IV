/* RKO (05/11/26 14:50) — T7.13 (A): hsdv-volcar, hsdview sin ventana (preset linux-gcc): el mismo lado del juego (hsdv.h) con un host
 * que no dibuja. Sirve de oráculo de hsdview (la misma FIFO por frame con las mismas órdenes), de prueba (ctest) y para sacar el .dff
 * de un modelo para el FIFO Player de Dolphin.
 *
 *   hsdv-volcar ISO --lista
 *       arranca, carga uno a uno los modelos del catálogo que son de esa ISO (2 frames cada uno) y escribe una línea por entrada:
 *       «índice nombre|fpk|dat|versión estado animaciones bytes errores_gxdec» (estado: ok, error: …, o «otra-iso»).
 *   hsdv-volcar ISO --modelo N [--anim A] [--velocidad V] [--frames F] [--giro G] [--inclinacion I] [--distancia D] [--dff F.dff]
 *                   [--log F.tsv] [--ciclo K]
 *       F frames (por defecto 60) del modelo N con esas órdenes desde el primero; una línea por frame, «n bytes hash_fnv1a64
 *       errores_gxdec» (hash de los bytes BE del frame como SCON4_GXFIFO_LOG; errores_gxdec 0 o 1: gxdec con un registro que
 *       persiste entre frames, como la GPU, sobre la FIFO del frame y la RAM de consola en el momento del cierre), en --log o en la
 *       salida estándar; al final, un resumen en stderr. --dff: el .dff de la sesión (hsdv.c: el frame k del .dff es el n = k).
 *       --ciclo K: cada K frames, el modelo siguiente del catálogo (de esta ISO, en círculo) con la animación 0 o en reposo, por
 *       turnos: la liberación y la recarga en una sola sesión.
 * Devuelve 0 si todo va bien y no hay ningún frame con error de gxdec; 1 si no. */
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "gxdec.h"
#include "hsdv.h"

typedef struct Volcar {
    int lista;
    uint32_t frames;
    FILE* log;
    GxDec dec;
    int dec_listo;
    uint64_t bytes;
    uint32_t err, vistos;
    /* --lista */
    int modelo_lista;   /* el que se está probando (-1: aún ninguno) */
    uint32_t en_modelo; /* frames con él */
    uint64_t bytes_modelo;
    uint32_t err_modelo;
    int fallo;
    int version;        /* 1 = G4NJDA, 2 = SG4JDA */
    int empezado;       /* --modelo: ya se dibuja (o falló) el modelo */
    uint32_t primero;   /*           desde este frame */
    uint32_t ciclo;     /* --ciclo K */
    uint32_t err_carga; /* frames con HsdvFrame.error */
    const char* ultimo_error;
    int ultimo_modelo;
    int num_anim;
} Volcar;

static uint64_t fnv1a64(const uint8_t* p, uint32_t n) {
    uint64_t h = 0xCBF29CE484222325ull;

    for (uint32_t i = 0; i < n; i++) h = (h ^ p[i]) * 0x100000001B3ull;
    return h;
}

/* entrada siguiente de la lista que sea de esta ISO, desde i; las de la otra ISO se escriben como «otra-iso» */
static int siguiente(Volcar* v, int i) {
    for (; i < hsdv_num_modelos(); i++) {
        const HsdvModelo* m = hsdv_modelo(i);

        if (m->version == 0 || m->version == v->version) return i;
        fprintf(v->log, "%d %s|%s|%s|%d otra-iso - - -\n", i, m->nombre, m->fpk, m->dat, m->version);
    }
    return -1;
}

/* --ciclo: la entrada siguiente de esta ISO, dando la vuelta (sin escribir nada) */
static int siguiente_ciclo(const Volcar* v, int i) {
    int k;

    for (k = 1; k <= hsdv_num_modelos(); k++) {
        int j = (i + k) % hsdv_num_modelos();
        const HsdvModelo* m = hsdv_modelo(j);

        if (m->version == 0 || m->version == v->version) return j;
    }
    return i;
}

static void host(const HsdvFrame* f, HsdvOrden* o, void* u) {
    Volcar* v = (Volcar*)u;
    int rc;

    if (!v->dec_listo) {
        gxdec_iniciar(&v->dec, &f->mem);
        v->dec_listo = 1;
    }
    rc = gxdec_run(&v->dec, f->fifo, f->len, NULL, NULL);
    v->vistos++;
    v->bytes += f->len;
    if (rc != GXDEC_OK) {
        if (!v->err) fprintf(stderr, "hsdv-volcar: frame %" PRIu32 ": gxdec %d en 0x%" PRIx32 "\n", f->n, rc, v->dec.err_pos);
        v->err++;
    }
    if (!v->lista) {
        fprintf(v->log, "%" PRIu32 " %" PRIu32 " %016" PRIx64 " %d\n", f->n, f->len, fnv1a64(f->fifo, f->len), rc != GXDEC_OK);
        v->ultimo_error = f->error;
        v->err_carga += f->error != NULL;
        v->ultimo_modelo = f->modelo;
        v->num_anim = f->num_animaciones;
        /* F frames desde el primero que dibuja el modelo pedido (o dice por qué no): antes van los de la inicialización de main
         * (los bucles de frame de la tarjeta de memoria del arranque, fn_8009BA2C: 73 copias en G4NJDA), que también se escriben */
        if (!v->empezado && (f->modelo >= 0 || f->error != NULL)) v->empezado = 1, v->primero = f->n;
        if (v->empezado && f->n - v->primero + 1 >= v->frames) o->salir = 1;
        /* --ciclo K: cada K frames, el modelo siguiente de esta ISO (en círculo) y la animación alternando entre la 0 y el reposo:
         * prueba la liberación y la recarga (hsdvj_liberar/hsdvj_cargar) y la vuelta al reposo en una sola sesión */
        if (v->ciclo && v->empezado && (f->n - v->primero + 1) % v->ciclo == 0) {
            int sig = siguiente_ciclo(v, o->modelo);

            if (sig == o->modelo) o->animacion = o->animacion < 0 ? 0 : -1;
            else o->modelo = sig, o->animacion = ((f->n - v->primero + 1) / v->ciclo) % 2 ? 0 : -1;
        }
        return;
    }
    /* --lista: 2 frames por modelo (el de la carga y otro), luego el siguiente */
    if (v->modelo_lista < 0) return;
    if (f->modelo == v->modelo_lista) {
        v->en_modelo++;
        v->bytes_modelo += f->len;
        v->err_modelo += rc != GXDEC_OK;
    }
    if (f->error != NULL || v->en_modelo >= 2) {
        const HsdvModelo* m = hsdv_modelo(v->modelo_lista);

        if (f->error) {
            fprintf(v->log, "%d %s|%s|%s|%d error: %s - - -\n", v->modelo_lista, m->nombre, m->fpk, m->dat, m->version, f->error);
            v->fallo = 1;
        } else {
            fprintf(v->log, "%d %s|%s|%s|%d ok %d %" PRIu64 " %" PRIu32 "\n", v->modelo_lista, m->nombre, m->fpk, m->dat, m->version,
                    f->num_animaciones, v->bytes_modelo, v->err_modelo);
        }
        o->modelo = v->modelo_lista = siguiente(v, v->modelo_lista + 1);
        v->en_modelo = 0, v->bytes_modelo = 0, v->err_modelo = 0;
        if (o->modelo < 0) o->salir = 1;
    }
}

static int uso(void) {
    fprintf(stderr, "uso: hsdv-volcar ISO --lista\n"
                    "     hsdv-volcar ISO --modelo N [--anim A] [--velocidad V] [--frames F] [--giro G] [--inclinacion I]\n"
                    "                     [--distancia D] [--dff F.dff] [--log F.tsv] [--ciclo K]\n");
    return 2;
}

int main(int argc, char** argv) {
    HsdvOpciones op;
    HsdvOrden o;
    Volcar v;
    const char* log = NULL;
    int rc, i;

    if (argc < 3) return uso();
    memset(&op, 0, sizeof op);
    memset(&o, 0, sizeof o);
    memset(&v, 0, sizeof v);
    op.iso = argv[1];
    o.modelo = -1, o.animacion = -1, o.velocidad = 1.0f;
    v.frames = 60;
    v.modelo_lista = -1;
    for (i = 2; i < argc; i++) {
        const char* a = argv[i];
        const char* x = i + 1 < argc ? argv[i + 1] : NULL;

        if (strcmp(a, "--lista") == 0) v.lista = 1;
        else if (!x) return uso();
        else if (strcmp(a, "--modelo") == 0) o.modelo = atoi(x), i++;
        else if (strcmp(a, "--anim") == 0) o.animacion = atoi(x), i++;
        else if (strcmp(a, "--velocidad") == 0) o.velocidad = (float)atof(x), i++;
        else if (strcmp(a, "--frames") == 0) v.frames = (uint32_t)strtoul(x, NULL, 10), i++;
        else if (strcmp(a, "--giro") == 0) o.giro = (float)atof(x), i++;
        else if (strcmp(a, "--inclinacion") == 0) o.inclinacion = (float)atof(x), i++;
        else if (strcmp(a, "--distancia") == 0) o.distancia = (float)atof(x), i++;
        else if (strcmp(a, "--dff") == 0) op.volcado_dff = x, i++;
        else if (strcmp(a, "--log") == 0) log = x, i++;
        else if (strcmp(a, "--ciclo") == 0) v.ciclo = (uint32_t)strtoul(x, NULL, 10), i++;
        else return uso();
    }
    if (!v.lista && (o.modelo < 0 || v.frames == 0)) return uso();
    v.log = stdout;
    if (log && !(v.log = fopen(log, "w"))) {
        fprintf(stderr, "hsdv-volcar: no se puede crear %s\n", log);
        return 2;
    }
    {
        /* la versión: el id del juego en la cabecera del disco (hsdv la saca del DOL; son la misma) */
        FILE* f = fopen(op.iso, "rb");
        char id[7] = {0};

        if (!f || fread(id, 1, 6, f) != 6) {
            fprintf(stderr, "hsdv-volcar: no se puede leer %s\n", op.iso);
            if (f) fclose(f);
            return 2;
        }
        fclose(f);
        v.version = strcmp(id, "SG4JDA") == 0 ? 2 : 1;
    }
    if (v.lista) {
        o.modelo = v.modelo_lista = siguiente(&v, 0);
        if (o.modelo < 0) return 1;
    }
    rc = hsdv_ejecutar(&op, &o, host, &v);
    if (log) fclose(v.log);
    if (rc != 0) return 1;
    if (!v.lista) {
        fprintf(stderr, "hsdv-volcar: modelo %d: %" PRIu32 " frames (el modelo desde el %" PRIu32 "), %" PRIu64 " bytes, %" PRIu32
                        " con error de gxdec; %d animaciones%s%s\n",
                o.modelo, v.vistos, v.primero, v.bytes, v.err, v.num_anim, v.ultimo_error ? "; error: " : "",
                v.ultimo_error ? v.ultimo_error : "");
        if (v.err_carga) fprintf(stderr, "hsdv-volcar: %" PRIu32 " frames con error de carga\n", v.err_carga);
        return v.err != 0 || v.err_carga != 0 || (!v.ciclo && v.ultimo_modelo != o.modelo);
    }
    fprintf(stderr, "hsdv-volcar: lista: %" PRIu32 " frames, %" PRIu32 " con error de gxdec\n", v.vistos, v.err);
    return v.err != 0 || v.fallo;
}
