/* RKO (24/10/26 20:59) — T7.11: frame data en vivo (contrato en visor_fd.h). Esqueleto del orquestador; lo sustituye el agente V3. */
/* RKO (24/10/26 21:13) — T7.11 (V3): frame data en vivo con las reglas de tools/framedata/framedata.py, calculada frame a frame.
 *
 * framedata.py mira el volcado entero; aquí cada cifra se fija en cuanto se sabe y, mientras falta algo, va a VISOR_FD_NADA con
 * en_curso = 1. Lo que framedata.py mira «hacia delante» se resuelve esperando: el primer frame libre del atacante (hasta 600 frames
 * después del primero de la acción), el del rival tras el último golpe (hasta 600 después), las ventanas de daño y guardia (hasta 3
 * frames después de cada golpe) y la fila siguiente al final de la ejecución (cortada, cadena). Por eso un movimiento puede quedar
 * pendiente cuando ya ha empezado otro: se sigue calculando en segundo plano (hasta VFD_NMOV por hueco) y visor_fd_ultimo() publica
 * siempre el más nuevo. Definiciones (todas de framedata.py, en el mismo orden de evaluación):
 *   ejecución   filas seguidas con la misma acción en curso; empieza otra si cambia, si fa vuelve atrás o tras un frame sin fila.
 *   kk          frames de la acción sin los parones (misma acción, fa y temporizadores del golpe que en f − 1, con vel ≠ 0).
 *   arranque    kk del primer frame con la caja activa (g_activo) y g_aturd ≠ 0; activos = la suma de esos tramos (en kk).
 *   total       kk[libre − 1], libre = primer frame ≥ f0 + 1 con el bit «libre»; recuperación = total − último activo.
 *   cortada     el propio luchador recibe un golpe (cambia su n_recib) y la acción acaba en ese frame o el siguiente (en kk), o lo
 *               agarran (la fila siguiente lleva una acción ≥ 0x1000): sin total ni ventaja.
 *   cadena      la ejecución siguiente empieza justo detrás, es un ataque (bits 0xC0000000 de +0x128 en su primera fila) y el
 *               atacante aún no había estado libre: sin total ni ventaja.
 *   ataque      la primera fila lleva esos bits o hay caja activa en algún frame: solo entonces se publica (como la tabla).
 *   golpes      en cada frame de la ejecución y por cada rival (luchadores principales: sin el bit 0x01000000 de +0x0 en su primera
 *               fila): cambio de n_recib (bloqueo si +0x12C lleva 0x02000000, golpe si 0x04000000), agarre (pasa a una acción
 *               ≥ 0x1000) o «daño» (le baja la vida sin golpe anotado, fuera de los 3 frames siguientes a uno anotado).
 *   daño/guardia vida perdida en [f, f + 3] y guardia en [f, f + 3], acotadas por el golpe siguiente del mismo rival.
 *   ventaja     primer frame libre del rival del último golpe (desde el frame siguiente) − libre del atacante.
 *   aturd       g_aturd de la primera fila con la caja activa (o de la primera de la acción), si el movimiento tocó.
 * Las ejecuciones que empiezan antes del primer frame libre del luchador en el combate (la presentación) no cuentan.
 * Diferencias con framedata.py (ver el informe de T7.11 V3): un salto de frames o un frame sin combate (f->n = 0) reinicia el combate
 * (framedata.py no reinicia dentro de un mismo volcado: solo cambia algo con volcados de varios combates). La notación (nota) es
 * nueva: la última pulsación (B, A, Y, X, Z en ent_nueva) de los 20 frames anteriores que no haya usado otro ataque del hueco, con la
 * dirección de ent (ya en espejo) en ese frame, o «j.» si el luchador estaba en el aire (y − suelo > 0,5).
 * C99 puro, sin nada del juego ni del host; solo lee VisorFrame. Coste: unas pocas decenas de operaciones por luchador y frame. */
#include <stdlib.h>
#include <string.h>

#include "os/visor_fd.h"
#include "visor_fd_interno.h"

