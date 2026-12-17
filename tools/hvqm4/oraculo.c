/* RKO (22/11/26 23:40) — T8.19 (C): oráculo de Tilka para los vídeos HVQM4 de G4NJDA. Envoltorio nativo (fuera del port) del
 * decodificador de Tilka/hvqm4 (h4m_audio_decode.c, LGPL-2.0-or-later declarada en su README; NO se copia aquí: se incluye desde el
 * árbol extraído del espejo con -DTILKA_C="ruta"). Lee los 4 .h4m de la ISO por el FST, en memoria (sin extraer nada a disco), y saca:
 *   OUT/fotogramas.tsv  fichero idx tipo disp sha1Y sha1U sha1V fnvY fnvU fnvV   (un fotograma por fila, en orden de decodificación)
 *   OUT/audio.tsv       fichero trama gop tipo muestras sha1 [ffmpeg]   (PCM s16 little-endian intercalado ch0,ch1 por trama)
 *   OUT/<fichero>.wav   el PCM entero de Tilka (solo con --wav)
 *   OUT/resumen.txt     cabeceras, cuentas I/P/B, muestras, sha1 del .h4m y la comparación con FFmpeg
 * Formato pactado con D en build/t819/AVISOS.md (23:39; columnas fnv a petición de D, 23:44). Uso:
 *   oraculo ISO OUT [--relleno N] [--wav] [--solo NOMBRE] [--ppm IDX RUTA]
 * --relleno N: valor de los 3 bytes de sobrelectura tras cada fotograma (getBit/getByte leen hasta 3 de más; por defecto 0). Sirve
 * para comprobar que la salida no depende de ellos. Con -DCON_FFMPEG se enlaza libavcodec y cada trama se decodifica también con
 * adpcm_ima_hvqm4 (paquete = be16 tipo de trama + carga útil, como lo arma el demuxer de FFmpeg) y se compara muestra a muestra. */
#define NATIVE 1
#define HVQM4_FFMPEG 1 /* quita el main() de Tilka */
#include TILKA_C

#include <errno.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
#ifdef CON_FFMPEG
#include <libavcodec/avcodec.h>
#include <libavutil/channel_layout.h>
#endif

/* ---- SHA-1 (FIPS 180-4), propio ---- */
typedef struct { uint32_t h[5]; uint64_t n; uint8_t b[64]; uint32_t nb; } Sha1;
static uint32_t rol(uint32_t x, int k) { return (x << k) | (x >> (32 - k)); }
static void sha1_blk(Sha1 *s, const uint8_t *p)
{
    uint32_t w[80], a = s->h[0], b = s->h[1], c = s->h[2], d = s->h[3], e = s->h[4];
    for (int i = 0; i < 16; i++) w[i] = (uint32_t)p[4*i] << 24 | (uint32_t)p[4*i+1] << 16 | (uint32_t)p[4*i+2] << 8 | p[4*i+3];
    for (int i = 16; i < 80; i++) w[i] = rol(w[i-3] ^ w[i-8] ^ w[i-14] ^ w[i-16], 1);
    for (int i = 0; i < 80; i++) {
        uint32_t f, k;
        if (i < 20) { f = (b & c) | (~b & d); k = 0x5A827999; }
        else if (i < 40) { f = b ^ c ^ d; k = 0x6ED9EBA1; }
        else if (i < 60) { f = (b & c) | (b & d) | (c & d); k = 0x8F1BBCDC; }
        else { f = b ^ c ^ d; k = 0xCA62C1D6; }
        uint32_t t = rol(a, 5) + f + e + k + w[i];
        e = d; d = c; c = rol(b, 30); b = a; a = t;
    }
    s->h[0] += a; s->h[1] += b; s->h[2] += c; s->h[3] += d; s->h[4] += e;
}
static void sha1_ini(Sha1 *s) { *s = (Sha1){{0x67452301, 0xEFCDAB89, 0x98BADCFE, 0x10325476, 0xC3D2E1F0}, 0, {0}, 0}; }
static void sha1_add(Sha1 *s, const void *v, size_t n)
{
    const uint8_t *p = v;
    s->n += n;
    while (n) {
        if (s->nb == 0 && n >= 64) { sha1_blk(s, p); p += 64; n -= 64; continue; }
        s->b[s->nb++] = *p++; n--;
        if (s->nb == 64) { sha1_blk(s, s->b); s->nb = 0; }
    }
}
static void sha1_hex(Sha1 *s, char out[41])
{
    uint64_t bits = s->n * 8;
    uint8_t pad = 0x80, z = 0, len[8];
    sha1_add(s, &pad, 1);
    while (s->nb != 56) sha1_add(s, &z, 1);
    for (int i = 0; i < 8; i++) len[i] = (uint8_t)(bits >> (56 - 8 * i));
    sha1_add(s, len, 8);
    for (int i = 0; i < 5; i++) sprintf(out + 8 * i, "%08x", s->h[i]);
}
static void sha1_de(const void *p, size_t n, char out[41]) { Sha1 s; sha1_ini(&s); sha1_add(&s, p, n); sha1_hex(&s, out); }
/* RKO (22/11/26 23:44) — T8.19 (C): FNV-1a de 32 bits sobre palabras de 32 bits big-endian (pedido de D: se calcula en el juego con un
 * gancho PPC del T-DOL, donde SHA-1 no es práctico). h = 0x811C9DC5; por palabra w: h = (h ^ w) * 0x01000193. n múltiplo de 4. */
