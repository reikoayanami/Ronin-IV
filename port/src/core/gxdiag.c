/* RKO (23/10/26 21:11) — T7.8: SCON4_GXFIFO_GXDEC=1 (con SCON4_GXFIFO=bufer) en scon4-core: al cerrar cada frame
 * (gxfifo_limite, os/gxfifo_entorno.h) pasa gxdec (port/src/gfx/gxdec.h) por la FIFO del frame con la RAM de consola de
 * verdad (GxMemView desde GMEM_BASE, 0x01800000 bytes: MEM1) y un registro de gxdec que persiste entre frames, como la
 * GPU (HSD no reenvía el estado que cree puesto). Es una herramienta de diagnóstico para T7.8-T7.9: dice hasta dónde
 * entiende gxdec lo que escriben el juego y os/gx, frame a frame. No cambia nada del juego (gxdec solo lee la RAM).
 *
 * Por frame, cuatro columnas más al final de la línea de SCON4_GXFIFO_LOG (o en stderr, «scon4: gxfifo frame N: …»):
 *   órdenes dibujos vértices resultado
 * con las cuentas de lo recorrido en ese frame (hasta el error, si lo hay) y resultado = «ok» o
 *   error=CÓDIGO,NOMBRE,pos=0xPOS,op=0xOP[,dl=0xDIR]
 * CÓDIGO y NOMBRE de gxdec (-1 opcode, -2 corta, -3 memoria, -4 dl_anidada), POS el desplazamiento del opcode que
 * falla en su búfer (la FIFO del frame o, con dl=, la DL de la dirección DIR), OP ese byte («--» si cae fuera). Un
 * error para el resto del frame (gxdec_run); el registro se queda como estaba en ese punto y el frame siguiente sigue
 * desde ahí.
 * Al salir (atexit), un resumen en líneas «#» del registro (o en stderr): frames, errores por código, cuentas, bytes
 * recorridos frente a los escritos, el primer error y los opcodes de error más frecuentes.
 *
 * RKO (24/10/26 17:42) — T7.9 (P3): SCON4_GXFIFO_GXDEC=2 = lo de 1 y, al cerrar cada frame, el comparador de la sombra: el estado que el
 * SDK guarda en __GXData (RAM de consola, 0x80245800-0x80245DB0; desplazamientos de libs/dolphin/src/gx/__gx.h y
 * port/src/os/gx/gx_interno.h) frente al registro de gxdec (BP, CP y XF), registro a registro. Se compara cada campo de
 * __GXData que tiene un registro de la GPU detrás (tabla «sombra» de abajo): los BP con su id en el byte alto (genMode,
 * bpMask, lpSize, suScis, suTs0/1 de las 8 coordenadas, tref, iref, IndTexScale, tevc/teva de las 16 etapas, tevKsel,
 * cmode0/1, zmode, peCtrl, tImage0/tMode0 de los 8 mapas), los CP (vcdLo/Hi, vatA/B/C de los 8 formatos, matIdxA/B,
 * perfSel), los XF (matIdxA/B, ambColor/matColor, proyección y su tipo, numChans y numTexGens de genMode) y la copia
 * (cpDisp…/cpTex…, contra la última copia de la FIFO según el bit 14 del BP 0x52, sin los bits 11 y 14 que pone
 * GXCopyDisp/GXCopyTex al escribirlo). No se compara:
 *   - un registro que la FIFO no ha escrito nunca (gxdec no lo conoce; máscara de «escrito al menos una vez» aquí, en
 *     el visitante), ni la copia si aún no hay BP 0x52;
 *   - lo pendiente según dirtyState (+0x5AC; el SDK lo envía en el GXBegin siguiente, __GXSetDirtyState): bit 1 suTs,
 *     2 bpMask, 4 genMode (y numChans/numTexGens de XF), 8 VCD, 0x10 los VAT de dirtyVAT (+0x5AB);
 *   - un frame cuya FIFO gxdec no recorre entera (error): el registro se queda a medias.
 * Por frame, una columna más tras las cuatro de 1: «sombra=ok» o «sombra=N,REG(s=0xSOMBRA,g=0xGXDEC),REG2,REG3…» (N
 * registros distintos; el primero con los dos valores, los demás solo el nombre; «sombra=-» si el frame no se compara).
 * Al salir, en el resumen, los frames comparados y sin diferencias y los recuentos por registro (frames en los que
 * difiere). Sigue sin cambiar nada del juego (solo lee la RAM). */
