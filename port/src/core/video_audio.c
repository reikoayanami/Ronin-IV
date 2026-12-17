/* RKO (23/11/26 10:29) — T8.21 (E): `scon4-core video audio`, la comprobación de extremo a extremo del audio del vídeo HVQM4 en el C del port
 * (port/src/hvqm4/decsnd.c): decodifica TODAS las tramas de audio de los .h4m de G4NJDA con HVQM4DecSoundDecode y compara el PCM de cada
 * una con la referencia de T8.19 (build/hvqm4_ref/audio.tsv: sha1 del PCM s16 little-endian intercalado ch0,ch1 por trama; Tilka/hcs =
 * FFmpeg adpcm_ima_hvqm4) y, si están, el de la pista entera con el bloque «data» de build/hvqm4_ref/<fichero>.wav.
 *   - Como el reproductor (fn_800CB6E0 → fn_800CB644): un estado por fichero (el de HVQM4DecSoundCreate: las 8 B de cabecera + 0x3C y
 *     +0x20 = el byte de formato; el reservador fn_800CA154 es del reproductor, T8.22: aquí se rellena igual en la zona) y, por trama,
 *     HVQM4DecSoundDecode(estado, cabecera de 8 B de la trama, u32 de muestras de la carga, carga + 4, player+0x70 = 0, salida). La RAM
 *     de consola la deja boot_from_iso (las tablas de .data del DOL) y la zona es la del modo hvqm4 de ppcdiff con --mode-opt audio
 *     (estado 0x80A00100, cabecera 0x80A00040, trama 0x80A20000 con relleno 0, salida 0x80A40000).
 *   - El búfer de consola es big-endian; HVQM4DecodeAdpcmCh2 escribe el primer estado (el nibble alto) en +2 y el segundo (el nibble
 *     bajo) en +0, y la referencia es el búfer tal cual en orden de memoria: ch0 de Tilka/hcs/FFmpeg = +0 = el nibble bajo, ch1 = +2
 *     (medido: con ch0 = +2 no casa ninguna trama con sonido). Se voltea cada s16 a little-endian antes del sha1. En el búfer de AI
 *     (fn_800CC97C copia el par tal cual) la primera muestra es la DERECHA (Dolphin: Mixer::PushSamples y AXUCode::OutputSamples, «RL»):
 *     la IZQUIERDA es +2 = el nibble alto = ch1 de la referencia; los WAV de build/hvqm4_ref llevan los canales cruzados respecto a la
 *     consola (informe de E, T8.21).
 *   - Los .h4m se leen de la ISO por el FST (port/src/audio/iso.c), sin extraer nada; nada se escribe.
 * Uso: scon4-core video audio ISO [--ref TSV] [--wav DIR] [--fichero Tomy|opening|ending|8ing]… [--uno] [-v]
 *   --ref TSV     la referencia (por defecto build/hvqm4_ref/audio.tsv relativo al directorio actual)
 *   --wav DIR     carpeta de los WAV de referencia (por defecto la de --ref); sin el WAV, solo las tramas
 *   --uno         solo el primer GOP de audio de cada fichero (hasta la segunda trama de tipo 1; la prueba ctest corta)
 * Salida: una línea por trama distinta y un resumen por fichero; código 0 = todo igual, 1 = algo distinto, 2 = uso o lectura, 3 = faltan
 * funciones con C, 77 = sin la ISO o sin la referencia (la prueba ctest se salta). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "audio/iso.h"
#include "boot.h"
#include "guestfn.h"
#include "guestmem.h"
#include "hvqm4/hvqm4_port.h"

void sha1_hex(const void* data, size_t len, char out[41]); /* port/src/sha1.c (scon4_guest) */

/* la zona (la del modo hvqm4 de tools/ppcdiff/harness.c con --mode-opt audio) */
#define VA_CAB 0x80A00040u
#define VA_EST 0x80A00100u
#define VA_TRAMA 0x80A20000u
#define VA_TRAMA_MAX 0x20000u
#define VA_OUT 0x80A40000u
#define VA_OUT_MAX 0x78000u

static const char* const VA_NOMBRES[4] = {"Tomy", "opening", "ending", "8ing"}; /* lbl_80210578 (índice de h4m_play) */

/* las 9 de decsnd con su dirección en el DOL (config/G4NJDA/symbols.txt) */
static const struct { const char* n; u32 a; } VA_FUNCS[9] = {
    {"HVQM4DecodeAdpcmCh1", 0x801DEF1C}, {"HVQM4DecodeAdpcmCh2", 0x801DF140}, {"HVQM4DecodePcm16Ch1", 0x801DF3A0},
    {"HVQM4DecodePcm16Ch2", 0x801DF460}, {"HVQM4DecodeAdp8xCh2", 0x801DF548}, {"HVQM4DecSoundCreate", 0x801DF640},
    {"HVQM4DecSoundClose", 0x801DF698}, {"HVQM4DecSoundDecode", 0x801DF6CC}, {"HVQM4DecSoundMaxDecodeSize", 0x801DF820}};