static uint32_t fnv_pal(const uint8_t *p, size_t n)
{
    uint32_t h = 0x811C9DC5u;
    for (size_t i = 0; i + 4 <= n; i += 4) h = (h ^ ((uint32_t)p[i] << 24 | (uint32_t)p[i+1] << 16 | (uint32_t)p[i+2] << 8 | p[i+3])) * 0x01000193u;
    return h;
}

/* ---- ISO de GameCube: FST ---- */
static uint32_t be32(const uint8_t *p) { return (uint32_t)p[0] << 24 | (uint32_t)p[1] << 16 | (uint32_t)p[2] << 8 | p[3]; }
static void lee_iso(int fd, uint64_t off, void *dst, size_t n)
{
    size_t hecho = 0;
    while (hecho < n) {
        ssize_t r = pread(fd, (uint8_t *)dst + hecho, n - hecho, (off_t)(off + hecho));
        if (r <= 0) { fprintf(stderr, "oraculo: lectura de la ISO fallida en 0x%llx\n", (unsigned long long)(off + hecho)); exit(1); }
        hecho += (size_t)r;
    }
}
/* Busca "movie/<nombre>" en el FST; devuelve el fichero en memoria (malloc) y su tamaño. */
static uint8_t *lee_fichero_fst(int fd, const char *ruta, uint32_t *tam)
{
    uint8_t cab[0x440];
    lee_iso(fd, 0, cab, sizeof cab);
    uint32_t fst_off = be32(cab + 0x424), fst_tam = be32(cab + 0x428);
    uint8_t *fst = malloc(fst_tam);
    lee_iso(fd, fst_off, fst, fst_tam);
    uint32_t n = be32(fst + 8);
    const char *strs = (const char *)fst + 12 * n;
    /* recorrido con pila de directorios: la entrada i de directorio acaba en «next» (campo 2) */
    char dir[8][64]; uint32_t fin[8]; int prof = 0;
    uint8_t *res = NULL;
    for (uint32_t i = 1; i < n && !res; i++) {
        while (prof > 0 && i >= fin[prof - 1]) prof--;
        const uint8_t *e = fst + 12 * i;
        const char *nom = strs + (be32(e) & 0xFFFFFF);
        if (e[0] == 1) { snprintf(dir[prof], 64, "%s", nom); fin[prof] = be32(e + 8); prof++; continue; }
        char completo[256] = "";
        for (int k = 0; k < prof; k++) { strcat(completo, dir[k]); strcat(completo, "/"); }
        strcat(completo, nom);
        if (!strcmp(completo, ruta)) {
            *tam = be32(e + 8);
            res = malloc(*tam);
            lee_iso(fd, be32(e + 4), res, *tam);
        }
    }
    free(fst);
    if (!res) { fprintf(stderr, "oraculo: %s no está en el FST\n", ruta); exit(1); }
    return res;
}

/* ---- decodificación ---- */
static FILE *f_fot, *f_aud, *f_res;
static int relleno = 0, con_wav = 0;
static long volcar = -1; static const char *volcar_ruta; /* --ppm IDX RUTA: RGB de un fotograma, solo para mirarlo */