#define NADA VISOR_FD_NADA
#define VFD_LIM_LIBRE 600     /* first_free(…, limit=600) de framedata.py */
/* RKO (24/10/26 21:55) — T7.11 (R): VFD_NMOV 8 → 32. Un movimiento que golpea sigue abierto hasta el primer frame libre del rival (o 600
 * frames), así que en un combo de 8 ejecuciones que golpean sin que el rival quede libre (el de la ejecución en curso + 7 en segundo
 * plano) el más viejo se cerraba «con lo que se sepa»: ventaja, derribo e inactivo a VISOR_FD_NADA donde framedata.py da cifras
 * (build/t711/rev/neg/sint.py combo 8: 1 de 8 distinta; combo 10: 3). Con 32, ~210 KB por VisorFd. */
#define VFD_NMOV 32           /* movimientos por hueco a la vez: el de la ejecución en curso y los que acaban en segundo plano */
#define VFD_NPULS 8           /* pulsaciones recordadas por hueco */
#define VFD_VENT_PULS 20u     /* frames hacia atrás en que se busca la pulsación que provocó el movimiento */
#define VFD_BOTONES 0x6230u   /* B 0x10, A 0x20, Y 0x200, X 0x2000, Z 0x4000 (fd_entradas.py) */

enum { BUSCA, HALLADO, NUNCA };
enum { EV_NADA = -1 }; /* los demás tipos de golpe son VFD_RES_GOLPE, _BLOQUEO, _OTRO («?»), _AGARRE y _DANO */

typedef struct Fila {  /* lo que framedata.py mira de la fila f − 1 de un luchador */
    int32_t curso, fa, vel, g_espera, g_dur, vida, guardia;
    uint32_t n_recib;
} Fila;

typedef struct Ventana {  /* daño y guardia de los golpes a un rival (por movimiento) */
    unsigned char hay, abierta, hay_anillo;
    uint32_t f;           /* frame del último golpe a este rival */
    uint32_t anillo;      /* hasta este frame no cuenta un «daño» (golpe anotado en f → f … f + 3) */
    int32_t v0, g0, vmin, gmin;
} Ventana;

typedef struct Mov {
    int usado, ataque, terminada, anulado; /* anulado: cortada o cadena (framedata.py pone free = None) */
    VisorFdMov pub;
    uint32_t f0, f1;
    int32_t act, c, kk_f1;           /* c = kk del último frame procesado */
    int run_on, arr_ok;              /* tramos activos (runs() de framedata.py, con claves kk) */
    int32_t run_ini, run_prev, arranque, activos, ult_activo;
    int src_ok;
    int32_t src_aturd, r0_aturd;     /* g_aturd de la primera fila con caja activa / de la primera fila */
    int own_ok;
    int32_t kk_own;
    int libre;                       /* BUSCA/HALLADO/NUNCA: primer frame libre del atacante */
    uint32_t libre_f;
    int32_t total, cadena;
    int cortada;
    int n_ev, kinds, todos_propios, ult_tipo, ult_rival;
    uint32_t ult_f;
    int32_t primer_k, ult_hit, ult_block, dano, guardia;
    Ventana v[VISOR_NSLOT];
    int rl, derribo;                 /* primer frame libre del rival tras el último golpe */
    uint32_t rl_f;
    int hay_puls;
    uint32_t puls_f;
} Mov;

typedef struct Puls { uint32_t f, ent, nueva; int aire; } Puls;

typedef struct Hueco {
    int presente;                    /* tenía fila en el frame anterior */
    Fila p;
    int visto, principal;
    int primero;                     /* BUSCA/HALLADO/NUNCA: primer frame libre del combate */
    uint32_t primero_f;
    int ej, ej_mov;                  /* hay ejecución en curso; su Mov (−1 si no cuenta) */
    Mov m[VFD_NMOV];
    int vis;                         /* Mov que se publica (−1: el último ya cerrado, copiado en ultimo) */
    VisorFdMov ultimo;
    Puls puls[VFD_NPULS];
    int npuls, hay_consumida;
    uint32_t consumida;
} Hueco;

struct VisorFd {
    Hueco h[VISOR_NSLOT];
    int hay_ult, activo;
    uint32_t ult_frame;
    VisorFdCierre cb;
    void* ctx;
};

static const VisorFdMov vfd_vacio;

