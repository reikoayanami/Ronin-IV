/* RKO (24/10/26 20:59) — T7.11: lectura del estado de los luchadores (contrato en visor_data.h). Esqueleto del orquestador: no lee nada todavía;
 * lo sustituye el agente de los datos (V1), que mueve aquí la lectura de framedata.c. */
/* RKO (24/10/26 21:03) — T7.11 (V1): la lectura de framedata.c (T5.68), movida aquí tal cual: mismas direcciones, mismas comprobaciones de
 * puntero (fd_ok → vd_ok) y la misma geometría con floats del PC, con las mismas expresiones y en el mismo orden de operaciones (el
 * port compila con -ffp-contract=off), para que el TSV de SCON4_FRAMEDATA, que ahora solo formatea un VisorFrame, salga igual byte a
 * byte. SOLO LECTURA: no escribe en la RAM de consola ni llama a nada del juego. Se puede llamar cada frame con el visor abierto: el
 * coste está medido en el informe de T7.11 (V1). */
#include <string.h>

#include "game/sdk.h"
#include "os/visor_data.h"

#define VD_FRAME   0x80223460u   /* GameState+0x34: frames lógicos (handle_controller_inputs) */
#define VD_SCENE   0x80223470u   /* GameState+0x44: escena del bucle de main (6 = combate, 7 = misión) */
#define VD_CHR     0x802283F8u   /* GameCfg (0x802261D8) + 0x2220: ChrP* por hueco (12) */
#define VD_NAMES   0x80208800u   /* 42 punteros a los nombres cortos de los personajes (chr_file.c) */
/* las cajas de golpe usan como matriz (+0x4 de la caja) la cabecera de GameState (0x8022342C), que es la identidad */

/* dirección de MEM1 con n bytes legibles (un luchador a medio crear no aborta) */
static int vd_ok(u32 a, u32 n) { return a >= 0x80000000u && a < 0x81800000u && n <= 0x81800000u - a; }
static u32 vd_u32(u32 a) { return vd_ok(a, 4) ? DP(gu32, a)->v : 0; }
static s32 vd_s32(u32 a) { return (s32)vd_u32(a); }
static f32 vd_f32(u32 a) { return vd_ok(a, 4) ? DP(gf32, a)->v : 0.0f; }

/* v = M·p con la matriz 3×4 de HSD (filas de 0x10 B) en la RAM de consola; 0 si la matriz no se puede leer (v sin tocar) */
static int vd_mtx(u32 m, const f32* p, f32* v) {
    int i;

    if (!vd_ok(m, 0x30)) return 0;
    for (i = 0; i < 3; i++) {
        u32 r = m + 0x10u * (u32)i;

        v[i] = vd_f32(r) * p[0] + vd_f32(r + 4) * p[1] + vd_f32(r + 8) * p[2] + vd_f32(r + 0xC);
    }
    return 1;
}

/* el nodo de cajas (c+0x168) o de esferas (c+0x16C): su tabla de n entradas de 0x40 B; 0 si no es válido */
static int vd_nodo(u32 node, s32* n, u32* tab) {
    *n = vd_s32(node + 0x34);
    *tab = vd_u32(node + 0x3C);
    return vd_ok(node, 0x40) && *n > 0 && *n <= 0x40 && vd_ok(*tab, (u32)*n * 0x40u);
}

/* Cajas de golpe ocupadas (bits 0-1 de +0x0 a 0) del nodo c+0x168 (create_hitbox, battle.c): p0 = +0x20 (posición del frame anterior)
 * y p1 = +0x30 (la actual), las dos por la matriz +0x4 (la cabecera de GameState, como hace fn_80069D00 con la cápsula); si la matriz
 * no se puede leer, tal cual. Radio < 0 = caja de distancia (fn_8003C7DC). */
static void vd_cajas(VisorLuchador* l, u32 c) {
    s32 n, i;
    u32 tab;

    if (!vd_nodo(vd_u32(c + 0x168), &n, &tab)) return;
    l->cajas_nodo = 1;
    for (i = 0; i < n; i++) {
        u32 e = tab + 0x40u * (u32)i, w = vd_u32(e);
        f32 p[3], q[3];
        VisorCaja* b;
        int k;

        if (w & 3) continue;
        b = &l->cajas[l->n_cajas++];
        b->i = i;
        b->flags = w;
        b->hueso = vd_s32(e + 8);
        b->radio = vd_f32(e + 0x2C);
        for (k = 0; k < 3; k++) {
            p[k] = vd_f32(e + 0x20 + 4u * (u32)k);
            q[k] = vd_f32(e + 0x30 + 4u * (u32)k);
        }
        if (!vd_mtx(vd_u32(e + 4), p, b->p0) || !vd_mtx(vd_u32(e + 4), q, b->p1)) {
            for (k = 0; k < 3; k++) b->p0[k] = p[k], b->p1[k] = q[k];
        }
    }
}

/* Esferas de recepción activas del nodo c+0x16C (las prueba fn_8006B114 contra cada caja de golpe; fn_8003D2D4 las desactiva por hueso
 * con el bit 0, que aquí solo se cuentan): tipo 4 con el bit 0x800, la traslación de la matriz +0x4; si no, +0x20 por ella (o tal
 * cual) y, con el tipo 8 (cápsula), también +0x30. El bit 0x10000 (radio escalado por la matriz) no se aplica. */
