/* RKO (22/10/26 20:13) — T7.3: conversión a unidades de GameCube (gcpad.h). Sin SDL ni libm; -ffp-contract=off (las
 * banderas del port): el mismo mando da la misma fila en cualquier plataforma. Lo que entra en el juego, se graba y se
 * enviará por red son los enteros de PADStatus; los dobles de aquí no tocan la RAM de consola. */
#include "gcpad.h"

#include <string.h>

/* cos(π/8) y sin(π/8): las normales de los lados del octágono están a 22,5° + k·45° */
#define C8 0.92387953251128674
#define S8 0.38268343236508978

double gc_raiz(double x) {
    union { double d; uint64_t u; } v, g;
    int e;
    double r;

    if (!(x > 0.0)) return 0.0;
    v.d = x;
    e = (int)((v.u >> 52) & 0x7FF) - 1023;           /* x = m · 2^e, m en [1, 2) */
    g.u = (uint64_t)(e / 2 + 1023) << 52;            /* 2^(e/2): a menos de un factor 2 de la raíz */
    r = g.d;
    for (int i = 0; i < 8; i++) r = 0.5 * (r + x / r); /* Newton: de sobra para el doble */
    return r;
}

static int redondea(double v) { return v >= 0.0 ? (int)(v + 0.5) : -(int)(-v + 0.5); }
static int8_t sat8(int v) { return (int8_t)(v > 127 ? 127 : v < -128 ? -128 : v); }
static int16_t sat16(int v) { return (int16_t)(v > 32767 ? 32767 : v < -32768 ? -32768 : v); }

/* radio de la puerta en la dirección unitaria (ux, uy) */
static double puerta(double ux, double uy, const GcAjusteStick* a) {
    double ax = ux < 0 ? -ux : ux, ay = uy < 0 ? -uy : uy, m1, m2;

    if (!a->octogono) return (double)a->radio;
    /* el rayo sale por el lado cuya normal da el mayor producto escalar; por simetría basta el primer cuadrante */
    m1 = ax * C8 + ay * S8;
    m2 = ax * S8 + ay * C8;
    return (double)a->radio * C8 / (m1 > m2 ? m1 : m2);
}

static void poner(double ux, double uy, double k, const GcAjusteStick* a, int8_t* ox, int8_t* oy) {
    double g = puerta(ux, uy, a) * k;

    *ox = sat8(redondea(g * ux));
    *oy = sat8(redondea(g * uy));
}

void gc_stick_analogico(double x, double y, const GcAjusteStick* a, int8_t* ox, int8_t* oy) {
    double r = gc_raiz(x * x + y * y), k;

    if (r <= a->zona_muerta || r <= 0.0) {
        *ox = *oy = 0;
        return;
    }
    k = a->saturacion > a->zona_muerta ? (r - a->zona_muerta) / (a->saturacion - a->zona_muerta) : 1.0;
    if (k > 1.0) k = 1.0;
    poner(x / r, y / r, k, a, ox, oy);
}

void gc_stick_digital(int dx, int dy, const GcAjusteStick* a, int8_t* ox, int8_t* oy) {
    double r;

    if (!dx && !dy) {
        *ox = *oy = 0;
        return;
    }
    r = gc_raiz((double)(dx * dx + dy * dy));
    poner(dx / r, dy / r, 1.0, a, ox, oy);
}

void gc_stick_inverso(int8_t sx, int8_t sy, const GcAjusteStick* a, int16_t* ax, int16_t* ay) {
    double m = gc_raiz((double)sx * sx + (double)sy * sy), ux, uy, k, r;

    if (m <= 0.0) {
        *ax = *ay = 0;
        return;
    }
    ux = sx / m, uy = sy / m;
    k = m / puerta(ux, uy, a);
    /* a fondo: más allá de la saturación, para que la vuelta dé k = 1 exacto */
    r = k >= 1.0 ? 1.0 : a->zona_muerta + k * (a->saturacion - a->zona_muerta);
    *ax = sat16(redondea(r * ux * 32767.0));
    *ay = sat16(redondea(-r * uy * 32767.0)); /* SDL: y positivo = abajo */
}

int gc_socd(GcSocd* s, int menos, int mas, int ultima) {
    if (menos && !s->prev_menos) s->ultimo = -1;
    if (mas && !s->prev_mas) s->ultimo = 1;
    s->prev_menos = (uint8_t)(menos != 0);
    s->prev_mas = (uint8_t)(mas != 0);
    if (menos && mas) return ultima ? s->ultimo : 0;
    return mas ? 1 : menos ? -1 : 0;
}

void gc_fila(const GcPad p[4], EntradaFila* f) {
    uint32_t est = 0;

    for (int i = 0; i < 4; i++) {
        const GcPad* q = &p[i];

        f->w[3 * i + 0] = (uint32_t)q->boton << 16 | (uint32_t)(uint8_t)q->sx << 8 | (uint8_t)q->sy;
        f->w[3 * i + 1] = (uint32_t)(uint8_t)q->cx << 24 | (uint32_t)(uint8_t)q->cy << 16 | (uint32_t)q->tl << 8 | q->tr;
        f->w[3 * i + 2] = (uint32_t)q->aa << 24 | (uint32_t)q->ab << 16 | (uint32_t)(uint8_t)q->err << 8 | q->relleno;
        if (q->err == 0) est |= 0x80000000u >> i;
    }
    f->w[12] = est;
}

void gc_de_fila(const EntradaFila* f, GcPad p[4]) {
    for (int i = 0; i < 4; i++) {
        uint32_t w0 = f->w[3 * i], w1 = f->w[3 * i + 1], w2 = f->w[3 * i + 2];
        GcPad* q = &p[i];

        q->boton = (uint16_t)(w0 >> 16);
        q->sx = (int8_t)(w0 >> 8), q->sy = (int8_t)w0;
        q->cx = (int8_t)(w1 >> 24), q->cy = (int8_t)(w1 >> 16), q->tl = (uint8_t)(w1 >> 8), q->tr = (uint8_t)w1;
        q->aa = (uint8_t)(w2 >> 24), q->ab = (uint8_t)(w2 >> 16), q->err = (int8_t)(w2 >> 8), q->relleno = (uint8_t)w2;
    }
}

void gc_reposo(GcPad* p, int conectado) {
    memset(p, 0, sizeof(*p));
    p->err = conectado ? 0 : -1;
}

static double trunca(double v) { return (double)(int64_t)v; }

void gc_vista_juego(int8_t sx, int8_t sy, double* normalizado, double* modulo) {
    double x = sx, y = sy, r = gc_raiz(x * x + y * y);

    if (r < 15.0) {
        *normalizado = *modulo = 0.0;
        return;
    }
    if (r > 87.0) {
        x = trunca(x * 87.0 / r), y = trunca(y * 87.0 / r);
        r = gc_raiz(x * x + y * y);
    }
    x = trunca(x - x * 15.0 / r), y = trunca(y - y * 15.0 / r);
    *modulo = gc_raiz(x * x + y * y);
    *normalizado = *modulo / 72.0;
}

const char* gc_botones_txt(uint16_t b) {
    static char s[64];
    static const char* nm[] = {"←", "→", "↓", "↑", "Z", "R", "L", "?", "A", "B", "X", "Y", "ST"};
    size_t n = 0;

    s[0] = 0;
    for (int i = 0; i < 13; i++)
        if (b & (1u << i)) {
            size_t l = strlen(nm[i]);
            if (n + l + 2 >= sizeof(s)) break;
            if (n) s[n++] = ' ';
            memcpy(s + n, nm[i], l + 1);
            n += l;
        }
    return n ? s : "-";
}