VisorFd* visor_fd_nuevo(void) {
    VisorFd* s = (VisorFd*)calloc(1, sizeof(VisorFd));
    int h;

    if (!s) return NULL;
    for (h = 0; h < VISOR_NSLOT; h++) s->h[h].vis = s->h[h].ej_mov = -1;
    return s;
}

void visor_fd_libera(VisorFd* s) { free(s); }

void visor_fd_al_cerrar(VisorFd* s, VisorFdCierre cb, void* ctx) {
    if (!s) return;
    s->cb = cb;
    s->ctx = ctx;
}

const VisorFdMov* visor_fd_ultimo(const VisorFd* s, int h) {
    if (!s || h < 0 || h >= VISOR_NSLOT) return &vfd_vacio;
    return &s->h[h].ultimo;
}

/* ---- notación ---- */

static void vfd_nota(char* out, const Puls* p) {
    /* fd_entradas.py: {0:5, 1:6, 2:4, 4:8, 8:2, 9:3, 10:1, 5:9, 6:7} y, si no, el valor en hexadecimal */
    static const struct { uint32_t b; char c; } bot[] = {{0x10, 'B'}, {0x20, 'A'}, {0x200, 'Y'}, {0x2000, 'X'}, {0x4000, 'Z'}};
    static const char dir[16] = {'5', '6', '4', '3', '8', '9', '7', '7', '2', '3', '1', 'b', 'c', 'd', 'e', 'f'};
    size_t n = 0, i;

    if (p->aire) out[n++] = 'j', out[n++] = '.';
    else out[n++] = dir[p->ent & 0xF];
    for (i = 0; i < sizeof bot / sizeof bot[0]; i++)
        if (p->nueva & bot[i].b) out[n++] = bot[i].c;
    out[n] = '\0';
}

/* la última pulsación de [g − 20, g] que no haya usado otro ataque del hueco */
static void vfd_elige_puls(Hueco* u, Mov* m, uint32_t g) {
    int i;

    m->hay_puls = 0;
    m->pub.nota[0] = '\0';
    for (i = 0; i < u->npuls && i < VFD_NPULS; i++) {
        const Puls* p = &u->puls[i];

        if (p->f > g || p->f + VFD_VENT_PULS < g) continue;
        if (u->hay_consumida && p->f <= u->consumida) continue;
        if (!m->hay_puls || p->f > m->puls_f) {
            m->hay_puls = 1;
            m->puls_f = p->f;
            vfd_nota(m->pub.nota, p);
        }
    }
}

/* ---- publicación y cierre ---- */

static int vfd_ventanas_abiertas(const Mov* m) {
    int r;

    for (r = 0; r < VISOR_NSLOT; r++)
        if (m->v[r].abierta) return 1;
    return 0;
}

static int vfd_libre_ok(const Mov* m) { return m->terminada && !m->anulado && m->libre == HALLADO; }

static int vfd_principal(const Mov* m) {  /* «main» de framedata.py: agarre > golpe > bloqueo; si no, el tipo del último */
    if (m->kinds & (1 << VFD_RES_AGARRE)) return VFD_RES_AGARRE;
    if (m->kinds & (1 << VFD_RES_GOLPE)) return VFD_RES_GOLPE;
    if (m->kinds & (1 << VFD_RES_BLOQUEO)) return VFD_RES_BLOQUEO;
    return m->ult_tipo;
}

static int vfd_api_final(const Mov* m) {
    if (!m->terminada || (!m->anulado && m->libre == BUSCA) || vfd_ventanas_abiertas(m)) return 0;
    return !(m->n_ev && vfd_libre_ok(m)) || m->rl != BUSCA;
}

static int vfd_todo_final(const Mov* m) {
    if (!m->terminada || (!m->anulado && m->libre == BUSCA) || vfd_ventanas_abiertas(m)) return 0;
    return !m->n_ev || m->rl != BUSCA;
}