static void vd_esferas(VisorLuchador* l, u32 c) {
    s32 n, i;
    u32 tab;

    if (!vd_nodo(vd_u32(c + 0x16C), &n, &tab)) return;
    l->esferas_nodo = 1;
    for (i = 0; i < n; i++) {
        u32 e = tab + 0x40u * (u32)i, w = vd_u32(e), m = vd_u32(e + 4);
        f32 p[3];
        VisorEsfera* s;
        int k;

        if (w & 3) {
            l->esferas_off++;
            continue;
        }
        s = &l->esferas[l->n_esferas++];
        s->i = i;
        s->flags = w;
        s->hueso = vd_s32(e + 8);
        s->radio = vd_f32(e + 0x2C);
        if ((w & 4) && (w & 0x800) && vd_ok(m, 0x30)) {
            s->c0[0] = vd_f32(m + 0xC);
            s->c0[1] = vd_f32(m + 0x1C);
            s->c0[2] = vd_f32(m + 0x2C);
        } else {
            for (k = 0; k < 3; k++) p[k] = vd_f32(e + 0x20 + 4u * (u32)k);
            if (!vd_mtx(m, p, s->c0)) for (k = 0; k < 3; k++) s->c0[k] = p[k];
            if (w & 8) {
                s->capsula = 1;
                for (k = 0; k < 3; k++) p[k] = vd_f32(e + 0x30 + 4u * (u32)k);
                if (!vd_mtx(m, p, s->c1)) for (k = 0; k < 3; k++) s->c1[k] = p[k];
            }
        }
    }
}

/* nombre corto del personaje (lbl_80208800[pj]) como lo escribe el TSV: hasta 8 caracteres, «?» por los no imprimibles; «?» entero
 * si no se puede leer (queda vacío si el nombre empieza por '\0') */
static void vd_nombre(char* dst, s32 id) {
    u32 s = (id >= 0 && id < 42) ? vd_u32(VD_NAMES + 4u * (u32)id) : 0;
    int k;

    if (!vd_ok(s, 1)) {
        dst[0] = '?', dst[1] = '\0';
        return;
    }
    for (k = 0; k < 8 && vd_ok(s + (u32)k, 1); k++) {
        char ch = *DP(char, s + (u32)k);

        if (ch == '\0') break;
        dst[k] = ch > ' ' && ch < 0x7F ? ch : '?';
    }
    dst[k] = '\0';
}

/* un luchador (c ya comprobado con vd_ok(c, 0xA08): todos los campos de abajo caen dentro) */
static void vd_luchador(VisorLuchador* l, int hueco, u32 c) {
    u32 mp = vd_u32(c + 0x114), n;

    memset(l, 0, sizeof *l);
    l->hueco = hueco;
    l->chr = c;
    l->pj = vd_s32(c + 0x1C);
    vd_nombre(l->nombre, l->pj);
    l->cpu = vd_s32(c + 0x10);
    l->vida = (s32)(vd_u32(c + 0x27C) - vd_u32(c + 0x260));
    l->vmax = vd_s32(c + 0x27C);
    l->ult_dano = vd_s32(c + 0x288);
    l->guardia = vd_s32(c + 0x294);
    l->gmax = vd_s32(c + 0x298);
    l->chakra = vd_s32(c + 0x28C);
    l->pedida = vd_s32(c + 0x23C);
    l->curso = vd_s32(c + 0x240);
    l->defecto = vd_s32(c + 0x248);
    l->mov = vd_s32(c + 0x250);
    l->fa = vd_s32(c + 0x258);
    l->vel = vd_s32(c + 0x238);
    l->anim = 0.0f;
    if (vd_ok(mp, 0x20)) l->anim = vd_f32(mp + 0xC) * 60.0f;
    l->x = vd_f32(c + 0x19C);
    l->y = vd_f32(c + 0x1A0);
    l->z = vd_f32(c + 0x1A4);
    l->suelo = vd_f32(c + 0x174);
    l->ang = vd_s32(c + 0x1B0);
    l->ent = vd_u32(c + 0x3BC) & 0xFFFF;
    l->ent_nueva = vd_u32(c + 0x3C0) >> 16;
    l->f0 = vd_u32(c);
    l->f128 = vd_u32(c + 0x128);
    l->f12c = vd_u32(c + 0x12C);
    l->f130 = vd_u32(c + 0x130);
    l->f138 = vd_u32(c + 0x138);
    l->f140 = vd_u32(c + 0x140);
    l->f148 = vd_u32(c + 0x148);
    l->f87c = vd_u32(c + 0x87C);
    l->libre = (l->f12c >> 28) & 1;
    l->g_espera = vd_s32(c + 0x2B0);
    l->g_dur = vd_s32(c + 0x2AC);
    l->g_fin = vd_s32(c + 0x2B4);
    l->g_activo = vd_s32(c + 0x15C) != -1;
    l->g_nuevo = (l->f148 >> 11) & 1;
    l->g_num = vd_s32(c + 0x8CC);
    l->g_dano = vd_s32(c + 0x2BC);
    l->g_aturd = vd_s32(c + 0x2C8);
    l->g_guardia = vd_s32(c + 0x29C);
    l->g_ang = vd_s32(c + 0x2C0);
    l->g_dir = vd_s32(c + 0x2B8);
    n = vd_u32(c + 0x950) & 0x1F;
    l->n_recib = n;
    l->golpe_recib = vd_s32(c + 0x8D0 + 4u * ((n - 1u) & 0x1F));
    l->hitstun = vd_s32(c + 0x2E4);
    l->blockstun = vd_s32(c + 0x2D8);
    l->suelo_espera = vd_s32(c + 0x2DC);
    l->guard12c = l->f12c & 3;
    l->guard87c = (l->f87c >> 4) & 1;
    vd_cajas(l, c);
    vd_esferas(l, c);
}