static u32 va_be32(const u8* p) { return (u32)p[0] << 24 | (u32)p[1] << 16 | (u32)p[2] << 8 | p[3]; }

typedef struct VaRef { char fich[16]; u32 trama, tipo, muestras; char sha[41]; } VaRef;
typedef struct VaTabla { VaRef* r; int n; } VaTabla; /* sin estáticos: es una herramienta (tools/estado_host.tsv) */

static int va_lee_ref(VaTabla* t, const char* ruta) {
    FILE* f = fopen(ruta, "r");
    char l[512];
    int cap = 0;
    if (!f) return -1;
    while (fgets(l, sizeof l, f)) {
        VaRef r;
        u32 gop;
        if (sscanf(l, "%15s %u %u %u %u %40s", r.fich, &r.trama, &gop, &r.tipo, &r.muestras, r.sha) != 6) continue; /* la cabecera */
        if (t->n == cap) {
            cap = cap ? 2 * cap : 8192;
            VaRef* nr = realloc(t->r, (size_t)cap * sizeof *t->r);
            if (!nr) return fclose(f), -1;
            t->r = nr;
        }
        t->r[t->n++] = r;
    }
    fclose(f);
    return t->n ? 0 : -1;
}
static const VaRef* va_busca(const VaTabla* t, const char* fich, u32 trama) {
    for (int i = 0; i < t->n; i++)
        if (t->r[i].trama == trama && !strcmp(t->r[i].fich, fich)) return &t->r[i];
    return NULL;
}

/* movie/<nombre>.h4m en el FST */
static int va_fst(AuIso* iso, const char* nombre, u32* off, u32* tam) {
    u8 c[8];
    char quiero[32];
    if (au_iso_leer(iso, 0x424, 8, c) != 0) return -1;
    u32 fo = va_be32(c), fs = va_be32(c + 4);
    u8* f = malloc(fs);
    if (!f || au_iso_leer(iso, fo, fs, f) != 0) return free(f), -1;
    u32 n = va_be32(f + 8), fin_movie = 0;
    const char* strs = (const char*)f + 12 * n;
    int ok = -1;
    snprintf(quiero, sizeof quiero, "%s.h4m", nombre);
    for (u32 i = 1; i < n && ok; i++) {
        const u8* e = f + 12 * i;
        const char* nm = strs + (va_be32(e) & 0xFFFFFF);
        if (e[0] == 1) {
            if (!strcmp(nm, "movie")) fin_movie = va_be32(e + 8);
            continue;
        }
        if (i < fin_movie && !strcmp(nm, quiero)) *off = va_be32(e + 4), *tam = va_be32(e + 8), ok = 0;
    }
    free(f);
    return ok;
}

/* sha1 del bloque «data» de un WAV (0 = bien) */
static int va_wav_sha(const char* ruta, char out[41]) {
    FILE* f = fopen(ruta, "rb");
    u8 h[12], ch[8];
    if (!f) return -1;
    if (fread(h, 1, 12, f) != 12 || memcmp(h, "RIFF", 4) || memcmp(h + 8, "WAVE", 4)) return fclose(f), -1;
    while (fread(ch, 1, 8, f) == 8) {
        u32 n = (u32)ch[4] | (u32)ch[5] << 8 | (u32)ch[6] << 16 | (u32)ch[7] << 24;
        if (!memcmp(ch, "data", 4)) {
            u8* d = malloc(n ? n : 1);
            int ok = d && fread(d, 1, n, f) == n;
            if (ok) sha1_hex(d, n, out);
            free(d);
            fclose(f);
            return ok ? 0 : -1;
        }
        if (fseek(f, (long)(n + (n & 1)), SEEK_CUR) != 0) break;
    }
    fclose(f);
    return -1;
}

typedef struct VaOpc { const char* ref; const char* wav; int uno, verbose; VaTabla tabla; } VaOpc;