static void vfd_publica(Mov* m) {
    VisorFdMov* p = &m->pub;
    int res;

    p->valido = 1;
    p->frame_ini = m->f0;
    p->accion = m->act;
    p->arranque = m->arr_ok ? m->arranque : NADA;
    p->activos = m->terminada ? m->activos : NADA;
    p->recuperacion = (vfd_libre_ok(m) && m->arr_ok) ? m->total - m->ult_activo : NADA;
    p->ventaja = (vfd_libre_ok(m) && m->n_ev && m->rl == HALLADO) ? (int32_t)(m->rl_f - m->libre_f) : NADA;
    res = m->n_ev ? vfd_principal(m) : VFD_RES_AIRE;
    p->golpeo = res == VFD_RES_GOLPE || res == VFD_RES_AGARRE || res == VFD_RES_DANO;
    p->bloqueado = res == VFD_RES_BLOQUEO;
    p->dano = (m->n_ev && m->terminada && !vfd_ventanas_abiertas(m)) ? m->dano : NADA;
    p->aturd = (m->n_ev && (m->src_ok || m->terminada)) ? (m->src_ok ? m->src_aturd : m->r0_aturd) : NADA;
    p->en_curso = !vfd_api_final(m);
}

static void vfd_cierra(VisorFd* s, int h, int idx) {
    Hueco* u = &s->h[h];
    Mov* m = &u->m[idx];
    VisorFdExtra x;

    vfd_publica(m);
    if (m->ataque && s->cb) {
        memset(&x, 0, sizeof x);
        x.total = vfd_libre_ok(m) ? m->total : NADA;
        x.cadena = m->cadena;
        x.resultado = m->cortada ? VFD_RES_CORTADA : m->n_ev ? vfd_principal(m) : VFD_RES_AIRE;
        x.propio = m->n_ev ? m->todos_propios : 1;
        x.primer_golpe = m->n_ev ? m->primer_k : NADA;
        x.guardia_rival = m->n_ev ? m->guardia : NADA;
        x.hitstun = m->n_ev ? m->ult_hit : NADA;
        x.blockstun = m->n_ev ? m->ult_block : NADA;
        x.inactivo = (m->n_ev && m->rl == HALLADO) ? (int32_t)(m->rl_f - m->ult_f) : NADA;
        x.derribo = (m->n_ev && m->rl == HALLADO) ? m->derribo : NADA;
        x.g_aturd = m->src_ok ? m->src_aturd : m->r0_aturd;
        x.dur = (int32_t)(m->f1 - m->f0 + 1u);
        x.n_golpes = m->n_ev;
        x.visible_al_cerrar = u->vis == idx;
        s->cb(s->ctx, h, &m->pub, &x);
    }
    if (u->vis == idx) {
        u->ultimo = m->pub;
        u->vis = -1;
    }
    if (u->ej_mov == idx) u->ej_mov = -1;
    m->usado = 0;
}

/* fin de la ejecución en f1 (ya puesto); after = la fila f1 + 1 si existe (NULL si no) */
static void vfd_fin_ejecucion(Hueco* u, int idx, const VisorLuchador* after) {
    Mov* m = &u->m[idx];

    m->terminada = 1;
    if (m->run_on) {
        m->activos += m->run_prev - m->run_ini + 1;
        m->ult_activo = m->run_prev;
        m->run_on = 0;
    }
    m->cortada = (m->own_ok && m->kk_f1 - m->kk_own <= 1) || (m->act < 0x1000 && after && after->curso >= 0x1000);
    /* cadena: la siguiente es un ataque y el atacante no estuvo libre hasta ella incluida (free None o free > nxt[0]) */
    if (after && after->curso >= 0 && (after->f128 & 0xC0000000u) && (m->cortada || m->libre != HALLADO)) m->cadena = after->curso;
    m->anulado = m->cortada || m->cadena != NADA;
    if (!m->ataque) {   /* no es un ataque: framedata.py no lo pone en la tabla */
        m->usado = 0;
        if (u->ej_mov == idx) u->ej_mov = -1;
    }
}

/* cierra con lo que se sepa (fin del combate o falta de sitio): lo que se buscaba ya no aparecerá */
static void vfd_fuerza(VisorFd* s, int h, int idx, uint32_t ult) {
    Hueco* u = &s->h[h];
    Mov* m = &u->m[idx];
    int r;

    if (!m->terminada) {
        m->f1 = ult;
        m->kk_f1 = m->c;
        vfd_fin_ejecucion(u, idx, NULL);
        if (!m->usado) return;
    }
    if (m->libre == BUSCA) m->libre = NUNCA;
    if (m->rl == BUSCA) m->rl = NUNCA;
    for (r = 0; r < VISOR_NSLOT; r++) {
        Ventana* v = &m->v[r];

        if (!v->abierta) continue;
        m->dano += v->v0 - v->vmin > 0 ? v->v0 - v->vmin : 0;
        m->guardia += v->g0 - v->gmin > 0 ? v->g0 - v->gmin : 0;
        v->abierta = 0;
    }
    vfd_cierra(s, h, idx);
}