#include "gxdiag.h"

#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "guest/gmem.h" /* GMEM_BASE: la física 0 en el host */
#include "guest/gxfifo.h"
#include "gxdec.h"
#include "os/gxfifo_entorno.h"

#define GXDIAG_MEM1 0x01800000u

static GxDec dg;
/* T7.9 (P3): SCON4_GXFIFO_GXDEC=2, el comparador de la sombra de __GXData; máscaras de «escrito al menos una vez» */
static int modo_sombra;
static uint8_t bp_esc[256], cp_esc[256], xf_esc[GXDEC_XF_REG];
static uint32_t dl_dir;      /* dirección efectiva de la última DL llamada (CALL_DL) */
static uint32_t dl_pos;      /* posición de ese CALL_DL en la FIFO del frame */

static struct {
    uint32_t frames, ok, err[5];           /* err[k]: código -k (1 opcode, 2 corta, 3 memoria, 4 dl_anidada; 0 otros) */
    uint64_t ordenes, dibujos, vertices;
    uint64_t bytes, recorridos;            /* bytes de los frames y los recorridos hasta el error */
    uint32_t err_pos0;                     /* frames cuyo error está en el byte 0 de la FIFO */
    uint32_t op_err[256];                  /* opcode del error */
    uint32_t op_fuera;                     /* errores sin opcode (fuera del búfer) */
    int primero;                           /* hay primer error */
    uint32_t primer_frame;
    char primer_txt[160];
    int inicio_hecho;
    char inicio_txt[200];                  /* lo de antes del primer frame */
} est;

static const char* nombre_err(int rc) {
    switch (rc) {
    case GXDEC_ERR_OPCODE: return "opcode";
    case GXDEC_ERR_CORTA: return "corta";
    case GXDEC_ERR_MEMORIA: return "memoria";
    case GXDEC_ERR_DL_ANIDADA: return "dl_anidada";
    default: return "otro";
    }
}

/* RKO (26/11/26 13:03) — T9.3 (B): SCON4_GXFIFO_GXDEC=3 = lo de 1 y una columna más, «exp=BYTES,HASH,PSEUDO»: los bytes y el FNV-1a de 64 bits
 * de la FIFO del frame TAL COMO LA VE gxdec (las órdenes de la FIFO del frame, sin el contenido de las DL, con las pseudo-órdenes del
 * modo diferido de O1 ya expandidas: gxdec.h) y las pseudo-órdenes expandidas en ese frame. Con SCON4_O1=inmediato, BYTES y HASH son los
 * de la línea (la FIFO cruda); con diferido tienen que ser los MISMOS que con inmediato: es la prueba de la FIFO idéntica
 * (build/t93/b/prueba_fifo.sh). Solo lee. */
static int modo_exp;
static uint64_t exp_h;
static uint32_t exp_n;

static int visita(void* ud, const GxRegFile* r, const GxCmd* c) {
    (void)ud;
    (void)r;
    if (modo_exp && c->prof == 0 && c->tipo != GXDEC_FIN_DL) { /* T9.3 (B) */
        uint32_t i;

        for (i = 0; i < c->len; i++) exp_h = (exp_h ^ c->bytes[i]) * UINT64_C(0x100000001B3);
        exp_n += c->len;
    }
    if (c->tipo == GXDEC_CALL_DL) {
        dl_dir = c->dl_dir;
        dl_pos = c->pos;
    }
    /* T7.9 (P3): lo que la FIFO (o una DL) ha escrito alguna vez (BP 0xFE es la máscara, no un registro) */
    if (c->tipo == GXDEC_BP && c->reg != 0xFE) bp_esc[c->reg] = 1;
    else if (c->tipo == GXDEC_CP) cp_esc[c->reg] = 1;
    else if (c->tipo == GXDEC_XF) {
        uint32_t k;

        for (k = 0; k < c->xf_n; k++)
            if (c->xf_dir + k >= 0x1000u && c->xf_dir + k < 0x1000u + GXDEC_XF_REG) xf_esc[c->xf_dir + k - 0x1000u] = 1;
    }
    return 0;
}