/* El estado que dejó la lógica del frame anterior (ver visor_data.h). Los luchadores van en el orden de los huecos y lo que queda de
 * l[] (de n a VISOR_NSLOT − 1) se deja a cero, para que nadie lea datos de un frame anterior. */
int visor_leer(VisorFrame* f) {
    int i, n = 0;

    f->frame = vd_u32(VD_FRAME) - 1u;
    f->escena = vd_s32(VD_SCENE);
    if (f->escena == 6 || f->escena == 7) {
        for (i = 0; i < VISOR_NSLOT; i++) {
            u32 c = vd_u32(VD_CHR + 4u * (u32)i);

            if (!vd_ok(c, 0xA08)) continue;
            vd_luchador(&f->l[n++], i, c);
        }
    }
    f->n = n;
    memset(&f->l[n], 0, (size_t)(VISOR_NSLOT - n) * sizeof f->l[0]);
    return n;
}

/* ================================================================== RKO (13/11/26 19:09) — T7.23 (A): la extensión (visor_data.h, VisorExtra) ==== */
#define VD_PROY_LISTAS 0x80243578u /* lbl_80243578: 5 listas de 0xC B (get_projectiles, eft_proj.c); +8 primer nodo */
#define VD_PROY_NODOS 256          /* tope del recorrido de una lista (una lista rota no cuelga) */

/* raíz cuadrada sin la libm del host (regla de T5.73: scon4-core no importa sqrtf): Newton desde una estimación por los bits; solo
 * para mostrar (el juego no la ve). 0 con x <= 0 o NaN. */
static f32 vd_raiz(f32 x) {
    union { f32 f; u32 u; } v;
    int k;

    if (!(x > 0.0f) || x > 3.0e38f) return x > 3.0e38f ? x : 0.0f;
    v.f = x;
    v.u = (v.u >> 1) + 0x1FC00000u;
    for (k = 0; k < 4; k++) v.f = 0.5f * (v.f + x / v.f);
    return v.f;
}

/* |M·(r, 0, 0)| sin la traslación (fn_80087EEC + PSVECMag): el radio con el bit 0x10000 */
static f32 vd_radio_escalado(u32 m, f32 r) {
    f32 a, b, c;

    if (!vd_ok(m, 0x30)) return r;
    a = vd_f32(m) * r, b = vd_f32(m + 0x10) * r, c = vd_f32(m + 0x20) * r;
    return vd_raiz(a * a + b * b + c * c);
}

/* Una caja del nodo de un proyectil, con la geometría del juego: esfera (4) como fn_8006AC80 (con el bit 0x800, la traslación de la
 * matriz +0x4; si no, +0x20 por ella; sin matriz, en el origen, como fn_800676DC); cápsula (8) como fn_80069D00 y fn_800676DC: p0 =
 * +0x20 por +0x4 y p1 = +0x30 tal cual con el bit 0x10000000 (lo deja ahí el propio juego: la posición del frame anterior, o la de
 * este si ya se probó contra alguien), por +0xC si existe y falta el 0x20000000, si no por +0x4; caja (0x10/0x20): las dos esquinas
 * +0x20 y +0x30 por +0x4 (se pinta su diagonal); segmento (0x200 sin 0x1C0): las traslaciones de +0x4 y +0xC. 0 si no tiene forma. */