static void vfd_reinicia(VisorFd* s) {
    int h, i;

    for (h = 0; h < VISOR_NSLOT; h++) {
        Hueco* u = &s->h[h];

        for (i = 0; i < VFD_NMOV; i++)
            if (u->m[i].usado) vfd_fuerza(s, h, i, s->ult_frame);
        u->vis = -1;
        u->presente = u->visto = u->principal = u->ej = 0;
        u->ej_mov = -1;
        u->primero = BUSCA;
        u->npuls = u->hay_consumida = 0;
    }
    s->activo = 0;
}

/* ---- un frame ---- */

/* golpes de la ejecución (solo con en_ej) y ventanas de daño y guardia en el frame g */
static void vfd_golpes(VisorFd* s, int h, Mov* m, const VisorLuchador* const* fila, uint32_t g, int en_ej) {
    const VisorLuchador* L = fila[h];
    int r;

    for (r = 0; r < VISOR_NSLOT; r++) {
        const Hueco* ur = &s->h[r];
        const VisorLuchador* b = fila[r];
        Ventana* v = &m->v[r];
        int tipo = EV_NADA, propio = 1;

        if (r == h) continue;
        if (en_ej && L && b && ur->presente && ur->visto && ur->principal) {
            const Fila* a = &ur->p;

            if (a->n_recib != b->n_recib) {
                tipo = (b->f12c & 0x02000000u) ? VFD_RES_BLOQUEO : (b->f12c & 0x04000000u) ? VFD_RES_GOLPE : VFD_RES_OTRO;
                propio = b->golpe_recib == L->g_num && L->g_num != 0;
                v->hay_anillo = 1;
                v->anillo = g + 3u;
            } else if (b->curso >= 0x1000 && a->curso < 0x1000) {
                tipo = VFD_RES_AGARRE;
            } else if (b->vida < a->vida && !(v->hay_anillo && g <= v->anillo)) {
                tipo = VFD_RES_DANO;
            }
        }
        if (v->abierta) {
            if (b && g <= v->f + 3u) {
                if (b->vida < v->vmin) v->vmin = b->vida;      /* la vida, hasta el frame del golpe siguiente incluido */
                if (tipo == EV_NADA && b->guardia < v->gmin) v->gmin = b->guardia;  /* la guardia, hasta el anterior */
            }
            if (tipo != EV_NADA || g >= v->f + 3u) {
                m->dano += v->v0 - v->vmin > 0 ? v->v0 - v->vmin : 0;
                m->guardia += v->g0 - v->gmin > 0 ? v->g0 - v->gmin : 0;
                v->abierta = 0;
            }
        }
        if (tipo == EV_NADA) continue;
        {
            const Fila* a = &ur->p;
            int junto = v->hay && g <= v->f + 4u;  /* f − 1 ≤ fin de la ventana del anterior: parte del mínimo que dejó */

            v->v0 = junto ? v->vmin : a->vida;
            v->g0 = junto ? v->gmin : a->guardia;
            v->vmin = b->vida;
            v->gmin = b->guardia;
            v->f = g;
            v->hay = v->abierta = 1;
        }
        if (m->n_ev++ == 0) m->primer_k = m->c, m->todos_propios = 1;
        m->kinds |= 1 << tipo;
        if (!propio) m->todos_propios = 0;
        m->ult_tipo = tipo;
        m->ult_rival = r;
        m->ult_f = g;
        m->ult_hit = b->hitstun;
        m->ult_block = b->blockstun;
        m->rl = BUSCA;
        m->derribo = (b->f128 & 0x40000u) != 0;
    }
}

