/* RKO (20/11/26 01:25) — T8.16 (A): HERRAMIENTA. Lee un volcado de fotos de la cola de la DSP (SCON4_DSP_VOLCAR, port/src/musyx/hw_dolphin.c) y
 * lo pasa por audio/mx_lista.h. Uso:
 *   mx_lista_volcar FICHERO                 una línea por suceso (arranque, corte, parada, mudas, errores) con su tic, ms y hora virtual
 *   mx_lista_volcar FICHERO --resumen       totales: tics, errores, órdenes, voces, arranques/cortes/paradas, formatos, SRC, parches
 *   mx_lista_volcar FICHERO --voz N         la voz N subtrama a subtrama (suena, ratio, volúmenes L/R/S/AL/AR/BL/BR, envolvente)
 *   mx_lista_volcar FICHERO --tic N         el tic N entero (órdenes y voces)
 * Los volcados son datos del juego: en build/, nunca en el repo.
 * RKO (20/11/26 07:00) — T8.17 (A): el resumen cuenta también los ENVÍOS A LOS AUXILIARES (censo): voz·ms que suenan con el bit de AL/AR/AS/BL/BR/BS
 * en mixerCtrl y volumen distinto de 0, el volumen más alto, la primera vez (tic, voz, dirección de la muestra) y los tics con MIX_AUXA/B. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "audio/mx_lista.h"

static DspFoto foto;
static MxlTic tic;
static MxlEstado est;

/* la vida de cada voz sin bucle: el tic de arranque y cuántas muestras de salida hacen falta para pasar su fin (con ratio fijo) */
static struct { unsigned long long tic; double salidas; int valida; } vida[MXL_VOCES];
static unsigned long long vida_hist[8], vida_n;   /* (tic del corte − arranque) − tics para acabar la muestra: <-1, -1, 0, 1, 2, 3..9, >=10, ? */
/* RKO (20/11/26 07:00) — T8.17 (A): el censo de los auxiliares: por bus AL AR AS BL BR BS (3-8) */
static unsigned long long aux_ms[MXL_BUSES], aux_tics_a, aux_tics_b, aux_primer_tic[MXL_BUSES];
static unsigned aux_max[MXL_BUSES], aux_primera_voz[MXL_BUSES], aux_primera_dir[MXL_BUSES];

/* muestras de la fuente de dir_actual a dir_fin (incluidas) */
static double muestras_fuente(const MxlFuente* f) {
    if (f->dir_fin < f->dir_actual) return 0;
    if (f->formato == MXL_FMT_ADPCM) {   /* direcciones en medios bytes: cada trama de 16 = 2 de cabecera + 14 muestras */
        uint32_t a = f->dir_actual, b = f->dir_fin + 1;
        uint32_t ta = a / 16, tb = b / 16, ra = a % 16, rb = b % 16;
        long n = (long)(tb - ta) * 14 - (ra < 2 ? 0 : (long)ra - 2) + (rb < 2 ? 0 : (long)rb - 2);
        return (double)n;
    }
    return (double)(f->dir_fin - f->dir_actual + 1);
}

static int leer(FILE* fp, DspFoto* f) {
    char m[4];
    memset(f, 0, offsetof(DspFoto, trozo));
    if (fread(m, 1, 4, fp) != 4 || memcmp(m, "MXF1", 4) != 0) return 0;
    if (fread(&f->numero, 8, 1, fp) != 1 || fread(&f->tiempo, 8, 1, fp) != 1 || fread(&f->lista, 4, 1, fp) != 1 ||
        fread(&f->tam_primera, 4, 1, fp) != 1 || fread(&f->n_trozos, 4, 1, fp) != 1 || fread(&f->bytes, 4, 1, fp) != 1 ||
        fread(&f->recortada, 4, 1, fp) != 1)
        return 0;
    if (f->n_trozos > DSP_COLA_TROZOS || f->bytes > DSP_COLA_DATOS) return 0;
    if (fread(f->trozo, sizeof(DspColaTrozo), f->n_trozos, fp) != f->n_trozos) return 0;
    if (fread(f->datos, 1, f->bytes, fp) != f->bytes) return 0;
    return 1;
}

static const char* fmt(uint8_t f) { return f == MXL_FMT_ADPCM ? "ADPCM" : f == MXL_FMT_PCM16 ? "PCM16" : f == MXL_FMT_PCM8 ? "PCM8" : "?"; }