/* ---- RKO (24/10/26 17:42) — T7.9 (P3): el comparador de la sombra de __GXData (SCON4_GXFIFO_GXDEC=2) ---- */
#define GXDIAG_GXDATA 0x80245800u
enum { SB_BP, SB_CP, SB_XF };
typedef struct Sombra {
    char nombre[16];
    uint16_t off;      /* desplazamiento en __GXData */
    uint8_t tipo;      /* SB_BP (con el id en el byte alto), SB_CP o SB_XF */
    uint16_t reg;      /* número de BP/CP o registro de XF (0x1000-0x1057) */
    uint8_t sucio;     /* bit de dirtyState que lo deja pendiente (0 = nunca) */
    int8_t vat;        /* VAT de dirtyVAT (con sucio = 0x10), -1 si no */
} Sombra;
static Sombra sombra[160];
static int nsombra;
static uint32_t sb_dif[160];     /* frames en los que difiere cada uno */
static uint32_t sb_cmp[160];     /* frames en los que se compara (escrito y no pendiente) */
static uint32_t sb_frames, sb_ok, sb_nocmp;
static uint32_t sb_copia_dif[8]; /* src, size, stride, cp (disp/tex) */

static void sb_add(const char* n, uint16_t off, uint8_t tipo, uint16_t reg, uint8_t sucio, int8_t vat) {
    Sombra* e = &sombra[nsombra++];

    snprintf(e->nombre, sizeof e->nombre, "%s", n);
    e->off = off, e->tipo = tipo, e->reg = reg, e->sucio = sucio, e->vat = vat;
}
static void sb_tabla(void) {
    static const uint8_t mode0[8] = {0x80, 0x81, 0x82, 0x83, 0xA0, 0xA1, 0xA2, 0xA3};
    static const uint8_t image0[8] = {0x88, 0x89, 0x8A, 0x8B, 0xA8, 0xA9, 0xAA, 0xAB};
    char n[16];
    int i;

    nsombra = 0;
    sb_add("genMode", 0x204, SB_BP, 0x00, 4, -1);
    sb_add("bpMask", 0x124, SB_BP, 0x0F, 2, -1);
    sb_add("lpSize", 0x07C, SB_BP, 0x22, 0, -1);
    sb_add("suScis0", 0x0F8, SB_BP, 0x20, 0, -1);
    sb_add("suScis1", 0x0FC, SB_BP, 0x21, 0, -1);
    sb_add("iref", 0x120, SB_BP, 0x27, 0, -1);
    sb_add("indScale0", 0x128, SB_BP, 0x25, 0, -1);
    sb_add("indScale1", 0x12C, SB_BP, 0x26, 0, -1);
    sb_add("cmode0", 0x1D0, SB_BP, 0x41, 0, -1);
    sb_add("cmode1", 0x1D4, SB_BP, 0x42, 0, -1);
    sb_add("zmode", 0x1D8, SB_BP, 0x40, 0, -1);
    sb_add("peCtrl", 0x1DC, SB_BP, 0x43, 0, -1);
    for (i = 0; i < 8; i++) {
        snprintf(n, sizeof n, "tref%d", i), sb_add(n, (uint16_t)(0x100 + 4 * i), SB_BP, (uint16_t)(0x28 + i), 0, -1);
        snprintf(n, sizeof n, "tevKsel%d", i), sb_add(n, (uint16_t)(0x1B0 + 4 * i), SB_BP, (uint16_t)(0xF6 + i), 0, -1);
        snprintf(n, sizeof n, "suTs0_%d", i), sb_add(n, (uint16_t)(0x0B8 + 4 * i), SB_BP, (uint16_t)(0x30 + 2 * i), 1, -1);
        snprintf(n, sizeof n, "suTs1_%d", i), sb_add(n, (uint16_t)(0x0D8 + 4 * i), SB_BP, (uint16_t)(0x31 + 2 * i), 1, -1);
        snprintf(n, sizeof n, "tImage0_%d", i), sb_add(n, (uint16_t)(0x514 + 4 * i), SB_BP, image0[i], 0, -1);
        snprintf(n, sizeof n, "tMode0_%d", i), sb_add(n, (uint16_t)(0x534 + 4 * i), SB_BP, mode0[i], 0, -1);
    }
    for (i = 0; i < 16; i++) {
        snprintf(n, sizeof n, "tevc%d", i), sb_add(n, (uint16_t)(0x130 + 4 * i), SB_BP, (uint16_t)(0xC0 + 2 * i), 0, -1);
        snprintf(n, sizeof n, "teva%d", i), sb_add(n, (uint16_t)(0x170 + 4 * i), SB_BP, (uint16_t)(0xC1 + 2 * i), 0, -1);
    }
    sb_add("vcdLo", 0x014, SB_CP, 0x50, 8, -1);
    sb_add("vcdHi", 0x018, SB_CP, 0x60, 8, -1);
    for (i = 0; i < 8; i++) {
        snprintf(n, sizeof n, "vatA%d", i), sb_add(n, (uint16_t)(0x01C + 4 * i), SB_CP, (uint16_t)(0x70 + i), 0x10, (int8_t)i);
        snprintf(n, sizeof n, "vatB%d", i), sb_add(n, (uint16_t)(0x03C + 4 * i), SB_CP, (uint16_t)(0x80 + i), 0x10, (int8_t)i);
        snprintf(n, sizeof n, "vatC%d", i), sb_add(n, (uint16_t)(0x05C + 4 * i), SB_CP, (uint16_t)(0x90 + i), 0x10, (int8_t)i);
    }
    sb_add("matIdxA", 0x080, SB_CP, 0x30, 0, -1);
    sb_add("matIdxB", 0x084, SB_CP, 0x40, 0, -1);
    sb_add("perfSel", 0x5A4, SB_CP, 0x20, 0, -1);
    sb_add("xf.matIdxA", 0x080, SB_XF, 0x1018, 0, -1);
    sb_add("xf.matIdxB", 0x084, SB_XF, 0x1019, 0, -1);
    sb_add("ambColor0", 0x0A8, SB_XF, 0x100A, 0, -1);
    sb_add("ambColor1", 0x0AC, SB_XF, 0x100B, 0, -1);
    sb_add("matColor0", 0x0B0, SB_XF, 0x100C, 0, -1);
    sb_add("matColor1", 0x0B4, SB_XF, 0x100D, 0, -1);
    for (i = 0; i < 6; i++)
        snprintf(n, sizeof n, "projMtx%d", i), sb_add(n, (uint16_t)(0x4DC + 4 * i), SB_XF, (uint16_t)(0x1020 + i), 0, -1);
    sb_add("projType", 0x4D8, SB_XF, 0x1026, 0, -1);
    /* numChans (genMode bits 4-6) y numTexGens (bits 0-3) frente a XF 0x1009 y 0x103F: casos aparte en sb_comparar */
    sb_add("xf.numChans", 0x204, SB_XF, 0x1009, 4, -1);
    sb_add("xf.numTexGens", 0x204, SB_XF, 0x103F, 4, -1);
}
static uint32_t sb_rd(uint32_t off) {
    const uint8_t* q = (const uint8_t*)GMEM_HOST_BASE + ((GXDIAG_GXDATA + off) & 0x3FFFFFFFu);

    return (uint32_t)q[0] << 24 | (uint32_t)q[1] << 16 | (uint32_t)q[2] << 8 | q[3];
}
/* añade una diferencia a la columna del frame: la primera con los dos valores */
static void sb_nota(char* t, size_t cap, int* n, const char* nombre, uint32_t vs, uint32_t vg) {
    size_t l = strlen(t);

    if (l + 40 >= cap) {
        if (l + 2 < cap && (l == 0 || t[l - 1] != '.')) snprintf(t + l, cap - l, ",...");
        (*n)++;
        return;
    }
    if (*n == 0) snprintf(t + l, cap - l, ",%s(s=0x%08" PRIx32 ",g=0x%08" PRIx32 ")", nombre, vs, vg);
    else snprintf(t + l, cap - l, ",%s", nombre);
    (*n)++;
}
static void sb_comparar(char* res, size_t cap) {
    char t[300];
    uint32_t dirty = sb_rd(0x5AC), dvat = sb_rd(0x5A8) & 0xFF; /* dirtyVAT es el byte de +0x5AB */
    int i, n = 0;

    t[0] = '\0';
    for (i = 0; i < nsombra; i++) {
        const Sombra* e = &sombra[i];
        uint32_t vs = sb_rd(e->off), vg;

        if (e->sucio && (dirty & e->sucio) && (e->vat < 0 || (dvat >> e->vat) & 1)) continue;
        if (e->tipo == SB_BP) {
            if (!bp_esc[e->reg]) continue;
            vg = (uint32_t)e->reg << 24 | dg.r.bp[e->reg];
        } else if (e->tipo == SB_CP) {
            if (!cp_esc[e->reg]) continue;
            vg = dg.r.cp[e->reg];
        } else {
            if (!xf_esc[e->reg - 0x1000u]) continue;
            vg = dg.r.xf_reg[e->reg - 0x1000u];
            if (e->reg == 0x1009) vs = (vs >> 4) & 7;  /* numChans */
            if (e->reg == 0x103F) vs &= 0xF;           /* numTexGens */
        }
        sb_cmp[i]++;
        if (vs == vg) continue;
        sb_dif[i]++;
        sb_nota(t, sizeof t, &n, e->nombre, vs, vg);
    }
    /* la copia: contra la última de la FIFO (BP 0x52, bit 14: 1 = a XFB/pantalla, 0 = a textura), 24 bits */
    if (bp_esc[0x52]) {
        static const char* const nd[4] = {"cpDispSrc", "cpDispSize", "cpDispStride", "cpDisp"};
        static const char* const nt[4] = {"cpTexSrc", "cpTexSize", "cpTexStride", "cpTex"};
        static const uint8_t bp[4] = {0x49, 0x4A, 0x4D, 0x52};
        uint32_t pant = (dg.r.bp[0x52] >> 14) & 1, base = pant ? 0x1E0 : 0x1F0, k;

        for (k = 0; k < 4; k++) {
            uint32_t vs = sb_rd(base + 4 * k) & 0xFFFFFFu, vg = dg.r.bp[bp[k]];

            if (k == 3) vs &= ~0x4800u, vg &= ~0x4800u; /* clear (11) y copia a XFB (14): los pone la copia */
            if (!bp_esc[bp[k]] || vs == vg) continue;
            sb_copia_dif[(pant ? 0 : 4) + k]++;
            sb_nota(t, sizeof t, &n, pant ? nd[k] : nt[k], vs, vg);
        }
    }
    if (n == 0) {
        sb_ok++;
        snprintf(res, cap, " sombra=ok");
    } else {
        snprintf(res, cap, " sombra=%d%s", n, t);
    }
}