static void vfd_mov_frame(VisorFd* s, int h, Mov* m, const VisorLuchador* const* fila, uint32_t g, int en_ej, int parado) {
    Hueco* u = &s->h[h];
    const VisorLuchador* L = fila[h];
    int32_t c_antes = m->c;

    if (en_ej || m->libre == BUSCA) {
        if (g == m->f0 || !parado) m->c++;
    }
    if (en_ej) {
        int golpea = L->g_activo && L->g_aturd != 0;

        if (L->g_activo) {
            if (!m->src_ok) m->src_ok = 1, m->src_aturd = L->g_aturd;
            if (!m->ataque) {   /* ataque por la caja: desde ahora es el que se publica */
                m->ataque = 1;
                u->vis = (int)(m - u->m);
                if (m->hay_puls) u->hay_consumida = 1, u->consumida = m->puls_f;
            }
        }
        if (golpea && !m->run_on) {
            m->run_on = 1;
            m->run_ini = m->c;
            if (!m->arr_ok) m->arr_ok = 1, m->arranque = m->c;
        }
        if (!golpea && m->run_on) {
            m->activos += m->run_prev - m->run_ini + 1;
            m->ult_activo = m->run_prev;
            m->run_on = 0;
        }
        m->run_prev = m->c;
        if (!m->own_ok && u->presente && L->n_recib != u->p.n_recib) m->own_ok = 1, m->kk_own = m->c;
    }
    vfd_golpes(s, h, m, fila, g, en_ej);
    /* primer frame libre del atacante: f0 + 1 … f0 + 600, sin huecos */
    if (m->libre == BUSCA && g > m->f0) {
        if (!L) m->libre = NUNCA;
        else if (L->libre) m->libre = HALLADO, m->libre_f = g, m->total = c_antes;  /* kk[libre − 1] */
        else if (g >= m->f0 + VFD_LIM_LIBRE) m->libre = NUNCA;
    }
    /* primer frame libre del rival del último golpe: f + 1 … f + 600 (derribo: bit 0x40000 de +0x128 hasta entonces) */
    if (m->n_ev && m->rl == BUSCA && g > m->ult_f) {
        const VisorLuchador* R = fila[m->ult_rival];

        if (!R) m->rl = NUNCA;
        else if (R->libre) m->rl = HALLADO, m->rl_f = g;
        else {
            if (R->f128 & 0x40000u) m->derribo = 1;
            if (g >= m->ult_f + VFD_LIM_LIBRE) m->rl = NUNCA;
        }
    }
}

static int vfd_nuevo_mov(VisorFd* s, int h, uint32_t g) {
    Hueco* u = &s->h[h];
    int i, viejo = -1;

    for (i = 0; i < VFD_NMOV; i++) {
        if (!u->m[i].usado) return i;
        if (i != u->ej_mov && (viejo < 0 || u->m[i].f0 < u->m[viejo].f0)) viejo = i;
    }
    if (viejo < 0) return -1;
    vfd_fuerza(s, h, viejo, g - 1u);  /* sin sitio: el más antiguo se cierra con lo que se sepa */
    return viejo;
}