static int vd_caja_proy(VisorProyCaja* b, u32 e, int i) {
    u32 w = vd_u32(e), m = vd_u32(e + 4), mc = vd_u32(e + 0xC);
    f32 p[3], q[3];
    int k;

    b->i = i;
    b->flags = w;
    b->hueso = vd_s32(e + 8);
    b->radio = vd_f32(e + 0x2C);
    b->choque = i == 1;
    for (k = 0; k < 3; k++) p[k] = vd_f32(e + 0x20 + 4u * (u32)k), q[k] = vd_f32(e + 0x30 + 4u * (u32)k);
    if (w & 4) {
        if ((w & 0x800) && vd_ok(m, 0x30)) {
            b->p0[0] = vd_f32(m + 0xC), b->p0[1] = vd_f32(m + 0x1C), b->p0[2] = vd_f32(m + 0x2C);
        } else if (m == 0) {
            b->p0[0] = b->p0[1] = b->p0[2] = 0.0f;
        } else if (!vd_mtx(m, p, b->p0)) {
            for (k = 0; k < 3; k++) b->p0[k] = p[k];
        }
        for (k = 0; k < 3; k++) b->p1[k] = b->p0[k];
    } else if (w & 8) {
        b->capsula = 1;
        if (m == 0 || !vd_mtx(m, p, b->p0)) {
            for (k = 0; k < 3; k++) b->p0[k] = p[k], b->p1[k] = q[k];
        } else if (w & 0x10000000) {
            for (k = 0; k < 3; k++) b->p1[k] = q[k];
        } else if (!((mc != 0 && !(w & 0x20000000)) ? vd_mtx(mc, q, b->p1) : vd_mtx(m, q, b->p1))) {
            for (k = 0; k < 3; k++) b->p1[k] = q[k];
        }
    } else if (w & 0x30) {
        b->capsula = 1;
        if (!vd_mtx(m, p, b->p0) || !vd_mtx(m, q, b->p1))
            for (k = 0; k < 3; k++) b->p0[k] = p[k], b->p1[k] = q[k];
        b->radio = 0.0f;
    } else if (!(w & 0x1C0) && (w & 0x200)) {
        b->capsula = 1;
        if (!vd_ok(m, 0x30) || !vd_ok(mc, 0x30)) return 0;
        b->p0[0] = vd_f32(m + 0xC), b->p0[1] = vd_f32(m + 0x1C), b->p0[2] = vd_f32(m + 0x2C);
        b->p1[0] = vd_f32(mc + 0xC), b->p1[1] = vd_f32(mc + 0x1C), b->p1[2] = vd_f32(mc + 0x2C);
    } else {
        return 0;
    }
    if ((w & 0x10000) && !(w & 0x200)) b->radio = vd_radio_escalado(m, b->radio);
    return 1;
}

/* un proyectil (o ya comprobado con vd_ok(o, 0x204)) */
static void vd_proy(VisorProy* p, u32 o, int lista, const VisorFrame* f) {
    u32 nodo = vd_u32(o + 0x58);
    s32 n, i;
    u32 tab;
    int k;

    memset(p, 0, sizeof *p);
    p->obj = o;
    p->lista = lista;
    p->dueno = vd_u32(o + 0x60);
    p->dueno_hueco = -1;
    for (k = 0; f != NULL && k < f->n; k++)
        if (f->l[k].chr == p->dueno) p->dueno_hueco = f->l[k].hueco;
    p->tipo = (s16)(vd_u32(o + 0xC4) >> 16);
    p->serie = vd_u32(o + 0xD0);
    p->estado = vd_s32(o + 0xB8);
    p->f0 = vd_u32(o);
    p->f10 = vd_u32(o + 0x10);
    p->f9c = vd_u32(o + 0x9C);
    p->interruptor = vd_s32(o + 0x18);
    p->dano = vd_s32(o + 0x20);
    p->aturd = vd_s32(o + 0x28);
    p->num = vd_u32(o + 0x2C);
    p->touch = p->aturd != 0 && p->interruptor != -1;
    p->golpea = p->touch && (p->f10 & 0x20) && !(p->f10 & 0x8000);
    p->pos[0] = vd_f32(o + 0x100), p->pos[1] = vd_f32(o + 0x104), p->pos[2] = vd_f32(o + 0x108);
    if (!vd_nodo(nodo, &n, &tab)) return;
    p->cajas_nodo = 1;
    for (i = 0; i < n; i++) {
        u32 e = tab + 0x40u * (u32)i;

        if (vd_u32(e) & 3) continue;
        if (p->n_cajas >= VISOR_MAX_CAJAS_PROY) {
            p->cajas_fuera++;
            continue;
        }
        if (vd_caja_proy(&p->cajas[p->n_cajas], e, i)) p->n_cajas++;
    }
    /* RKO (13/11/26 19:20) — T7.23 (A): con el golpe apagado (+0x18 = -1: recién creado, antes de fn_80109278) el +0x30 de la cápsula de barrido
     * (bit 0x10000000: tal cual) es lo que dejó el uso anterior del bloque, no la posición del frame anterior: fn_80109278(1) lo
     * rehace al encenderlo. Pintado tal cual salía una raya hasta el sitio del proyectil viejo (medido con Ino, build/t723/a/cap):
     * mientras esté apagado, la cápsula se queda en su punto de ahora. */
    if (p->interruptor == -1)
        for (k = 0; k < p->n_cajas; k++)
            if (p->cajas[k].capsula && (p->cajas[k].flags & 0x10000000u))
                p->cajas[k].p1[0] = p->cajas[k].p0[0], p->cajas[k].p1[1] = p->cajas[k].p0[1], p->cajas[k].p1[2] = p->cajas[k].p0[2];
}

/* Los proyectiles de las 5 listas, en el orden en que los recorre update_projectiles (lista 0-4, del más nuevo al más viejo). */
static void vd_proyectiles(VisorExtra* x, const VisorFrame* f) {
    int i;

    for (i = 0; i < 5; i++) {
        u32 n = vd_u32(VD_PROY_LISTAS + 0xCu * (u32)i + 8u), o;
        int vueltas = 0;

        while (vd_ok(n, 0xC) && (o = vd_u32(n)) != 1 && vueltas++ < VD_PROY_NODOS) {
            if (vd_ok(o, 0x204)) {
                if (x->n_proy < VISOR_MAX_PROY) vd_proy(&x->proy[x->n_proy++], o, i, f);
                else x->proy_fuera++;
            }
            n = vd_u32(n + 8);
        }
    }
}