/* Como decode_video de Tilka, sin volcar PPM: decodifica, hashea los tres planos de present y rota los búferes. */
static void fotograma(Player *pl, FILE *in, const char *nom, uint32_t idx, uint32_t gop_start, uint16_t tipo, uint32_t tam,
                      uint32_t cuenta[3])
{
    uint8_t *f = malloc(tam + 3);
    memset(f + tam, relleno, 3);
    if (fread(f, tam, 1, in) != 1) { fprintf(stderr, "oraculo: fotograma corto\n"); exit(1); }
    uint32_t disp = read32(f);
    if (tipo != B_FRAME) { void *t = pl->past; pl->past = pl->future; pl->future = t; }
    SeqObj *so = &pl->seqobj;
    char c;
    switch (tipo) {
    case I_FRAME: c = 'I'; cuenta[0]++; HVQM4DecodeIpic(so, f + 4, pl->present); break;
    case P_FRAME: c = 'P'; cuenta[1]++; HVQM4DecodePpic(so, f + 4, pl->present, pl->past); break;
    case B_FRAME: c = 'B'; cuenta[2]++; HVQM4DecodeBpic(so, f + 4, pl->present, pl->past, pl->future); break;
    default: fprintf(stderr, "oraculo: tipo de fotograma 0x%x\n", tipo); exit(1);
    }
    free(f);
    uint32_t w = so->width, h = so->height, wc = w / so->h_samp, hc = h / so->v_samp;
    const uint8_t *p = pl->present;
    char hy[41], hu[41], hv[41];
    sha1_de(p, (size_t)w * h, hy);
    sha1_de(p + (size_t)w * h, (size_t)wc * hc, hu);
    sha1_de(p + (size_t)w * h + (size_t)wc * hc, (size_t)wc * hc, hv);
    size_t ny = (size_t)w * h, nc = (size_t)wc * hc;
    fprintf(f_fot, "%s\t%u\t%c\t%u\t%s\t%s\t%s\t%08x\t%08x\t%08x\n", nom, idx, c, gop_start + disp, hy, hu, hv,
            fnv_pal(p, ny), fnv_pal(p + ny, nc), fnv_pal(p + ny + nc, nc));
    if ((long)idx == volcar) dumpRGB(pl, volcar_ruta);
    if (tipo != B_FRAME) { void *t = pl->present; pl->present = pl->future; pl->future = t; }
}

#ifdef CON_FFMPEG
static AVCodecContext *ff;
static AVPacket *ffp;
static AVFrame *ffr;
static void ff_abre(int canales, int hz)
{
    const AVCodec *cod = avcodec_find_decoder(AV_CODEC_ID_ADPCM_IMA_HVQM4);
    if (!cod) { fprintf(stderr, "oraculo: FFmpeg sin adpcm_ima_hvqm4\n"); exit(1); }
    ff = avcodec_alloc_context3(cod);
    av_channel_layout_default(&ff->ch_layout, canales);
    ff->sample_rate = hz;
    if (avcodec_open2(ff, cod, NULL) < 0) { fprintf(stderr, "oraculo: avcodec_open2\n"); exit(1); }
    ffp = av_packet_alloc(); ffr = av_frame_alloc();
}
static void ff_cierra(void) { avcodec_free_context(&ff); av_packet_free(&ffp); av_frame_free(&ffr); }
/* Decodifica una trama (tipo + carga) y deja en *out las muestras intercaladas; devuelve cuántas (por canal). */
static int ff_trama(uint16_t tipo, const uint8_t *carga, uint32_t tam, int16_t **out)
{
    av_new_packet(ffp, (int)tam + 2);
    ffp->data[0] = tipo >> 8; ffp->data[1] = tipo & 0xFF;
    memcpy(ffp->data + 2, carga, tam);
    if (avcodec_send_packet(ff, ffp) < 0) { fprintf(stderr, "oraculo: send_packet\n"); exit(1); }
    av_packet_unref(ffp);
    int total = 0, ch = ff->ch_layout.nb_channels;
    *out = NULL;
    while (avcodec_receive_frame(ff, ffr) == 0) {
        if (ffr->format != AV_SAMPLE_FMT_S16) { fprintf(stderr, "oraculo: formato de FFmpeg %d\n", ffr->format); exit(1); }
        *out = realloc(*out, (size_t)(total + ffr->nb_samples) * ch * 2);
        memcpy(*out + (size_t)total * ch, ffr->data[0], (size_t)ffr->nb_samples * ch * 2);
        total += ffr->nb_samples;
        av_frame_unref(ffr);
    }
    return total;
}
#endif

static void escribe_wav_cab(FILE *w, uint32_t muestras, uint32_t hz, int ch)
{
    uint8_t cab[0x2c];
    make_wav_header(cab, (int32_t)muestras, (int32_t)hz, ch);
    fseek(w, 0, SEEK_SET);
    fwrite(cab, 1, sizeof cab, w);
}

