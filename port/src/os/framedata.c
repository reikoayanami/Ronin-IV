/* RKO (16/10/26 18:15) — T5.68: frame data del port, fase 1 de la ADR 005 (volcado sin ventana). Con
 * SCON4_FRAMEDATA=salida.tsv, una fila por frame lógico de combate y por luchador de GameCfg.chr[] con su estado: vida,
 * guardia, máquina de acciones, posición, la caja de golpe que pone el script (temporizadores, potencia, daño, guardia,
 * ángulo y dirección), el aturdimiento al recibir o bloquear, y la geometría de las cajas de golpe (c+0x168) y de las
 * esferas de recepción (c+0x16C). Columnas, significado y cómo se ha comprobado: tools/framedata/README.md; análisis:
 * tools/framedata/framedata.py.
 * SOLO LECTURA: no escribe en la RAM de consola ni llama a nada del juego (el hash de SCON4_PAD_LOG sale igual con y sin
 * la variable). Lo llama una vez por frame lógico el gancho del mando (port/src/os/pad.c), al entrar en
 * HSD_PadRenewMasterStatus: el contador de frames lógicos (GameState+0x34) ya vale N y el estado es el que dejó la lógica
 * del frame N-1, así que la fila lleva el frame N-1 (= la fila de la tabla de SCON4_PAD_REPLAY cuya entrada lo produjo).
 * Todo puntero se comprueba contra la RAM de consola antes de seguirlo (un luchador a medio crear no aborta). La geometría
 * (centros por la matriz del hueso) se calcula aquí con floats del PC: es solo para mostrarla, no entra en el juego. */
/* RKO (24/10/26 21:05) — T7.11 (V1): la lectura pasa a port/src/os/visor_data.c (visor_leer → VisorFrame, contrato en
 * include/os/visor_data.h), la misma para el visor 2D y la frame data en vivo; aquí queda solo el formateo del TSV, que sale igual
 * byte a byte que en T5.68 (mismas columnas, mismos formatos, mismos «-» y «/n»). */
#include <stdio.h>
#include <stdlib.h>

#include "os/visor_data.h"

static FILE* fd_out;
/* RKO (13/11/26 19:09) — T7.23 (A): SCON4_FRAMEDATA_EXTRA=F, el TSV APARTE de la extensión (visor_data.h, VisorExtra): el de SCON4_FRAMEDATA no cambia
 * ni un byte (lo leen framedata.py, fd_tdol.py y el L2). Una fila por frame lógico de combate y por proyectil (columna `fila` =
 * «proy»; las de los agarres, si B las añade, con su propio valor en `fila`). Mismo gancho y mismo frame que el TSV de siempre. */
static FILE* fdx_out;

/* tiempo en unidades de +0x238 (0x100 = 1 frame) → frames; -1 = «sin temporizador» se deja tal cual */
static void fd_ticks(int32_t t) {
    if (t == -1) fputs("\t-1", fd_out);
    else if ((t & 0xFF) == 0) fprintf(fd_out, "\t%d", t / 256);
    else fprintf(fd_out, "\t%.2f", (double)t / 256.0);
}

static void fd_vec(const char* sep, const float* v) { fprintf(fd_out, "%s%.2f,%.2f,%.2f", sep, v[0], v[1], v[2]); }

/* Cajas de golpe ocupadas del nodo c+0x168: «i:flags:hueso:radio:p0:p1» (p0, frame anterior; p1, el actual; ya en mundo).
 * «-» = nodo no válido o ninguna ocupada. */
static void fd_hitboxes(const VisorLuchador* l) {
    int k;

    if (!l->cajas_nodo || l->n_cajas == 0) {
        fputs("\t-", fd_out);
        return;
    }
    for (k = 0; k < l->n_cajas; k++) {
        const VisorCaja* b = &l->cajas[k];

        fprintf(fd_out, "%s%d:%x:%d:%.2f", k ? "|" : "\t", b->i, b->flags, b->hueso, b->radio);
        fd_vec(":", b->p0);
        fd_vec(":", b->p1);
    }
}