/* ================================================================== RKO (13/11/26 19:12) — T7.23 (B): agarres (visor_data.h, VisorAgarre) ==== */
#define VD_AG_K       0x80278E08u /* lbl_80278E08 (doble, 0,1): rango = k · f de la entrada (throw_take, code_8005d4c8.c) */
#define VD_AG_ALTURA  0x80278ED0u /* lbl_80278ED0 (doble): margen de altura de los agarres aéreos (is_throw_connected) */
#define VD_AG_GS_C64  0x80224090u /* GameState (0x8022342C) + 0xC64: las entradas con 0x100000 solo valen con él ≠ 0 (fn_8005FE04) */
#define VD_AG_MAX_ENT 0x30        /* entradas de la tabla +0x54C (fn_8005FE04 recorre 48) */

static f64 vd_f64(u32 a) { return vd_ok(a, 8) ? DP(gf64, a)->v : 0.0; }
static u32 vd_u16(u32 a) { return vd_ok(a, 2) ? DP(gu16, a)->v : 0; } /* los pasos de 10 B de la cadena pueden ir a 2 B */

/* atan2(y, x) en unidades de 0x10000 por vuelta sin la libm del host (scon4-core no la importa): polinomio de atan en [0, 1] (error
 * < 1e-5 rad, ~0,1 unidades). MATH_atan2 del juego usa atan de MSL en doble y redondea: puede diferir en 1 unidad; solo cambia la
 * predicción justo en el borde de los ±20°. */
static s32 vd_atan2(f32 y, f32 x) {
    const f32 ax = x < 0.0f ? -x : x, ay = y < 0.0f ? -y : y;
    f32 z, z2, r;

    if (!(ax > 0.0f) && !(ay > 0.0f)) return 0;
    z = ax >= ay ? ay / ax : ax / ay;
    z2 = z * z;
    r = z * (0.9998660f + z2 * (-0.3302995f + z2 * (0.1801410f + z2 * (-0.0851330f + z2 * 0.0208351f)))); /* rad, en [0, π/4] */
    if (ay > ax) r = 1.5707963f - r;
    if (x < 0.0f) r = 3.1415927f - r;
    if (y < 0.0f) r = -r;
    r *= 65536.0f / 6.2831853f;
    return (s32)(r < 0.0f ? r - 0.5f : r + 0.5f);
}

/* traslación de mundo del JObj del hueco n del modelo de c (+0x110 → +0x3C, huecos de 0xB4 B, JObj en +0xA8; +0x50/+0x60/+0x70) */
static int vd_ag_hueso(u32 c, u32 n, f32* p) {
    u32 m = vd_u32(c + 0x110), t, j;

    if (!vd_ok(m, 0x40)) return 0;
    t = vd_u32(m + 0x3C);
    if (!vd_ok(t, (n + 1u) * 0xB4u)) return 0;
    j = vd_u32(t + n * 0xB4u + 0xA8u);
    if (!vd_ok(j, 0x74)) return 0;
    p[0] = vd_f32(j + 0x50), p[1] = vd_f32(j + 0x60), p[2] = vd_f32(j + 0x70);
    return 1;
}

/* get_distance_between_players(a, b): la menor distancia XZ del hueso 6 de a al 6 o al 3 de b (ble: con NaN gana la segunda). -1 si
 * algún hueso no se puede leer. */
static f32 vd_ag_dist(const f32* a6, const f32* b6, const f32* b3) {
    f32 dx = a6[0] - b6[0], dz = a6[2] - b6[2], d1, d2;

    d1 = vd_raiz(dx * dx + dz * dz);
    dx = a6[0] - b3[0], dz = a6[2] - b3[2];
    d2 = vd_raiz(dx * dx + dz * dz);
    return d1 <= d2 ? d1 : d2;
}

/* fn_8004189C(a, b, 0): ángulo de (a − objetivo) en XZ menos la orientación de a. El objetivo es b, salvo con el 0x14000 de a+0x150 y
 * sin 0x80008000 en a+0x128 (un acompañante: su dueño, ((a+0x974)+0x4)+0x0). Sin la rama de las repeticiones (GameCfg+0x8 &
 * 0x8000000C y fn_800D0E68, que es código del juego): en una repetición el juego mide contra el centro del escenario. */
static s32 vd_ag_ang(u32 a, u32 b) {
    u32 t = b, q;
    f32 vx, vz;

    if ((vd_u32(a + 0x150) & 0x14000) && !(vd_u32(a + 0x128) & 0x80008000u)) {
        q = vd_u32(vd_u32(a + 0x974) + 4);
        if (q != 0 && vd_ok(q, 4)) t = vd_u32(q);
    }
    vx = vd_f32(a + 0x19C) - vd_f32(t + 0x19C);
    vz = vd_f32(a + 0x1A4) - vd_f32(t + 0x1A4);
    return (s16)(u16)((u32)vd_atan2(vx, -vz) - vd_u32(a + 0x1B0));
}