static void un_video(int fd, const char *nom, const char *out)
{
    char ruta[64];
    snprintf(ruta, sizeof ruta, "movie/%s.h4m", nom);
    uint32_t tam;
    uint8_t *datos = lee_fichero_fst(fd, ruta, &tam);
    char sha[41];
    sha1_de(datos, tam, sha);
    FILE *in = fmemopen(datos, tam, "rb");
    uint8_t raw[0x44];
    if (fread(raw, 1, 0x44, in) != 0x44) exit(1);
    HVQM4_header h;
    load_header(&h, raw);
    fprintf(f_res, "== %s: %u B, sha1 %s, HVQM4 %s, %ux%u, %ux%u, %u µs/fot., %u GOP, %u fot. de vídeo, %u tramas de audio, "
            "%u Hz, %u canales, trama máx. 0x%x\n", ruta, tam, sha, h.version == HVQM4_15 ? "1.5" : "1.3", h.hres, h.vres,
            h.hsamp, h.vsamp, h.usec_per_frame, h.blocks, h.video_frames, h.audio_frames, h.audio_srate, h.audio_channels,
            h.audio_frame_sz);

    HVQM4InitDecoder();
    Player pl;
    HVQM4InitSeqObj(&pl.seqobj, (VideoInfo *)&h.hres);
    VideoState *st = calloc(1, HVQM4BuffSize(&pl.seqobj));
    st->padding[0] = h.version == HVQM4_15; /* como el main de Tilka */
    HVQM4SetBuffer(&pl.seqobj, st);
    decv_init(&pl);

    FILE *wav = NULL;
    if (con_wav && h.audio_frames) {
        char rw[512];
        snprintf(rw, sizeof rw, "%s/%s.wav", out, nom);
        wav = fopen(rw, "wb");
        escribe_wav_cab(wav, 0, h.audio_srate, h.audio_channels);
    }
#ifdef CON_FFMPEG
    if (h.audio_frames) ff_abre(h.audio_channels, (int)h.audio_srate);
    uint64_t ff_iguales = 0, ff_distintas = 0, ff_tramas_dist = 0; long ff_extra = 0;
#endif
    uint32_t cuenta[3] = {0}, tot_vid = 0, tot_aud = 0, tot_muestras = 0, aud_tipo1 = 0, aud_tipo1_mal = 0;
    for (uint32_t b = 0; b < h.blocks; b++) {
        get32(in);
        uint32_t tam_blq = get32(in), nvid = get32(in), naud = get32(in);
        expect32(0x01000000, in);
        long ini = ftell(in);
        struct audio_state as;
        as.ch = calloc(h.audio_channels ? h.audio_channels : 1, sizeof(*as.ch));
        int first_aud = 1;
        uint32_t v = 0, a = 0;
        while (a < naud || v < nvid) {
            uint16_t id1 = get16(in), id2 = get16(in);
            uint32_t ft = get32(in);
            if (id1 == 1) {
                fotograma(&pl, in, nom, tot_vid + v, tot_vid, id2, ft, cuenta);
                v++;
            } else if (id1 == 0) {
                long ai = ftell(in);
                const uint8_t *carga = datos + ai;
                uint32_t m = get32(in);
                if (first_aud) { aud_tipo1++; if (id2 != 1) aud_tipo1_mal++; }
                else if (id2 != 2) aud_tipo1_mal++;
                char *pcm = NULL; size_t npcm = 0;
                FILE *mem = open_memstream(&pcm, &npcm);
                decode_audio(&as, first_aud, m, in, mem, h.audio_channels);
                fclose(mem);
                first_aud = 0;
                long hecho = ftell(in) - ai;
                if (hecho > (long)ft) { fprintf(stderr, "oraculo: trama de audio larga\n"); exit(1); }
                fseek(in, ai + ft, SEEK_SET);
                char hs[41];
                sha1_de(pcm, npcm, hs); /* decode_audio escribe int16 del anfitrión: little-endian en x86-64 */
                fprintf(f_aud, "%s\t%u\t%u\t%u\t%u\t%s", nom, tot_aud, b, id2, m, hs);
#ifdef CON_FFMPEG
                int16_t *fs = NULL;
                int nf = ff_trama(id2, carga, ft, &fs);
                uint32_t comun = (uint32_t)nf < m ? (uint32_t)nf : m;
                uint64_t dist = 0;
                for (uint32_t k = 0; k < comun * h.audio_channels; k++) dist += fs[k] != ((int16_t *)pcm)[k];
                ff_extra += (long)nf - (long)m;
                ff_iguales += comun * h.audio_channels - dist; ff_distintas += dist;
                if (dist || (uint32_t)nf < m) ff_tramas_dist++;
                char hf[41];
                sha1_de(fs, (size_t)comun * h.audio_channels * 2, hf);
                fprintf(f_aud, "\t%s\t%d", hf, nf);
                free(fs);
#else
                (void)carga;
#endif
                fputc('\n', f_aud);
                if (wav) fwrite(pcm, 1, npcm, wav);
                free(pcm);
                tot_muestras += m;
                a++; tot_aud++;
            } else { fprintf(stderr, "oraculo: id de trama 0x%x\n", id1); exit(1); }
        }
        free(as.ch);
        if (v != nvid || a != naud || ftell(in) != ini + (long)tam_blq) { fprintf(stderr, "oraculo: bloque %u descuadrado\n", b); exit(1); }
        tot_vid += v;
    }
    long fin = ftell(in);
    if (tot_vid != h.video_frames || tot_aud != h.audio_frames) { fprintf(stderr, "oraculo: cuentas totales\n"); exit(1); }
    fprintf(f_res, "   fotogramas %u = %u I + %u P + %u B; muestras de audio %u (%u tramas, %u de tipo 1 = una por GOP; "
            "tipos que no casan con «primera del GOP»: %u); fin de los bloques en 0x%lx (%ld B antes del final)\n",
            tot_vid, cuenta[0], cuenta[1], cuenta[2], tot_muestras, tot_aud, aud_tipo1, aud_tipo1_mal, fin, (long)tam - fin);
#ifdef CON_FFMPEG
    if (h.audio_frames) {
        fprintf(f_res, "   FFmpeg adpcm_ima_hvqm4 (%s): valores iguales %llu, distintos %llu, tramas con diferencia %llu; "
                "muestras de más de FFmpeg (relleno de la trama) %ld en total\n", LIBAVCODEC_IDENT,
                (unsigned long long)ff_iguales, (unsigned long long)ff_distintas, (unsigned long long)ff_tramas_dist, ff_extra);
        ff_cierra();
    }
#endif
    if (wav) { escribe_wav_cab(wav, tot_muestras, h.audio_srate, h.audio_channels); fclose(wav); }
    fclose(in);
    free(st); free(pl.past); free(pl.present); free(pl.future); free(datos);
}