/* Esferas de recepción activas del nodo c+0x16C: «i:flags:hueso:radio:centro» (cápsula: «:p0:p1»). Radio con «*» = escalado por la
 * matriz (bit 0x10000, no se aplica). Al final, «/n» con las desactivadas; sin «/n» si el nodo no es válido. */
static void fd_hurt(const VisorLuchador* l) {
    int k;

    if (!l->esferas_nodo) {
        fputs("\t-", fd_out);
        return;
    }
    for (k = 0; k < l->n_esferas; k++) {
        const VisorEsfera* s = &l->esferas[k];

        fprintf(fd_out, "%s%d:%x:%d:%.2f%s", k ? "|" : "\t", s->i, s->flags, s->hueso, s->radio,
                (s->flags & 0x10000) ? "*" : "");
        fd_vec(":", s->c0);
        if (s->capsula) fd_vec(":", s->c1);
    }
    if (l->n_esferas == 0) fputs("\t-", fd_out);
    fprintf(fd_out, "/%d", l->esferas_off);
}

static void fd_row(const VisorFrame* f, const VisorLuchador* l) {
    fprintf(fd_out, "%u\t%d\t%d\t%d", f->frame, f->escena, l->hueco, l->pj);
    fputc('\t', fd_out);
    fputs(l->nombre, fd_out);
    fprintf(fd_out, "\t%d\t%d\t%d\t%d\t%d\t%d\t%d", l->cpu, l->vida, l->vmax, l->ult_dano, l->guardia, l->gmax, l->chakra);
    fprintf(fd_out, "\t%d\t%d\t%d\t%d", l->pedida, l->curso, l->defecto, l->mov);
    fd_ticks(l->fa);
    fprintf(fd_out, "\t%d\t%.2f", l->vel, l->anim);
    fprintf(fd_out, "\t%.2f\t%.2f\t%.2f\t%.2f\t%d", l->x, l->y, l->z, l->suelo, l->ang);
    fprintf(fd_out, "\t%x\t%x", l->ent, l->ent_nueva);
    fprintf(fd_out, "\t%x\t%x\t%x\t%x\t%x\t%x\t%x\t%x", l->f0, l->f128, l->f12c, l->f130, l->f138, l->f140, l->f148, l->f87c);
    fprintf(fd_out, "\t%u", l->libre);
    fd_ticks(l->g_espera);
    fd_ticks(l->g_dur);
    fd_ticks(l->g_fin);
    fprintf(fd_out, "\t%u\t%u\t%d\t%d\t%d\t%d\t%d\t%d", l->g_activo, l->g_nuevo, l->g_num, l->g_dano, l->g_aturd, l->g_guardia,
            l->g_ang, l->g_dir);
    fprintf(fd_out, "\t%u\t%d", l->n_recib, l->golpe_recib);
    fprintf(fd_out, "\t%d\t%d\t%d\t%u\t%u", l->hitstun, l->blockstun, l->suelo_espera, l->guard12c, l->guard87c);
    fd_hitboxes(l);
    fd_hurt(l);
    fputc('\n', fd_out);
}

/* RKO (13/11/26 19:09) — T7.23 (A): una fila de SCON4_FRAMEDATA_EXTRA por proyectil: sus campos (visor_data.h, VisorProy) y sus cajas como
 * «i:flags:radio:p0[:p1]» (p1 solo en las cápsulas; «c» tras el índice = la caja 1, la de choque entre proyectiles). */
