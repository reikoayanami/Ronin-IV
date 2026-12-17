/* RKO (23/10/26 18:29) — T7.6: dff_info FICHERO.dff [--frames] [--volcar F SALIDA] — resumen de un FIFO log de Dolphin (port/src/gfx/dff.h):
 * cabecera, frames, bytes de FIFO y actualizaciones por tipo; después pasa todos los frames por gxdec (con el estado inicial
 * aplicado como órdenes de FIFO y las actualizaciones en su posición, a trozos) contando órdenes, dibujos, copias y errores, y
 * por gxtrad (frame entero, actualizaciones de golpe) contando lo que emitiría a aurora. --volcar escribe el texto canónico de
 * gxdec del frame F en SALIDA; --frames, una línea por frame. No es un ctest: los .dff del usuario no se versionan (build/t76/). */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "dff.h"
#include "gxdec.h"
#include "gxtrad.h"

typedef struct Cuenta {
    uint32_t calldl, copia_xfb, copia_tex, tlut, image3, dibujos, vertices, xfidx;
    FILE* volcado;
} Cuenta;

static int vis(void* ud, const GxRegFile* r, const GxCmd* c) {
    Cuenta* k = (Cuenta*)ud;
    (void)r;
    if (k->volcado != NULL) {
        char linea[1024];
        int n = gxdec_texto(c, linea, sizeof linea);
        /* RKO (23/10/26 18:49) — T7.6 (R): con la sangría de las DL, como gxdec_volcar y tools/gxfifo.py dff texto */
        if (n >= 0)
            fprintf(k->volcado, "%s%s%s\n", c->prof && c->tipo != GXDEC_FIN_DL ? "  " : "", linea,
                    (size_t)n >= sizeof linea ? " …" : "");
    }
    switch (c->tipo) {
    case GXDEC_CALL_DL: k->calldl++; break;
    case GXDEC_XF_INDX: k->xfidx++; break;
    case GXDEC_DIBUJO:
        k->dibujos++;
        k->vertices += c->nvtx;
        break;
    case GXDEC_BP:
        if (c->reg == 0x52) {
            if (c->valor & (1u << 14))
                k->copia_xfb++;
            else
                k->copia_tex++;
        } else if (c->reg == 0x65) {
            k->tlut++;
        } else if ((c->reg >= 0x94 && c->reg <= 0x97) || (c->reg >= 0xB4 && c->reg <= 0xB7)) {
            k->image3++;
        }
        break;
    default: break;
    }
    return 0;
}

static uint64_t bytes_salida;
static void sumidero(void* ud, const void* datos, uint32_t len) {
    (void)ud, (void)datos;
    bytes_salida += len;
}

/* actualizaciones de un frame que pisan (en parte) a otra anterior del mismo frame */
static uint32_t solapes(const DffFrame* fr) {
    uint32_t i, j, n = 0;
    for (i = 1; i < fr->n_act; i++) {
        const DffAct* a = &fr->act[i];
        for (j = 0; j < i; j++) {
            const DffAct* b = &fr->act[j];
            if ((uint64_t)a->dir < (uint64_t)b->dir + b->tam && (uint64_t)b->dir < (uint64_t)a->dir + a->tam) {
                n++;
                break;
            }
        }
    }
    return n;
}