int main(int argc, char **argv)
{
    if (argc < 3) { fprintf(stderr, "uso: oraculo ISO OUT [--relleno N] [--wav] [--solo NOMBRE]\n"); return 2; }
    const char *solo = NULL;
    for (int i = 3; i < argc; i++) {
        if (!strcmp(argv[i], "--relleno") && i + 1 < argc) relleno = (int)strtol(argv[++i], NULL, 0);
        else if (!strcmp(argv[i], "--wav")) con_wav = 1;
        else if (!strcmp(argv[i], "--solo") && i + 1 < argc) solo = argv[++i];
        else if (!strcmp(argv[i], "--ppm") && i + 2 < argc) { volcar = strtol(argv[++i], NULL, 0); volcar_ruta = argv[++i]; }
        else { fprintf(stderr, "oraculo: opción %s\n", argv[i]); return 2; }
    }
    int fd = open(argv[1], O_RDONLY);
    if (fd < 0) { perror(argv[1]); return 1; }
    mkdir(argv[2], 0755);
    char r[512];
    snprintf(r, sizeof r, "%s/fotogramas.tsv", argv[2]); f_fot = fopen(r, "w");
    snprintf(r, sizeof r, "%s/audio.tsv", argv[2]); f_aud = fopen(r, "w");
    snprintf(r, sizeof r, "%s/resumen.txt", argv[2]); f_res = fopen(r, "w");
    if (!f_fot || !f_aud || !f_res) { perror("salida"); return 1; }
    fprintf(f_fot, "fichero\tidx\ttipo\tdisp\tsha1Y\tsha1U\tsha1V\tfnvY\tfnvU\tfnvV\n");
#ifdef CON_FFMPEG
    fprintf(f_aud, "fichero\ttrama\tgop\ttipo\tmuestras\tsha1\tsha1_ffmpeg\tmuestras_ffmpeg\n");
#else
    fprintf(f_aud, "fichero\ttrama\tgop\ttipo\tmuestras\tsha1\n");
#endif
    fprintf(f_res, "oráculo de Tilka/hvqm4 (h4m_audio_decode.c, NATIVE), relleno de sobrelectura 0x%02x\n", relleno);
    static const char *const nombres[4] = {"Tomy", "opening", "ending", "8ing"}; /* índice de h4m_play (lbl_80210578) */
    for (int i = 0; i < 4; i++) {
        if (solo && strcmp(solo, nombres[i])) continue;
        fprintf(stderr, "oraculo: %s\n", nombres[i]);
        un_video(fd, nombres[i], argv[2]);
        fflush(f_fot); fflush(f_aud); fflush(f_res);
    }
    fclose(f_fot); fclose(f_aud); fclose(f_res); close(fd);
    return 0;
}