static void fdx_proy(const VisorExtra* x, const VisorProy* p) {
    int k;

    fprintf(fdx_out, "proy\t%u\t%d\t%08x\t%d\t%08x\t%d\t%u\t%d\t%x\t%x\t%x\t%d\t%d\t%d\t%u\t%u\t%u", x->frame, p->lista,
            p->obj, p->dueno_hueco, p->dueno, p->tipo, p->serie, p->estado, p->f0, p->f10, p->f9c, p->interruptor, p->dano, p->aturd,
            p->num, p->golpea, p->touch);
    fprintf(fdx_out, "\t%.2f\t%.2f\t%.2f", p->pos[0], p->pos[1], p->pos[2]);
    if (!p->cajas_nodo || p->n_cajas == 0) fputs("\t-", fdx_out);
    for (k = 0; k < p->n_cajas; k++) {
        const VisorProyCaja* b = &p->cajas[k];
        float v[3];

        fprintf(fdx_out, "%s%d%s:%x:%.2f", k ? "|" : "\t", b->i, b->choque ? "c" : "", b->flags, b->radio);
        v[0] = b->p0[0], v[1] = b->p0[1], v[2] = b->p0[2];
        fprintf(fdx_out, ":%.2f,%.2f,%.2f", v[0], v[1], v[2]);
        if (b->capsula) fprintf(fdx_out, ":%.2f,%.2f,%.2f", b->p1[0], b->p1[1], b->p1[2]);
    }
    if (p->cajas_fuera) fprintf(fdx_out, "+%d", p->cajas_fuera);
    fputc('\n', fdx_out);
}

/* RKO (13/11/26 19:16) — T7.23 (B): una fila de SCON4_FRAMEDATA_EXTRA por luchador con los agarres (visor_data.h, VisorAgarre), «fila» = «agar».
 * La predicción es para el frame siguiente: «si pidiera ahora su agarre, ¿conectaría?» (columnas en la 2.ª línea de la cabecera). */
static void fdx_agarre(const VisorExtra* x, const VisorAgarre* g) {
    const int e = g->elegida >= 0 && g->elegida < g->n_entradas ? g->elegida : -1;

    fprintf(fdx_out, "agar\t%u\t%d\t%d\t%.3f\t%d\t%.2f\t%.2f\t%d\t%x\t%.2f\t%d\t%u\t%u\t%u\t%u\t%x\t%d\t%.2f\t%u\t%u", x->frame, g->hueco,
            g->rival_hueco, g->dist, g->ang, g->rango_suelo, g->rango_aire, e >= 0 ? g->e[e].accion : -1, e >= 0 ? g->e[e].flags : 0u,
            g->rango, g->conecta, g->motivo, g->en_rango, g->agarrable, g->pedido, g->f7fc, g->pedido_accion, g->pedido_rango,
            g->agarrando, g->agarrado);
    fprintf(fdx_out, "\t%.2f,%.2f,%.2f\t%.2f,%.2f\t%.2f,%.2f\t%d\n", g->centro[0], g->centro[1], g->centro[2], g->rival_p6[0],
            g->rival_p6[2], g->rival_p3[0], g->rival_p3[2], g->orient);
}

/* una vez por frame lógico (gancho del mando): filas de los luchadores en combate. El VisorFrame (~67 KB) es estático: no va en la
 * pila del juego. */
void gos_framedata_frame(void) {
    static VisorFrame f;
    static VisorExtra x; /* T7.23 (A): ~57 KB (RKO 13/11/26 20:02 — T7.23 (r): eran 57 940 B, no ~10 KB), estático como f */
    int i;

    if (!fd_out && !fdx_out) return;
    if (!visor_leer(&f)) return;
    if (fd_out) {
        for (i = 0; i < f.n; i++) fd_row(&f, &f.l[i]);
        fflush(fd_out);
    }
    if (fdx_out) {
        visor_leer_extra(&x, &f, VISOR_EXTRA_PROY | VISOR_EXTRA_AGARRE);
        for (i = 0; i < x.n_proy; i++) fdx_proy(&x, &x.proy[i]);
        if (x.proy_fuera) fprintf(fdx_out, "# frame %u: %d proyectiles más de los que caben (VISOR_MAX_PROY)\n", x.frame, x.proy_fuera);
        for (i = 0; i < x.n_agarre; i++) fdx_agarre(&x, &x.agarre[i]); /* T7.23 (B) */
        fflush(fdx_out);
    }
}