/* un fichero: devuelve el número de tramas distintas (más 1 si la pista entera no casa con el WAV) o -1 si no se puede leer */
static int va_fichero(AuIso* iso, int nf, const VaOpc* o, int* tot) {
    const char* nom = VA_NOMBRES[nf];
    u32 off, tam;
    u8 cab[0x44];
    if (va_fst(iso, nom, &off, &tam) != 0) return fprintf(stderr, "video audio: movie/%s.h4m no está en el FST\n", nom), -1;
    if (au_iso_leer(iso, off, 0x44, cab) != 0 || memcmp(cab, "HVQM4 1.5", 9) != 0)
        return fprintf(stderr, "video audio: movie/%s.h4m no es HVQM4 1.5\n", nom), -1;
    u32 ntramas = va_be32(cab + 0x20);
    if (ntramas == 0) {
        printf("video audio: %s: sin audio (0 tramas en la cabecera)\n", nom);
        return 0;
    }
    /* el estado como lo deja HVQM4DecSoundCreate(cabecera + 0x3C) */
    memset(gmem_host(VA_CAB), 0, VA_OUT + VA_OUT_MAX - VA_CAB);
    HVQM4DecSound* ds = DP(HVQM4DecSound, VA_EST);
    memcpy(gmem_host(VA_EST), cab + 0x3C, 8);
    ds->formato_w = ds->formato;
    u32 max = HVQM4DecSoundMaxDecodeSize(ds, va_be32(cab + 0x30), 1);
    if (o->verbose)
        printf("  %s: %u tramas de audio, %u canales, formato %u, %u Hz; MaxDecodeSize(0x%x, 1) = 0x%x\n", nom, ntramas, ds->canales,
               ds->formato, ds->frecuencia, va_be32(cab + 0x30), max);
    u8* cabt = gmem_host(VA_CAB);
    u8* trama = gmem_host(VA_TRAMA);
    u8* out = gmem_host(VA_OUT);
    u8* pista = NULL;
    size_t npista = 0, cappista = 0;
    u32 bloques = va_be32(cab + 0x18), pos = 0x44, aud = 0, tipo1 = 0;
    int dist = 0, hechas = 0, corta = 0;
    for (u32 b = 0; b < bloques && !corta; b++) {
        u8 bh[0x14];
        if (au_iso_leer(iso, off + pos, 0x14, bh) != 0) return free(pista), -1;
        u32 p = pos + 0x14, fin = p + va_be32(bh + 4);
        while (p < fin && !corta) {
            u8 t[8];
            if (au_iso_leer(iso, off + p, 8, t) != 0) return free(pista), -1;
            u32 id1 = (u32)t[0] << 8 | t[1], id2 = (u32)t[2] << 8 | t[3], ft = va_be32(t + 4);
            if (id1 == 0) { /* audio */
                if (id2 == 1 && tipo1++ == 1 && o->uno) {
                    corta = 1;
                    break;
                }
                if (ft < 4 || ft > VA_TRAMA_MAX - 16) return fprintf(stderr, "video audio: %s: trama %u de 0x%x B\n", nom, aud, ft), free(pista), -1;
                memcpy(cabt, t, 8);
                memset(trama, 0, VA_TRAMA_MAX);
                if (au_iso_leer(iso, off + p + 8, ft, trama) != 0) return free(pista), -1;
                u32 n = va_be32(trama);
                if ((u64)n * 4 > VA_OUT_MAX) return fprintf(stderr, "video audio: %s: trama %u de %u muestras\n", nom, aud, n), free(pista), -1;
                memset(out, 0, (size_t)n * 4);
                u32 r = HVQM4DecSoundDecode(ds, cabt, n, gmem_host(VA_TRAMA + 4), 0, out);
                /* PCM s16 LE intercalado ch0 (+0), ch1 (+2): el búfer en orden de memoria, cada s16 volteado */
                if (npista + (size_t)n * 4 > cappista) {
                    cappista = (npista + (size_t)n * 4) * 2;
                    u8* np = realloc(pista, cappista);
                    if (!np) return free(pista), -1;
                    pista = np;
                }
                u8* le = pista + npista;
                for (u32 i = 0; i < n; i++) {
                    le[4 * i + 0] = out[4 * i + 1], le[4 * i + 1] = out[4 * i + 0]; /* ch0 = +0 (derecha en la consola) */
                    le[4 * i + 2] = out[4 * i + 3], le[4 * i + 3] = out[4 * i + 2]; /* ch1 = +2 (izquierda) */
                }
                char s[41];
                sha1_hex(le, (size_t)n * 4, s);
                npista += (size_t)n * 4;
                const VaRef* rf = va_busca(&o->tabla, nom, aud);
                int igual = rf && rf->muestras == n && rf->tipo == id2 && !strcmp(rf->sha, s) && r == n * 4;
                if (!igual) {
                    dist++;
                    printf("  %s trama %u (tipo %u, %u muestras): %s; port %.8s, devuelve 0x%x", nom, aud, id2, n,
                           rf ? "DISTINTA" : "SIN FILA EN LA REFERENCIA", s, r);
                    if (rf) printf("; referencia %.8s (tipo %u, %u muestras)", rf->sha, rf->tipo, rf->muestras);
                    printf("\n");
                } else if (o->verbose > 1)
                    printf("  %s trama %u (tipo %u, %u muestras): igual (%.8s)\n", nom, aud, id2, n, s);
                hechas++;
                aud++;
            }
            p += 8 + ft;
        }
        pos = fin;
    }
    printf("video audio: %s: %d/%d tramas de audio iguales a la referencia%s", nom, hechas - dist, hechas, o->uno ? " (primer GOP)" : "");
    if (!o->uno) {
        char rw[1024], sw[41], sp[41];
        snprintf(rw, sizeof rw, "%s/%s.wav", o->wav, nom);
        sha1_hex(pista, npista, sp);
        if (va_wav_sha(rw, sw) != 0) printf("; sin %s (la pista entera no se compara)", rw);
        else if (strcmp(sw, sp)) printf("; la pista entera NO casa con %s (port %.8s, WAV %.8s)", rw, sp, sw), dist++;
        else printf("; la pista entera = %s (%zu muestras)", rw, npista / 4);
        if (hechas != (int)ntramas) printf("; la cabecera dice %u tramas", ntramas), dist++;
    }
    printf("\n");
    fflush(stdout);
    *tot += hechas;
    free(pista);
    return dist;
}