int main(int argc, char** argv) {
    static Dff d;
    static GxDec dec;
    static GxTrad tr;
    static GxRegFile ref;
    DffRepro rp;
    Cuenta k;
    uint32_t f, i, tipos[5] = {0, 0, 0, 0, 0}, tbytes[5] = {0, 0, 0, 0, 0}, ntrozos = 0, errores = 0, tarde = 0, sol = 0;
    uint32_t dif_bp = 0, dif_cp = 0, dif_xf = 0, dif_xfreg = 0, n_estado, err_trad = 0;
    int rc, volcar = -1, por_frame = 0, a;
    const char* salida = NULL;
    uint8_t* est;
    GxTradStats st;

    if (argc < 2) {
        fprintf(stderr, "uso: %s FICHERO.dff [--frames] [--volcar F SALIDA]\n", argv[0]);
        return 2;
    }
    for (a = 2; a < argc; a++) {
        if (strcmp(argv[a], "--frames") == 0) {
            por_frame = 1;
        } else if (strcmp(argv[a], "--volcar") == 0 && a + 2 < argc) {
            volcar = atoi(argv[a + 1]);
            salida = argv[a + 2];
            a += 2;
        } else {
            fprintf(stderr, "dff_info: opción desconocida %s\n", argv[a]);
            return 2;
        }
    }
    rc = dff_abrir(&d, argv[1]);
    if (rc != DFF_OK) {
        fprintf(stderr, "dff_info: %s\n", d.error);
        return 1;
    }
    printf("fichero %s: %llu bytes, host %s\n", argv[1], (unsigned long long)d.tam, d.le ? "little-endian" : "big-endian");
    printf("cabecera: versión %u (lector mínimo %u), juego «%s», banderas %u, MEM1 0x%08x, MEM2 0x%08x%s\n", d.cab.version,
           d.cab.version_min, d.cab.juego, d.cab.banderas, d.cab.mem1, d.cab.mem2, d.efb_roto ? ", copias del EFB rotas" : "");
    printf("  BP %u@%llu CP %u@%llu XF %u@%llu regs XF %u@%llu TMEM %u@%llu frames %u@%llu\n", d.cab.bp_n,
           (unsigned long long)d.cab.bp_desp, d.cab.cp_n, (unsigned long long)d.cab.cp_desp, d.cab.xf_n,
           (unsigned long long)d.cab.xf_desp, d.cab.xf_reg_n, (unsigned long long)d.cab.xf_reg_desp, d.cab.tmem_tam,
           (unsigned long long)d.cab.tmem_desp, d.cab.n_frames, (unsigned long long)d.cab.frames_desp);
    for (f = 0; f < d.n_frames; f++) {
        const DffFrame* fr = &d.frames[f];
        tarde += fr->n_tarde;
        sol += solapes(fr);
        for (i = 0; i < fr->n_act; i++) {
            unsigned t = fr->act[i].tipo == 1 ? 0 : fr->act[i].tipo == 2 ? 1 : fr->act[i].tipo == 4 ? 2 : fr->act[i].tipo == 8 ? 3 : 4;
            tipos[t]++;
            tbytes[t] += fr->act[i].tam;
        }
    }
    printf("frames %u: FIFO %llu bytes; actualizaciones %u (%llu bytes): textura %u (%u B), XF %u (%u B), vértices %u (%u B), "
           "TMEM %u (%u B), otras %u; desordenadas %u, tras el fin de la FIFO %u, que pisan otra del mismo frame %u\n",
           d.n_frames, (unsigned long long)d.bytes_fifo, d.n_acts, (unsigned long long)d.bytes_act, tipos[0], tbytes[0],
           tipos[1], tbytes[1], tipos[2], tbytes[2], tipos[3], tbytes[3], tipos[4], d.desordenadas, tarde, sol);
    {
        uint32_t tmem_no0 = 0;
        for (i = 0; d.tmem != NULL && i < d.tmem_tam; i++) tmem_no0 += d.tmem[i] != 0;
        printf("TMEM grabada: %u bytes distintos de 0\n", tmem_no0);
    }

    /* gxdec: estado inicial como FIFO y frames a trozos */
    if (dff_repro_iniciar(&rp, &d, 1) != DFF_OK) {
        fprintf(stderr, "dff_info: sin memoria para la RAM\n");
        return 1;
    }
    n_estado = dff_estado_fifo(&d, DFF_ESTADO_TLUT, NULL, 0);
    est = (uint8_t*)malloc(n_estado);
    if (est == NULL) return 1;
    dff_estado_fifo(&d, DFF_ESTADO_TLUT, est, n_estado);
    gxdec_iniciar(&dec, &rp.mem);
    memset(&k, 0, sizeof k);
    rc = gxdec_run(&dec, est, n_estado, vis, &k);
    dff_estado_regfile(&d, &ref);
    for (i = 0; i < 256; i++) dif_bp += !dff_bp_disparador(i) && dec.r.bp[i] != ref.bp[i];
    for (i = 0; i < 256; i++) dif_cp += dec.r.cp[i] != ref.cp[i];
    for (i = 0; i < GXDEC_XF_MEM; i++) dif_xf += dec.r.xf_mem[i] != ref.xf_mem[i];
    for (i = 0; i < GXDEC_XF_REG; i++) dif_xfreg += !dff_xf_desconocido(0x1000u + i) && dec.r.xf_reg[i] != ref.xf_reg[i];
    printf("estado inicial: %u bytes de FIFO (%u TLUT recargadas), gxdec %d; distintos del grabado: BP %u, CP %u, XF %u, "
           "regs XF %u", n_estado, k.tlut, rc, dif_bp, dif_cp, dif_xf, dif_xfreg);
    dif_bp = 0;
    for (i = 0; i < 256; i++) dif_bp += dff_bp_disparador(i) && ref.bp[i] != 0;
    dif_xfreg = 0;
    for (i = 0; i < GXDEC_XF_REG; i++) dif_xfreg += dff_xf_desconocido(0x1000u + i) && ref.xf_reg[i] != 0;
    printf(" (disparadores grabados ≠ 0: %u; XF desconocidos ≠ 0: %u)\n", dif_bp, dif_xfreg);

    memset(&k, 0, sizeof k);
    dec.n_ordenes = dec.n_dibujos = dec.n_vertices = 0;
    for (f = 0; f < d.n_frames; f++) {
        const uint8_t* p;
        uint32_t n, ord0 = dec.n_ordenes, dib0 = dec.n_dibujos, vtx0 = dec.n_vertices, ap0 = rp.aplicadas, tex0 = k.copia_tex;
        uint32_t tl0 = k.tlut, tr0 = ntrozos;
        FILE* vf = NULL;
        if ((int)f == volcar) {
            vf = fopen(salida, "w");
            k.volcado = vf;
        }
        dff_repro_frame(&rp, f);
        while (dff_repro_trozo(&rp, &p, &n)) {
            ntrozos++;
            rc = gxdec_run(&dec, p, n, vis, &k);
            if (rc != GXDEC_OK) {
                errores++;
                /* RKO (23/10/26 18:49) — T7.6 (R): err_pos es del trozo; en la FIFO del frame, + el inicio del trozo (en una
                 * DL, la posición es de la DL y la línea va sangrada, como en el texto canónico) */
                uint32_t en_frame = dec.err_pos + (uint32_t)(p - d.frames[f].fifo);
                printf("  frame %u: gxdec %d en +%u del frame (prof %u), %u órdenes antes\n", f, rc,
                       dec.err_prof ? dec.err_pos : en_frame, (unsigned)dec.err_prof, dec.n_ordenes - ord0);
                if (vf != NULL)
                    fprintf(vf, "%sERROR %d @%x\n", dec.err_prof ? "  " : "", rc, dec.err_prof ? dec.err_pos : en_frame);
                break;
            }
        }
        if (vf != NULL) {
            fclose(vf);
            k.volcado = NULL;
        }
        if (por_frame) {
            const DffFrame* fr = &d.frames[f];
            uint64_t b = 0;
            for (i = 0; i < fr->n_act; i++) b += fr->act[i].tam;
            printf("  frame %2u: FIFO %7u bytes (consola %08x-%08x), %3u actualizaciones (%7llu bytes, %u pisan), %3u trozos, "
                   "%6u órdenes, %5u dibujos, %6u vértices, %2u copias a textura, %3u TLUT\n",
                   f, fr->fifo_tam, fr->fifo_ini, fr->fifo_fin, rp.aplicadas - ap0, (unsigned long long)b, solapes(fr),
                   ntrozos - tr0, dec.n_ordenes - ord0, dec.n_dibujos - dib0, dec.n_vertices - vtx0, k.copia_tex - tex0,
                   k.tlut - tl0);
        }
    }
    printf("gxdec (a trozos): %u trozos, %u órdenes, %u dibujos, %u vértices, %u XFIDX, %u CALL_DL, %u copias a XFB, %u copias a "
           "textura, %u cargas de TLUT, %u BP image3; frames con error %u; actualizaciones aplicadas %u (%llu bytes), fuera "
           "de MEM1 %u\n",
           ntrozos, dec.n_ordenes, dec.n_dibujos, dec.n_vertices, k.xfidx, k.calldl, k.copia_xfb, k.copia_tex, k.tlut, k.image3,
           errores, rp.aplicadas, (unsigned long long)rp.bytes, rp.fuera);

    /* gxtrad: frame entero, como lo verá aurora */
    memset(&st, 0, sizeof st);
    dff_repro_cerrar(&rp);
    dff_repro_iniciar(&rp, &d, 1);
    gxtrad_iniciar(&tr, sumidero, NULL);
    dff_estado_regfile(&d, &ref);
    gxtrad_restaurar(&tr, &ref);
    {
        uint32_t fin = 0, tl = 0;
        uint64_t tras_estado;
        rc = gxtrad_frame(&tr, est, n_estado, &rp.mem); /* solo las TLUT y el resto del estado, otra vez */
        tl = tr.st.tlut;
        tras_estado = bytes_salida;
        for (f = 0; f < d.n_frames; f++) {
            const uint8_t* p;
            uint32_t n;
            dff_repro_frame_entero(&rp, f, &p, &n);
            rc = gxtrad_frame(&tr, p, n, &rp.mem);
            if (rc != GXDEC_OK) {
                err_trad++;
                printf("  frame %u: gxtrad %d en +%u\n", f, rc, tr.es.dec.err_pos);
            }
            fin += tr.es.fin_frame;
            st.arrays += tr.st.arrays, st.texobj += tr.st.texobj, st.tlut += tr.st.tlut, st.copias += tr.st.copias;
            st.xf_reescritas += tr.st.xf_reescritas, st.dibujos_recortados += tr.st.dibujos_recortados;
            st.dibujos_quitados += tr.st.dibujos_quitados, st.tlut_sin_ranura += tr.st.tlut_sin_ranura;
            st.tex_fuera += tr.st.tex_fuera, st.lod_corregidos += tr.st.lod_corregidos, st.bytes_hash += tr.st.bytes_hash;
        }
        printf("gxtrad (frame entero): estado %llu bytes (%u TLUT), frames %llu bytes; LOAD_ARRAYBASE %u, LOAD_TEXOBJ %u, "
               "LOAD_TLUT %u, copias %u, XF reescritas %u, dibujos recortados %u y quitados %u, TLUT sin ranura %u, texturas "
               "fuera %u, LOD corregidos %u, bytes hasheados %llu, fines de frame %u, frames con error %u\n",
               (unsigned long long)tras_estado, tl, (unsigned long long)(bytes_salida - tras_estado), st.arrays, st.texobj,
               st.tlut, st.copias, st.xf_reescritas, st.dibujos_recortados, st.dibujos_quitados, st.tlut_sin_ranura,
               st.tex_fuera, st.lod_corregidos, (unsigned long long)st.bytes_hash, fin, err_trad);
    }
    gxtrad_cerrar(&tr);
    dff_repro_cerrar(&rp);
    free(est);
    dff_cerrar(&d);
    return errores || err_trad ? 3 : 0;
}