static void fd_close(void) {
    if (fd_out) fclose(fd_out);
    fd_out = NULL;
    if (fdx_out) fclose(fdx_out); /* T7.23 (A) */
    fdx_out = NULL;
}

/* RKO (13/11/26 19:09) — T7.23 (A): SCON4_FRAMEDATA_EXTRA (independiente de SCON4_FRAMEDATA); 1 si está activo */
static int fdx_init(void) {
    const char* path = getenv("SCON4_FRAMEDATA_EXTRA");

    if (path == NULL || !*path) return 0;
    if ((fdx_out = fopen(path, "w")) == NULL) {
        fprintf(stderr, "scon4: SCON4_FRAMEDATA_EXTRA: no se puede crear %s\n", path);
        exit(2);
    }
    fprintf(fdx_out, "# RKO — SCON4_FRAMEDATA_EXTRA (T7.23): proyectiles (y agarres) por frame lógico de combate; columnas en "
                     "tools/framedata/README.md y port/include/os/visor_data.h\n");
    fputs("fila\tframe\tlista\tobj\tdueno_hueco\tdueno\ttipo\tserie\testado\tf0\tf10\tf9c\tinterruptor\tdano\taturd\tnum\tgolpea"
          "\ttouch\tx\ty\tz\tcajas\n",
          fdx_out);
    /* T7.23 (B): las filas de los agarres («agar») tienen sus propias columnas */
    fputs("# agar\tframe\thueco\trival\tdist\tang\trango_suelo\trango_aire\taccion\tflags\trango\tconecta\tmotivo\ten_rango\tagarrable"
          "\tpedido\tf7fc\tpedido_accion\tpedido_rango\tagarrando\tagarrado\tcentro\trival6_xz\trival3_xz\torient\n",
          fdx_out);
    fprintf(stderr, "scon4: frame data extra (proyectiles) en %s\n", path);
    return 1;
}

/* lee SCON4_FRAMEDATA (desde PADInit, antes del primer frame); 1 si el volcado está activo */
int gos_framedata_init(void) {
    static int done;
    const char* path;

    if (done++) return fd_out != NULL || fdx_out != NULL;
    if (fdx_init()) atexit(fd_close); /* T7.23 (A) */
    if ((path = getenv("SCON4_FRAMEDATA")) == NULL || !*path) return fdx_out != NULL;
    if ((fd_out = fopen(path, "w")) == NULL) {
        fprintf(stderr, "scon4: SCON4_FRAMEDATA: no se puede crear %s\n", path);
        exit(2);
    }
    fprintf(fd_out, "# RKO — SCON4_FRAMEDATA (T5.68): una fila por frame lógico de combate y luchador; columnas en "
                    "tools/framedata/README.md\n");
    fputs("frame\tescena\thueco\tpj\tnombre\tcpu\tvida\tvmax\tult_dano\tguardia\tgmax\tchakra\tpedida\tcurso\tdefecto"
          "\tmov\tfa\tvel\tanim\tx\ty\tz\tsuelo\tang\tent\tent_nueva\tf0\tf128\tf12c\tf130\tf138\tf140\tf148"
          "\tf87c\tlibre\tg_espera\tg_dur\tg_fin\tg_activo\tg_nuevo\tg_num\tg_dano\tg_aturd\tg_guardia\tg_ang"
          "\tg_dir\tn_recib\tgolpe_recib\thitstun\tblockstun\tsuelo_espera\tguard12c\tguard87c\tcajas\tesferas\n",
          fd_out);
    atexit(fd_close);
    fprintf(stderr, "scon4: frame data en %s\n", path);
    return 1;
}