static void voz_ms(const MxlTic* t, const MxlVoz* z) {
    unsigned s;
    for (s = 0; s < MXL_MS; s++) {
        const MxlVozMs* m = &z->ms[s];
        printf("  tic %llu ms %u voz %2u %s ratio %08X src %u mix %04X L %5u%+d R %5u%+d S %5u%+d AL %5u%+d AR %5u%+d BL %5u%+d BR %5u%+d "
               "env %5u%+d\n",
               (unsigned long long)t->numero, s, z->indice, m->suena ? "SUENA" : "  -  ", m->ratio, m->src_select, m->mixer_ctrl,
               m->vol[MXL_BUS_L].v0, m->vol[MXL_BUS_L].delta, m->vol[MXL_BUS_R].v0, m->vol[MXL_BUS_R].delta, m->vol[MXL_BUS_S].v0,
               m->vol[MXL_BUS_S].delta, m->vol[MXL_BUS_AL].v0, m->vol[MXL_BUS_AL].delta, m->vol[MXL_BUS_AR].v0,
               m->vol[MXL_BUS_AR].delta, m->vol[MXL_BUS_BL].v0, m->vol[MXL_BUS_BL].delta, m->vol[MXL_BUS_BR].v0,
               m->vol[MXL_BUS_BR].delta, m->env.v0, m->env.delta);
    }
}