/* ¿se puede agarrar b ahora? (las condiciones de is_throw_connected y throw_logic que solo miran a b, sin el tipo de la entrada) */
static int vd_ag_agarrable(u32 b) {
    u32 b128 = vd_u32(b + 0x128), b12c = vd_u32(b + 0x12C), b148 = vd_u32(b + 0x148);

    if (vd_s32(b + 0x868) != 0 || (vd_u32(b + 0x150) & 4)) return 0;
    if ((b128 & 0x40100000u) || (b12c & 0x06000000u)) return 0;
    if ((b128 & 0x10000000u) && !(b12c & 0x00040000u) && !(vd_u32(b + 0x138) & 0x8000)) return 0;
    if ((vd_u32(b + 0x854) & 0x20) || vd_s32(b + 0x2F0) != 0 || (vd_u32(b + 0x130) & 0x40000000u)) return 0;
    if (!(b148 & 0x00200000u) && (b148 & 0x00C00000u)) return 0;
    if ((b12c & 0x00400000u) && (!(b128 & 0x80000000u) || !(b128 & 0x00080000u))) return 1;
    if ((b128 & 0x80000000u) && (vd_u32(b + 0x138) & 0x8000)) return 1;
    if ((b128 & 0x80000000u) && vd_s32(b + 0x2B4) <= 0) return 0;
    return 1;
}

/* is_throw_connected(a, b) (code_80063284.c) con el agarre de la entrada e (flags s7, rango r) como si estuviera pedido, más las
 * puertas de throw_logic. Devuelve 1 / -1 / 0 como el juego y deja en *motivo el primer impedimento (VISOR_AG_*), en su orden. */
static int vd_ag_conecta(u32 a, u32 b, u32 s7, f32 r, f32 dist, s32 ang, uint8_t* motivo) {
    u32 a128 = vd_u32(a + 0x128), a12c = vd_u32(a + 0x12C), a148 = vd_u32(a + 0x148);
    u32 b128 = vd_u32(b + 0x128), b12c = vd_u32(b + 0x12C), b148 = vd_u32(b + 0x148);

    *motivo = VISOR_AG_NO_PUEDE;
    if ((vd_u32(a + 0x130) & 0x00010000) || (a128 & 0x40100000u) || (a12c & 0x06000000u)) return 0; /* throw_logic */
    *motivo = VISOR_AG_NO_AGARRABLE;
    if ((b128 & 0x40100000u) || (b12c & 0x06000000u)) return 0;
    *motivo = VISOR_AG_NO_PUEDE;
    if (vd_s32(a + 0x2EC) > 0) return 0;
    *motivo = VISOR_AG_NO_AGARRABLE;
    if (vd_s32(b + 0x868) != 0) return 0;
    if ((vd_u32(b) & 0x01000000) && (vd_u32(b + 0x150) & 4)) return 0;
    *motivo = VISOR_AG_NO_PUEDE;
    if ((a148 & 0x00080000) || (a12c & 0x04000000) || (a128 & 0xA0000000u)) return 0;
    *motivo = VISOR_AG_NO_AGARRABLE;
    if ((b128 & 0x10000000u) && !(b12c & 0x00040000u) && !(vd_u32(b + 0x138) & 0x8000)) return 0;
    *motivo = VISOR_AG_NO_PUEDE;
    if (a128 & 0x01040000u) return 0;
    if ((s7 & 0x80) && ((a128 & 0x1000) ? (a128 & 0x2800) : (a128 & 0x800))) return 0;
    if (!(a12c & 0x4000)) return 0;
    if (s7 & 0x100) {
        const f64 h = vd_f64(VD_AG_ALTURA) + (f64)vd_f32(a + 0x174);
        f32 pa[3], pb[3], dz;

        if (!(a12c & 0x00040000u)) return 0;
        if (!vd_ag_hueso(a, 3, pa) || (f64)pa[1] < h) return 0;
        *motivo = VISOR_AG_TIPO;
        if (!vd_ag_hueso(b, 3, pb) || (f64)pb[1] < h) return -1;
        *motivo = VISOR_AG_LEJOS;
        dz = vd_f32(a + 0x1A0) - vd_f32(b + 0x1A0); /* fn_800419F8(a, b, 0) sin el caso del acompañante */
        if ((dz < 0.0f ? -dz : dz) > r) return -1;
    }
    *motivo = VISOR_AG_NO_AGARRABLE;
    if ((vd_u32(b + 0x854) & 0x20) || vd_s32(b + 0x2F0) != 0 || (vd_u32(b + 0x130) & 0x40000000u)) return -1;
    *motivo = VISOR_AG_NO_PUEDE;
    if (!(a148 & 0x00200000u) && (a148 & 0x00C00000u)) return -1;
    *motivo = VISOR_AG_NO_AGARRABLE;
    if (!(b148 & 0x00200000u) && (b148 & 0x00C00000u)) return -1;
    if (!((b12c & 0x00400000u) && (!(b128 & 0x80000000u) || !(b128 & 0x00080000u)))) {
        if ((b128 & 0x80000000u) && !(vd_u32(b + 0x138) & 0x8000) && vd_s32(b + 0x2B4) <= 0) return -1;
    }
    *motivo = VISOR_AG_LEJOS;
    if (dist > r) return -1; /* el juego: «dist > lim» falla (con NaN, sigue) */
    *motivo = VISOR_AG_ANGULO;
    if (ang < -VISOR_AGARRE_ANG || ang > VISOR_AGARRE_ANG) return -1;
    /* RKO (13/11/26 20:02) — T7.23 (r): el tipo, en el orden de is_throw_connected: con 0x200 (o 0x400) en la entrada y b en el aire, el juego
     * devuelve -1 EN EL ACTO, sin mirar 0x800 (antes se seguía a la comprobación de 0x800 y una entrada con 0x200|0x800 conectaba) */
    *motivo = VISOR_AG_TIPO;
    if (s7 & 0x200) {
        if (b12c & 0x00040000u) return -1;
        if (b128 & 1) return *motivo = VISOR_AG_CONECTA, 1;
    }
    if (s7 & 0x400) {
        if (b12c & 0x00040000u) return -1;
        if (b128 & 0x30) return *motivo = VISOR_AG_CONECTA, 1;
    }
    if ((s7 & 0x800) && (b12c & 0x00040000u)) return *motivo = VISOR_AG_CONECTA, 1;
    return -1;
}