static void diag(uint32_t frame, int inicio, const uint8_t* p, uint32_t n, char* extra, size_t cap) {
    uint32_t o0 = dg.n_ordenes, d0 = dg.n_dibujos, v0 = dg.n_vertices, rec = n;
    char res[160];
    int rc;
    uint64_t px0 = gxfifo_pseudo_expandidas(); /* T9.3 (B) */

    dl_dir = dl_pos = 0;
    exp_h = UINT64_C(0xCBF29CE484222325), exp_n = 0;
    rc = gxdec_run(&dg, p, n, visita, NULL);
    if (rc == GXDEC_OK) {
        snprintf(res, sizeof res, "ok");
    } else {
        const uint8_t* q;
        char op[8], dl[24];

        if (dg.err_prof == 0) {
            q = dg.err_pos < n ? p + dg.err_pos : NULL;
            rec = dg.err_pos;
            dl[0] = '\0';
        } else {
            q = gxdec_host(&dg.mem, dl_dir + dg.err_pos, 1);
            rec = dl_pos; /* lo recorrido de la FIFO: hasta el CALL_DL de la lista que falla */
            snprintf(dl, sizeof dl, ",dl=0x%08" PRIx32, dl_dir);
        }
        if (q) snprintf(op, sizeof op, "0x%02x", *q);
        else snprintf(op, sizeof op, "--");
        snprintf(res, sizeof res, "error=%d,%s,pos=0x%" PRIx32 ",op=%s%s", rc, nombre_err(rc), dg.err_pos, op, dl);
        if (!inicio) {
            est.err[rc <= -1 && rc >= -4 ? -rc : 0]++;
            if (dg.err_prof == 0 && dg.err_pos == 0) est.err_pos0++;
            if (q) est.op_err[*q]++;
            else est.op_fuera++;
            if (!est.primero) {
                est.primero = 1;
                est.primer_frame = frame;
                snprintf(est.primer_txt, sizeof est.primer_txt, "%s", res);
            }
        }
    }
    snprintf(extra, cap, "%" PRIu32 " %" PRIu32 " %" PRIu32 " %s", dg.n_ordenes - o0, dg.n_dibujos - d0,
             dg.n_vertices - v0, res);
    if (modo_exp) { /* T9.3 (B): la FIFO expandida */
        size_t l = strlen(extra);

        if (l < cap)
            snprintf(extra + l, cap - l, " exp=%" PRIu32 ",%016" PRIx64 ",%" PRIu64, exp_n, exp_h, gxfifo_pseudo_expandidas() - px0);
    }
    /* T7.9 (P3): SCON4_GXFIFO_GXDEC=2, la columna de la sombra (no en el inicio, antes del primer frame) */
    if (modo_sombra && !inicio) {
        char sb[320];
        size_t l = strlen(extra);

        sb_frames++;
        if (rc == GXDEC_OK) sb_comparar(sb, sizeof sb);
        else sb_nocmp++, snprintf(sb, sizeof sb, " sombra=-");
        if (l < cap) snprintf(extra + l, cap - l, "%s", sb);
    }
    if (inicio) {
        est.inicio_hecho = 1;
        snprintf(est.inicio_txt, sizeof est.inicio_txt, "%" PRIu32 " bytes: %s", n, extra);
        return;
    }
    est.frames++;
    if (rc == GXDEC_OK) est.ok++;
    est.ordenes += dg.n_ordenes - o0;
    est.dibujos += dg.n_dibujos - d0;
    est.vertices += dg.n_vertices - v0;
    est.bytes += n;
    est.recorridos += rec;
}