static void vfd_hueco(VisorFd* s, int h, const VisorLuchador* const* fila, uint32_t g) {
    Hueco* u = &s->h[h];
    const VisorLuchador* L = fila[h];
    int nueva = 0, parado = 0, hecho = -1, i;

    if (L) {
        if (!u->visto) {
            u->visto = 1;
            u->principal = !(L->f0 & 0x01000000u);
            if (L->libre) u->primero = HALLADO, u->primero_f = g;
        } else if (u->primero == BUSCA) {
            if (!u->presente) u->primero = NUNCA;   /* un hueco antes de estar libre: framedata.py ya no cuenta nada */
            else if (L->libre) u->primero = HALLADO, u->primero_f = g;
        }
        nueva = !u->presente || L->curso != u->p.curso || L->fa < u->p.fa;
        parado = u->presente && L->curso == u->p.curso && L->fa == u->p.fa && L->vel != 0 && L->g_espera == u->p.g_espera &&
                 L->g_dur == u->p.g_dur;
        if (L->ent_nueva & VFD_BOTONES) {
            Puls* p = &u->puls[u->npuls % VFD_NPULS];

            p->f = g;
            p->ent = L->ent;
            p->nueva = L->ent_nueva;
            p->aire = L->y - L->suelo > 0.5f;
            u->npuls++;
            if (u->npuls >= 2 * VFD_NPULS) u->npuls -= VFD_NPULS;
        }
    }
    /* la ejecución en curso acaba en g − 1: su frame g ya es «después» (libre, ventanas) y la fila g decide cortada y cadena */
    if (u->ej && (!L || nueva)) {
        int idx = u->ej_mov;

        u->ej = 0;
        u->ej_mov = -1;
        if (idx >= 0) {
            Mov* m = &u->m[idx];

            m->f1 = g - 1u;
            m->kk_f1 = m->c;
            vfd_mov_frame(s, h, m, fila, g, 0, parado);
            vfd_fin_ejecucion(u, idx, (L && u->presente) ? L : NULL);
            hecho = idx;
        }
    }
    /* los que acaban en segundo plano */
    for (i = 0; i < VFD_NMOV; i++)
        if (u->m[i].usado && i != hecho && i != u->ej_mov) vfd_mov_frame(s, h, &u->m[i], fila, g, 0, parado);
    /* la ejecución que sigue */
    if (u->ej && u->ej_mov >= 0) vfd_mov_frame(s, h, &u->m[u->ej_mov], fila, g, 1, parado);
    /* una ejecución nueva empieza en g */
    if (L && nueva) {
        u->ej = 1;
        u->ej_mov = -1;
        if (L->curso >= 0 && u->primero == HALLADO && u->primero_f <= g) {
            int idx = vfd_nuevo_mov(s, h, g);

            if (idx >= 0) {
                Mov* m = &u->m[idx];

                memset(m, 0, sizeof *m);
                m->usado = 1;
                m->f0 = g;
                m->act = L->curso;
                m->r0_aturd = L->g_aturd;
                m->cadena = NADA;
                m->libre = BUSCA;
                m->rl = NUNCA;
                vfd_elige_puls(u, m, g);
                u->ej_mov = idx;
                if (L->f128 & 0xC0000000u) {   /* ataque desde la primera fila */
                    m->ataque = 1;
                    u->vis = idx;
                    if (m->hay_puls) u->hay_consumida = 1, u->consumida = m->puls_f;
                }
                vfd_mov_frame(s, h, m, fila, g, 1, parado);
            }
        }
    }
}

void visor_fd_paso(VisorFd* s, const VisorFrame* f) {
    const VisorLuchador* fila[VISOR_NSLOT];
    int h, i;

    if (!s || !f) return;
    if (s->hay_ult) {
        if (f->frame == s->ult_frame) return;   /* el mismo frame otra vez (la pausa del visor repinta) */
        if (s->activo && (f->n <= 0 || f->frame != s->ult_frame + 1u)) vfd_reinicia(s);
    }
    s->hay_ult = 1;
    s->ult_frame = f->frame;
    if (f->n <= 0) return;
    s->activo = 1;
    memset(fila, 0, sizeof fila);
    for (i = 0; i < f->n && i < VISOR_NSLOT; i++)
        if (f->l[i].hueco >= 0 && f->l[i].hueco < VISOR_NSLOT) fila[f->l[i].hueco] = &f->l[i];
    for (h = 0; h < VISOR_NSLOT; h++) vfd_hueco(s, h, fila, f->frame);
    for (h = 0; h < VISOR_NSLOT; h++) {
        Hueco* u = &s->h[h];

        for (i = 0; i < VFD_NMOV; i++) {
            Mov* m = &u->m[i];

            if (!m->usado) continue;
            if (m->terminada && vfd_todo_final(m)) vfd_cierra(s, h, i);
            else if (m->ataque) vfd_publica(m);
        }
        if (u->vis >= 0) u->ultimo = u->m[u->vis].pub;
    }
    /* la fila de cada luchador pasa a ser «la anterior» cuando ya la han mirado todos */
    for (h = 0; h < VISOR_NSLOT; h++) {
        Hueco* u = &s->h[h];
        const VisorLuchador* L = fila[h];

        u->presente = L != NULL;
        if (!L) continue;
        u->p.curso = L->curso;
        u->p.fa = L->fa;
        u->p.vel = L->vel;
        u->p.g_espera = L->g_espera;
        u->p.g_dur = L->g_dur;
        u->p.vida = L->vida;
        u->p.guardia = L->guardia;
        u->p.n_recib = L->n_recib;
    }
}