/* ¿es la entrada un agarre de «Y sola»? (cadena de un paso: botones 0x200 sin dirección, y el fin) */
static int vd_ag_solo_y(u32 c, u32 off) {
    u32 base = vd_u32(vd_u32(vd_u32(c + 0x38) + 0x1C) + 0x5C), st;
    u32 op, mask, val;

    if (base == 0 || off == 0 || !vd_ok(base + off, 16)) return 0;
    st = base + off;
    op = vd_u16(st + 4);
    mask = vd_u16(st + 6);
    val = vd_u16(st + 8);
    return op >= 1 && op <= 10 && (val & mask) == 0x200 && vd_u16(st + 10 + 4) == 0;
}

/* La entrada que elegiría fn_8005FE04 si se completara ahora su cadena (la de índice mayor que pase sus filtros; entre las de «Y sola»
 * si hay alguna): -1 = ninguna. Rellena g->e[] (las que caben) y los rangos. */
static int vd_ag_tabla(VisorAgarre* g, u32 a, u32* s7, f32* r) {
    const f32 k = (f32)vd_f64(VD_AG_K);
    u32 ea = vd_u32(a + 0x54C), t = vd_u32(a + 0x40), a128 = vd_u32(a + 0x128), a154 = vd_u32(a + 0x154);
    int i, mejor = -1, mejor_y = -1, solo_y;
    f32 rm = 0.0f, rmy = 0.0f;
    u32 fm = 0, fmy = 0;

    if (ea == 0) return -1;
    for (i = 0; i < VD_AG_MAX_ENT && vd_ok(ea + 0x14u * (u32)i, 0x14); i++) {
        const u32 e = ea + 0x14u * (u32)i, fl = vd_u32(e);
        f32 rg;

        if (fl == 0) break;
        if (!(fl & 0x180)) continue;
        rg = (f32)((f64)k * (f64)vd_f32(e + 0xC)); /* throw_take: frsp(k · f) */
        if (g->n_entradas < VISOR_AGARRE_ENTRADAS) {
            VisorAgarreEntrada* d = &g->e[g->n_entradas++];
            d->flags = fl;
            d->accion = (s16)(vd_u32(e + 4) >> 16) + 0xA0;
            d->rango = rg;
        }
        if ((fl & 0x80) && rg > g->rango_suelo) g->rango_suelo = rg;
        if ((fl & 0x100) && rg > g->rango_aire) g->rango_aire = rg;
        /* los filtros de fn_8005FE04 al completar la cadena */
        if ((fl & 0x100000) && vd_s32(VD_AG_GS_C64) == 0) continue;
        if ((fl & 0x80000) && (a154 & 0x400000)) continue;
        if (a154 & 0x00800000) continue;
        if (fl & 0x80) {
            if ((fl & 0x3000) != 0x3000) {
                if ((fl & 0x1000) && (vd_u32(t + 0x12C) & 0x400000)) continue;
                if ((fl & 0x2000) && !(vd_u32(t + 0x12C) & 0x400000)) continue;
            }
            if (a128 & 0x800) continue;
        } else if (!(a128 & 0x800)) {
            continue;
        }
        solo_y = vd_ag_solo_y(a, vd_u32(e + 0x10));
        mejor = i, fm = fl, rm = rg;
        if (solo_y) mejor_y = i, fmy = fl, rmy = rg;
    }
    if (mejor_y >= 0) mejor = mejor_y, fm = fmy, rm = rmy;
    if (mejor < 0) return -1;
    *s7 = fm, *r = rm;
    /* su índice en e[] (si cupo) */
    for (i = 0; i < g->n_entradas; i++)
        if (g->e[i].flags == fm && g->e[i].rango == rm) return i;
    return VISOR_AGARRE_ENTRADAS; /* elegida, pero fuera de e[] */
}