static void resumen(void) {
    char l[512];
    int k, i, n;
    uint32_t vistos[256];

    snprintf(l, sizeof l,
             "gxdec (T7.8, SCON4_GXFIFO_GXDEC): %" PRIu32 " frames, %" PRIu32 " sin error, %" PRIu32
             " con error (opcode %" PRIu32 ", corta %" PRIu32 ", memoria %" PRIu32 ", dl_anidada %" PRIu32
             ", otro %" PRIu32 "; en el byte 0 de la FIFO: %" PRIu32 ")",
             est.frames, est.ok, est.frames - est.ok, est.err[1], est.err[2], est.err[3], est.err[4], est.err[0],
             est.err_pos0);
    gxfifo_nota(l);
    if (modo_exp) { /* RKO (26/11/26 13:27) — T9.3 (B): qué casos de O1 diferido se han expandido */
        char c[700];
        gxfifo_pseudo_cobertura(c, sizeof c);
        gxfifo_nota(c);
    }
    snprintf(l, sizeof l,
             "gxdec: recorridos %" PRIu64 " de %" PRIu64 " bytes (%.1f %%; hasta el error de cada frame); %" PRIu64
             " órdenes, %" PRIu64 " dibujos, %" PRIu64 " vértices",
             est.recorridos, est.bytes, est.bytes ? 100.0 * (double)est.recorridos / (double)est.bytes : 0.0,
             est.ordenes, est.dibujos, est.vertices);
    gxfifo_nota(l);
    if (est.inicio_hecho) {
        snprintf(l, sizeof l, "gxdec: antes del primer frame (inicio), %s", est.inicio_txt);
        gxfifo_nota(l);
    }
    if (est.primero) {
        snprintf(l, sizeof l, "gxdec: primer error en el frame %" PRIu32 ": %s", est.primer_frame, est.primer_txt);
        gxfifo_nota(l);
    }
    /* los 8 opcodes de error más frecuentes */
    memset(vistos, 0, sizeof vistos);
    n = snprintf(l, sizeof l, "gxdec: opcodes de error más frecuentes:");
    for (k = 0; k < 8; k++) {
        int mejor = -1;

        for (i = 0; i < 256; i++)
            if (!vistos[i] && est.op_err[i] && (mejor < 0 || est.op_err[i] > est.op_err[mejor])) mejor = i;
        if (mejor < 0) break;
        vistos[mejor] = 1;
        if (n > 0 && (size_t)n < sizeof l)
            n += snprintf(l + n, sizeof l - (size_t)n, " 0x%02x×%" PRIu32, mejor, est.op_err[mejor]);
    }
    if (est.op_fuera && n > 0 && (size_t)n < sizeof l)
        snprintf(l + n, sizeof l - (size_t)n, " (sin opcode: %" PRIu32 ")", est.op_fuera);
    if (k > 0 || est.op_fuera) gxfifo_nota(l);
    /* T7.9 (P3): el comparador de la sombra */
    if (modo_sombra) {
        snprintf(l, sizeof l,
                 "sombra de __GXData frente a gxdec (T7.9, SCON4_GXFIFO_GXDEC=2): %" PRIu32 " frames, %" PRIu32
                 " sin diferencias, %" PRIu32 " sin comparar (error de gxdec)",
                 sb_frames, sb_ok, sb_nocmp);
        gxfifo_nota(l);
        n = snprintf(l, sizeof l, "sombra: frames con diferencias por registro:");
        for (i = 0, k = 0; i < nsombra; i++) {
            if (!sb_dif[i]) continue;
            if (n > 0 && (size_t)n + 32 >= sizeof l) {
                gxfifo_nota(l);
                n = snprintf(l, sizeof l, "sombra: (sigue)");
            }
            n += snprintf(l + n, sizeof l - (size_t)n, " %s=%" PRIu32, sombra[i].nombre, sb_dif[i]);
            k++;
        }
        {
            static const char* const nc[8] = {"cpDispSrc", "cpDispSize", "cpDispStride", "cpDisp",
                                              "cpTexSrc",  "cpTexSize",  "cpTexStride",  "cpTex"};
            for (i = 0; i < 8; i++) {
                if (!sb_copia_dif[i]) continue;
                if ((size_t)n + 32 >= sizeof l) {
                    gxfifo_nota(l);
                    n = snprintf(l, sizeof l, "sombra: (sigue)");
                }
                n += snprintf(l + n, sizeof l - (size_t)n, " %s=%" PRIu32, nc[i], sb_copia_dif[i]);
                k++;
            }
        }
        if (k == 0) snprintf(l + n, sizeof l - (size_t)n, " ninguno");
        gxfifo_nota(l);
        /* cuántos se han llegado a comparar y cuáles nunca (la FIFO no los escribe o siempre están pendientes) */
        for (i = 0, k = 0; i < nsombra; i++) k += sb_cmp[i] != 0;
        n = snprintf(l, sizeof l, "sombra: comparados en algún frame %d de %d; nunca:", k, nsombra);
        for (i = 0; i < nsombra; i++) {
            if (sb_cmp[i]) continue;
            if (n > 0 && (size_t)n + 20 >= sizeof l) {
                gxfifo_nota(l);
                n = snprintf(l, sizeof l, "sombra: (sigue)");
            }
            n += snprintf(l + n, sizeof l - (size_t)n, " %s", sombra[i].nombre);
        }
        gxfifo_nota(l);
    }
}