static int va_uso(void) {
    fprintf(stderr, "uso: scon4-core video audio ISO [--ref TSV] [--wav DIR] [--fichero Tomy|opening|ending|8ing]… [--uno] [-v]\n");
    return 2;
}

/* argv[0] = "video", argv[1] = "audio" (despacho de scon4_video_main, video_herr.c) */
int scon4_video_audio(int argc, char** argv) {
    VaOpc o = {"build/hvqm4_ref/audio.tsv", NULL, 0, 0, {NULL, 0}};
    const char* isop = NULL;
    int quiero[4] = {0}, alguno = 0;
    char wavdir[1024];
    for (int i = 2; i < argc; i++) {
        if (!strcmp(argv[i], "--ref") && i + 1 < argc) o.ref = argv[++i];
        else if (!strcmp(argv[i], "--wav") && i + 1 < argc) o.wav = argv[++i];
        else if (!strcmp(argv[i], "--uno")) o.uno = 1;
        else if (!strcmp(argv[i], "-v")) o.verbose++;
        else if (!strcmp(argv[i], "--fichero") && i + 1 < argc) {
            const char* n = argv[++i];
            int k = -1;
            for (int q = 0; q < 4; q++)
                if (!strcmp(n, VA_NOMBRES[q])) k = q;
            if (k < 0) return fprintf(stderr, "video audio: --fichero %s (Tomy, opening, ending, 8ing)\n", n), 2;
            quiero[k] = alguno = 1;
        } else if (argv[i][0] != '-' && !isop) isop = argv[i];
        else return va_uso();
    }
    if (!isop) return va_uso();
    if (!alguno) quiero[0] = quiero[1] = quiero[2] = quiero[3] = 1;
    if (!o.wav) { /* la carpeta de --ref */
        snprintf(wavdir, sizeof wavdir, "%s", o.ref);
        char* b = strrchr(wavdir, '/');
        if (b) *b = 0;
        else snprintf(wavdir, sizeof wavdir, ".");
        o.wav = wavdir;
    }
    if (access(isop, R_OK) != 0) return fprintf(stderr, "video audio: sin la ISO %s: no se comprueba nada\n", isop), 77;
    if (va_lee_ref(&o.tabla, o.ref) != 0)
        return fprintf(stderr, "video audio: sin la referencia %s (tools/hvqm4/oraculo.sh): no se comprueba nada\n", o.ref), 77;
    int faltan = 0;
    for (int i = 0; i < 9; i++) {
        const GuestFn* g = gfn_by_guest(VA_FUNCS[i].a);
        if (!g || gfn_is_unimpl(g)) {
            if (!faltan) fprintf(stderr, "video audio: faltan funciones con C del port:");
            fprintf(stderr, " %s", VA_FUNCS[i].n);
            faltan++;
        }
    }
    if (faltan) return fprintf(stderr, " (%d de 9)\n", faltan), free(o.tabla.r), 3;
    BootState bs;
    if (gmem_init() != 0 || boot_from_iso(isop, &bs) != 0) return fprintf(stderr, "video audio: no arranca la ISO %s\n", isop), 2;
    AuIso iso;
    if (au_iso_abrir(&iso, isop) != 0) return fprintf(stderr, "video audio: no se abre %s\n", isop), 2;
    int dist = 0, tot = 0, err = 0;
    for (int k = 0; k < 4; k++) {
        if (!quiero[k]) continue;
        int d = va_fichero(&iso, k, &o, &tot);
        if (d < 0) err = 1;
        else dist += d;
    }
    au_iso_cerrar(&iso);
    free(o.tabla.r);
    printf("video audio: %d tramas de audio, %s (%s)\n", tot, err ? "ERROR de lectura" : dist ? "con diferencias" : "todas iguales a la referencia",
           o.ref);
    return err ? 2 : dist ? 1 : 0;
}