/* Los agarres de cada luchador de f (o de GameCfg.chr[] si f es NULL), contra su rival. */
static void vd_agarres(VisorExtra* x, const VisorFrame* f) {
    u32 chr[VISOR_NSLOT];
    int hueco[VISOR_NSLOT], n = 0, i, j;

    for (i = 0; i < VISOR_NSLOT; i++) {
        u32 c = f != NULL ? (i < f->n ? f->l[i].chr : 0) : vd_u32(VD_CHR + 4u * (u32)i);

        if (!vd_ok(c, 0xA08)) continue;
        chr[n] = c;
        hueco[n++] = f != NULL ? f->l[i].hueco : i;
    }
    for (i = 0; i < n; i++) {
        VisorAgarre* g = &x->agarre[x->n_agarre++];
        const u32 a = chr[i], t = vd_u32(a + 0x40), equipo = vd_u32(a + 0x970);
        u32 b = 0, s7 = 0;
        f32 a6[3], b6[3], b3[3], r = 0.0f, mejor = 0.0f;
        int k;

        memset(g, 0, sizeof *g);
        g->hueco = hueco[i];
        g->chr = a;
        g->rival_hueco = -1;
        g->elegida = -1;
        g->suelo = vd_f32(a + 0x174);
        g->orient = vd_s32(a + 0x1B0);
        g->f7fc = vd_u32(a + 0x7FC);
        g->pedido_accion = (s16)(vd_u32(a + 0x800) >> 16) + 0xA0;
        g->pedido_rango = vd_f32(a + 0x804);
        g->pedido = g->f7fc != 0 && (s16)(vd_u32(a + 0x800) >> 16) >= 0;
        g->agarrando = (vd_u32(a + 0x128) & 0x40000000u) != 0;
        g->agarrado = (vd_u32(a + 0x128) & 0x00100000u) != 0;
        g->agarrable = (uint8_t)vd_ag_agarrable(a);
        if (!vd_ag_hueso(a, 6, a6)) a6[0] = vd_f32(a + 0x19C), a6[1] = vd_f32(a + 0x1A0), a6[2] = vd_f32(a + 0x1A4);
        for (k = 0; k < 3; k++) g->centro[k] = a6[k];
        /* el rival: el objetivo +0x40 si es de otro equipo y está en la lista; si no, el más cercano de otro equipo (con modelo) */
        for (j = 0; j < n; j++) {
            const u32 o = chr[j];
            f32 p6[3], p3[3], d;

            if (j == i || vd_u32(o + 0x970) == equipo || vd_u32(o + 0x110) == 0) continue;
            if (!vd_ag_hueso(o, 6, p6) || !vd_ag_hueso(o, 3, p3)) continue;
            d = vd_ag_dist(a6, p6, p3);
            if (o == t || b == 0 || (b != t && d < mejor)) {
                b = o, mejor = d, g->rival_hueco = hueco[j];
                for (k = 0; k < 3; k++) b6[k] = p6[k], b3[k] = p3[k];
                if (o == t) break;
            }
        }
        g->elegida = vd_ag_tabla(g, a, &s7, &r);
        if (b == 0) {
            g->motivo = VISOR_AG_SIN_RIVAL;
            continue;
        }
        for (k = 0; k < 3; k++) g->rival_p6[k] = b6[k], g->rival_p3[k] = b3[k];
        g->dist = mejor;
        g->ang = vd_ag_ang(a, b);
        g->rango = g->elegida >= 0 ? r : 0.0f;
        g->en_rango = g->dist <= (g->elegida >= 0 ? r : g->rango_suelo) && g->ang >= -VISOR_AGARRE_ANG && g->ang <= VISOR_AGARRE_ANG;
        if (g->elegida < 0) {
            g->motivo = VISOR_AG_SIN_ENTRADA;
            continue;
        }
        g->conecta = (int8_t)vd_ag_conecta(a, b, s7, r, g->dist, g->ang, &g->motivo);
        /* las puertas de la cadena de entrada (fn_8005FE04 y su llamador): sin ellas el agarre no se pide */
        if (g->conecta == 1 && ((vd_u32(a + 0x7FC) & 0x8000) || (vd_u32(a + 0x148) & 0x00C00000u) || t == 0 ||
                                (vd_u32(a + 0x128) & 0x8000) || vd_s32(a + 0x86C) > 0 || vd_s32(a + 0x868) != 0 ||
                                (vd_u32(a + 0x150) & 4)))
            g->conecta = 0, g->motivo = VISOR_AG_NO_PUEDE;
    }
}

int visor_leer_extra(VisorExtra* x, const VisorFrame* f, unsigned que) {
    s32 escena = vd_s32(VD_SCENE);

    memset(x, 0, sizeof *x);
    x->frame = f != NULL ? f->frame : vd_u32(VD_FRAME) - 1u;
    x->que = que;
    if (escena != 6 && escena != 7) return 0;
    if (que & VISOR_EXTRA_PROY) vd_proyectiles(x, f);
    if (que & VISOR_EXTRA_AGARRE) vd_agarres(x, f);
    return x->n_proy + x->n_agarre;
}