int gxdiag_entorno(void) {
    const char* v = getenv("SCON4_GXFIFO_GXDEC");
    GxMemView m;

    /* RKO (26/11/26 13:03) — T9.3 (B): todos los gxdec de scon4-core (este, gxtrad/aurora, el nulo, el .dff) expanden la pseudo-orden del
     * modo diferido de O1 (gxdec.h); sin pseudo-órdenes en la FIFO no cambia nada */
    gxdec_expansor = gxfifo_expandir;
    if (!v || !*v || strcmp(v, "0") == 0) return 0;
    if (strcmp(v, "1") != 0 && strcmp(v, "2") != 0 && strcmp(v, "3") != 0) { /* T7.9 (P3): 2 = además, el comparador de la sombra; T9.3 (B): 3 */
        fprintf(stderr, "scon4: SCON4_GXFIFO_GXDEC: «%s» no vale (0 | 1 | 2 | 3)\n", v);
        return 2;
    }
    if (gx_fifo.modo != GXFIFO_BUFER) {
        fprintf(stderr, "scon4: SCON4_GXFIFO_GXDEC=%s necesita SCON4_GXFIFO=bufer (gxdec lee los bytes del frame)\n", v);
        return 2;
    }
    modo_sombra = strcmp(v, "2") == 0;
    modo_exp = strcmp(v, "3") == 0; /* T9.3 (B) */
    memset(bp_esc, 0, sizeof bp_esc), memset(cp_esc, 0, sizeof cp_esc), memset(xf_esc, 0, sizeof xf_esc);
    if (modo_sombra) {
        sb_tabla();
        memset(sb_dif, 0, sizeof sb_dif), memset(sb_copia_dif, 0, sizeof sb_copia_dif), memset(sb_cmp, 0, sizeof sb_cmp);
        sb_frames = sb_ok = sb_nocmp = 0;
    }
    m.base = (const uint8_t*)GMEM_HOST_BASE;
    m.size = GXDIAG_MEM1;
    gxdec_iniciar(&dg, &m);
    memset(&est, 0, sizeof est);
    gxfifo_diag(diag);
    gxfifo_nota("RKO — SCON4_GXFIFO_GXDEC=1 (T7.8): cuatro columnas más por frame, órdenes dibujos vértices resultado "
                "(ok | error=CÓDIGO,NOMBRE,pos=0xPOS,op=0xOP[,dl=0xDIR]), de gxdec con la RAM de consola y el registro "
                "de la GPU que persiste entre frames; resumen al final");
    if (modo_sombra) /* T7.9 (P3) */
        gxfifo_nota("RKO — SCON4_GXFIFO_GXDEC=2 (T7.9): y una columna más, sombra=ok | sombra=N,REG(s=0xSOMBRA,g=0xGXDEC),"
                    "REG2… (la sombra de __GXData frente al registro de gxdec; sin lo no escrito ni lo pendiente de "
                    "dirtyState) | sombra=- (frame con error de gxdec)");
    if (modo_exp) /* T9.3 (B) */
        gxfifo_nota("RKO — SCON4_GXFIFO_GXDEC=3 (T9.3): y una columna más, exp=BYTES,HASH,PSEUDO (la FIFO del frame tal como la ve gxdec, "
                    "con las pseudo-órdenes de O1 expandidas y sin las DL; FNV-1a 64; pseudo-órdenes expandidas en el frame)");
    atexit(resumen);
    return 0;
}