int main(int argc, char** argv) {
    FILE* fp;
    int resumen = 0, voz = -1, i;
    long long un_tic = -1;
    unsigned long long n = 0, err_n[8] = {0}, arr = 0, cor = 0, par = 0, mud = 0, ord = 0, parches = 0, suena_ms = 0, nfmt[256] = {0},
                       nsrc[8] = {0}, max_v = 0, ini_ms[5] = {0}, upd_off[98] = {0}, depop_no0 = 0, bucle = 0, vol_ok = 0, vol_mal = 0, rampa_ms = 0, env_ms = 0;
    if (argc < 2) {
        fprintf(stderr, "uso: %s FICHERO [--resumen | --voz N | --tic N]\n", argv[0]);
        return 2;
    }
    for (i = 2; i < argc; i++) {
        if (!strcmp(argv[i], "--resumen")) resumen = 1;
        else if (!strcmp(argv[i], "--voz") && i + 1 < argc) voz = atoi(argv[++i]);
        else if (!strcmp(argv[i], "--tic") && i + 1 < argc) un_tic = atoll(argv[++i]);
    }
    fp = fopen(argv[1], "rb");
    if (!fp) {
        perror(argv[1]);
        return 1;
    }
    mxl_iniciar(&est);
    while (leer(fp, &foto)) {
        int v;
        unsigned b, k;
        mxl_tic(&est, &foto, &tic);
        n++;
        ord += tic.n_ordenes;
        if (tic.n_voces > max_v) max_v = tic.n_voces;
        for (b = 0; b < 8; b++)
            if (tic.errores & (1u << b)) err_n[b]++;
        for (b = 0; b < MXL_ESTUDIOS; b++)
            if (tic.estudio[b].activo)
                for (k = 0; k < MXL_BUSES; k++)
                    if (tic.estudio[b].depop_inicio[k] || tic.estudio[b].depop_delta[k]) depop_no0++;
        /* las órdenes de actualización por desplazamiento (de la foto) */
        for (k = 0; k < foto.n_trozos; k++)
            if (foto.trozo[k].tipo == DSP_TROZO_PARCHE) {
                unsigned j;
                for (j = 0; j + 4 <= foto.trozo[k].bytes; j += 4) {
                    unsigned off = (unsigned)foto.datos[foto.trozo[k].off + j] << 8 | foto.datos[foto.trozo[k].off + j + 1];
                    if (off < 98) upd_off[off]++;
                }
            }
        if (un_tic >= 0 && (long long)tic.numero == un_tic) {
            printf("tic %llu t=%lld errores=%X ordenes=%u estudios=%u voces=%u salida=%08X surround=%08X\n",
                   (unsigned long long)tic.numero, (long long)tic.tiempo, tic.errores, tic.n_ordenes, tic.n_estudios, tic.n_voces,
                   tic.salida_dir, tic.surround_dir);
            for (b = 0; b < MXL_ESTUDIOS; b++)
                if (tic.estudio[b].activo)
                    printf(" estudio %u spb %08X main %08X auxA %u %08X/%08X auxB %u %08X/%08X dpl2 %u maestro %u voces %u\n", b,
                           tic.estudio[b].spb_dir, tic.estudio[b].main_dir, tic.estudio[b].aux_a, tic.estudio[b].aux_a_esc,
                           tic.estudio[b].aux_a_lee, tic.estudio[b].aux_b, tic.estudio[b].aux_b_esc, tic.estudio[b].aux_b_lee,
                           tic.estudio[b].dpl2, tic.estudio[b].maestro, tic.estudio[b].n_voces);
            for (v = 0; v < tic.n_voces; v++) {
                const MxlVoz* z = &tic.voz[v];
                printf(" voz %u pb %08X cadena %u arranca %u(ms %u) corta %u parada %u muda %u %s cur %06X loop %06X fin %06X bucle %u\n",
                       z->indice, z->pb_dir, z->en_cadena, z->arranca, z->ms_arranque, z->corta, z->ms_parada, z->muda,
                       fmt(z->fuente.formato), z->fuente.dir_actual, z->fuente.dir_bucle, z->fuente.dir_fin, z->fuente.bucle);
                voz_ms(&tic, z);
            }
        }
        /* la comprobación de los volúmenes: lo que deja la copia de la DSP al acabar el tic frente a lo que cree la CPU (DSPvoice.lastVol*,
         * +94: L R S La Ra Sa Lb Rb Sb, el orden de MXL_BUS_*; sal_setup_dspvol y salCheckVolErrorAndResetDelta lo avanzan lo mismo que
         * la rampa de la DSP) */
        for (k = 0; k < foto.n_trozos; k++)
            if (foto.trozo[k].tipo == DSP_TROZO_VOCES)
                for (v = 0; v < tic.n_voces; v++) {
                    const MxlVoz* z = &tic.voz[v];
                    unsigned at = foto.trozo[k].off + z->indice * 248u + 94u;
                    if (!z->en_cadena || z->muda || z->ms_parada < MXL_MS || (z->indice + 1u) * 248u > foto.trozo[k].bytes) continue;
                    for (b = 0; b < MXL_BUSES; b++) {
                        static const uint8_t vo[MXL_BUSES] = {9, 11, 23, 13, 15, 25, 17, 19, 21};
                        unsigned lv = (unsigned)foto.datos[at + b * 2] << 8 | foto.datos[at + b * 2 + 1];
                        if (est.pb[z->indice][vo[b]] == lv) vol_ok++;
                        else {
                            vol_mal++;
                            if (vol_mal <= 10 && resumen)
                                printf("  vol: tic %llu voz %u bus %u DSP %u CPU(lastVol) %u\n", (unsigned long long)tic.numero, z->indice, b,
                                       est.pb[z->indice][vo[b]], lv);
                        }
                    }
                }
        for (b = 0; b < MXL_ESTUDIOS; b++) {
            aux_tics_a += tic.estudio[b].activo && tic.estudio[b].aux_a;
            aux_tics_b += tic.estudio[b].activo && tic.estudio[b].aux_b;
        }
        for (v = 0; v < tic.n_voces; v++) {
            const MxlVoz* z = &tic.voz[v];
            for (b = 0; b < MXL_MS; b++) {
                unsigned q;
                for (q = MXL_BUS_AL; q < MXL_BUSES; q++)
                    if (z->ms[b].suena && (z->ms[b].buses >> q & 1) && (z->ms[b].vol[q].v0 || z->ms[b].vol[q].delta)) {
                        if (!aux_ms[q]) aux_primer_tic[q] = tic.numero, aux_primera_voz[q] = z->indice, aux_primera_dir[q] = z->fuente.dir_actual;
                        aux_ms[q]++;
                        if (z->ms[b].vol[q].v0 > aux_max[q]) aux_max[q] = z->ms[b].vol[q].v0;
                    }
                suena_ms += z->ms[b].suena;
                for (q = 0; q < MXL_BUSES; q++) rampa_ms += z->ms[b].suena && z->ms[b].vol[q].delta != 0;
                env_ms += z->ms[b].suena && z->ms[b].env.delta != 0;
            }
            if (z->arranca) {
                arr++;
                ini_ms[z->ms_arranque]++;
                nfmt[z->fuente.formato]++;
                nsrc[z->ms[z->ms_arranque].src_select & 7]++;
                bucle += z->fuente.bucle;
            }
            if (z->arranca) {
                vida[z->indice].valida = !z->fuente.bucle && z->ms[z->ms_arranque].ratio != 0;
                vida[z->indice].tic = tic.numero;
                if (vida[z->indice].valida)
                    vida[z->indice].salidas = muestras_fuente(&z->fuente) * 65536.0 / (double)z->ms[z->ms_arranque].ratio;
            } else if (z->corta && vida[z->indice].valida) {
                long d = (long)(tic.numero - vida[z->indice].tic) - (long)((vida[z->indice].salidas + 159.0) / 160.0);
                vida_hist[d < -1 ? 0 : d == -1 ? 1 : d == 0 ? 2 : d == 1 ? 3 : d == 2 ? 4 : d < 10 ? 5 : 6]++;
                vida_n++;
                vida[z->indice].valida = 0;
            }
            if (z->arranca && z->corta) vida_hist[7]++;
            cor += z->corta;
            par += z->ms_parada < MXL_MS;
            mud += z->muda;
            parches += z->n_parches;
            if (voz >= 0 && z->indice == voz) voz_ms(&tic, z);
            if (!resumen && voz < 0 && un_tic < 0 && (z->arranca || z->corta || z->ms_parada < MXL_MS || z->muda))
                printf("tic %llu t=%lld voz %2u%s%s%s%s ms_arr %u ms_par %u %s cur %06X loop %06X fin %06X bucle %u ratio %08X L %u R %u env "
                       "%u\n",
                       (unsigned long long)tic.numero, (long long)tic.tiempo, z->indice, z->arranca ? " ARRANCA" : "",
                       z->corta ? " CORTA" : "", z->ms_parada < MXL_MS ? " PARA" : "", z->muda ? " MUDA" : "", z->ms_arranque,
                       z->ms_parada, fmt(z->fuente.formato), z->fuente.dir_actual, z->fuente.dir_bucle, z->fuente.dir_fin,
                       z->fuente.bucle, z->ms[z->ms_arranque].ratio, z->ms[z->ms_arranque].vol[MXL_BUS_L].v0,
                       z->ms[z->ms_arranque].vol[MXL_BUS_R].v0, z->ms[z->ms_arranque].env.v0);
        }
        if (!resumen && voz < 0 && un_tic < 0 && tic.errores) printf("tic %llu errores %X\n", (unsigned long long)tic.numero, tic.errores);
    }
    fclose(fp);
    if (resumen) {
        unsigned k;
        printf("tics %llu, órdenes %llu (%.1f por tic), voces por tic hasta %llu, voz·ms sonando %llu\n", n, ord, n ? (double)ord / n : 0.0,
               max_v, suena_ms);
        printf("errores: recortada %llu orden %llu pb %llu parche %llu voces %llu salto %llu sin_fin %llu\n", err_n[0], err_n[1], err_n[2],
               err_n[3], err_n[4], err_n[5], err_n[6]);
        printf("arranques %llu (con bucle %llu; ms de arranque 0..4: %llu %llu %llu %llu %llu), cortes %llu, paradas %llu, mudas %llu, "
               "parches %llu\n",
               arr, bucle, ini_ms[0], ini_ms[1], ini_ms[2], ini_ms[3], ini_ms[4], cor, par, mud, parches);
        printf("formatos: ADPCM %llu PCM16 %llu PCM8 %llu; srcSelect 0/1/2: %llu %llu %llu; depop del SPB distinto de 0: %llu\n",
               nfmt[0], nfmt[0x0A], nfmt[0x19], nsrc[0], nsrc[1], nsrc[2], depop_no0);
        printf("voz·bus·ms con rampa %llu, voz·ms con envolvente que cambia %llu; volumen de la DSP al final del tic = lastVol de la CPU: %llu "
               "iguales, %llu distintos\n", rampa_ms, env_ms, vol_ok, vol_mal);
        printf("voces sin bucle cortadas (%llu): (tic del corte − arranque) − tics que tarda la DSP en pasar el fin de la muestra: <-1 %llu, -1 "
               "%llu, 0 %llu, 1 %llu, 2 %llu, 3-9 %llu, >=10 %llu; re-arranque sonando %llu\n",
               vida_n, vida_hist[0], vida_hist[1], vida_hist[2], vida_hist[3], vida_hist[4], vida_hist[5], vida_hist[6], vida_hist[7]);
        printf("auxiliares: tics con MIX_AUXA %llu, con MIX_AUXB %llu; voz·ms con envío (bus: voz·ms, volumen máx., primer tic/voz/dir):",
               aux_tics_a, aux_tics_b);
        for (k = MXL_BUS_AL; k < MXL_BUSES; k++)
            printf(" %s %llu %u %llu/%u/%06X", (const char*[]){"L", "R", "S", "AL", "AR", "AS", "BL", "BR", "BS"}[k], aux_ms[k], aux_max[k],
                   aux_primer_tic[k], aux_primera_voz[k], aux_primera_dir[k]);
        printf("\n");
        printf("órdenes de actualización por desplazamiento:");
        for (k = 0; k < 98; k++)
            if (upd_off[k]) printf(" %u:%llu", k, upd_off[k]);
        printf("\n");
    }
    return 0;
}
