/* RKO (24/11/26 09:28) — T8.25 (C): el pase V de scon4-banco (contrato port/src/vita/banco_ext.h): el decodificador HVQM4 del port
 * (port/src/hvqm4, decisión 16: todo en la RAM de consola) sobre los 4 .h4m de la ISO, en orden (I y P), midiendo CADA fotograma, y el
 * audio del vídeo (decsnd) por trama; cada fotograma se compara con build/hvqm4_ref/fotogramas.tsv (sha1 y FNV de los planos Y/U/V) y
 * cada trama con build/hvqm4_ref/audio.tsv, también en el aparato (el decodificador se valida en ARM). La lógica es la de
 * `scon4-core video comprobar` y `video audio` (port/src/core/video_herr.c y video_audio.c, copiada aquí: esos ficheros no se tocan):
 * la zona 0x80A00000… de la RAM de consola (SeqObj, VideoInfo, workbuff, fotograma y las tres imágenes del reproductor con su
 * intercambio, fn_800CB8CC), un SetBuffer al principio de cada fichero, y el estado del audio de HVQM4DecSoundCreate en otra zona.
 *   - Lo medido (plat_us, µs): la lectura de cada fotograma/trama de la ISO (aparte), HVQM4DecodeIpic/Ppic y HVQM4DecSoundDecode. Lo
 *     que no es del reproductor (los hash, el registro, el relleno a cero tras el fotograma) queda FUERA de la medida.
 *   - El resumen (<base>.video.txt; banco.c escribe el .resumen.txt y el .log): n, media, p50, p95, p99 y máx por tipo (I, P, audio, lectura y «total por fotograma» =
 *     decodificar + su audio + leer), cuántos pasan del periodo del vídeo (33 333-33 367 µs, la cabecera +0x24: «33,37 ms»), y la COLA
 *     MÍNIMA de fotogramas ya decodificados (N × 450 KiB: 640×480 YUV 4:2:0) que absorbe los picos al ritmo real: el decodificador
 *     llena N antes de empezar a mostrar (latencia = lo que tarda) y luego va por delante sin pasarse de N; con N el mínimo que no deja
 *     ningún fotograma tarde (simulación exacta con los tiempos medidos). Si la media pasa del periodo no hay cola pequeña que valga:
 *     sale N ≈ el vídeo entero, y se dice.
 *   - <base>.tiempos.tsv: una fila por fotograma («V») y por trama de audio («A») en el orden del fichero.
 * Opciones (5.ª columna de escenarios.txt y siguientes, separadas por espacios; ctx->frames = N fotogramas por fichero, 0 = todos):
 *   fichero=Tomy|opening|ending|8ing   (repetible; por defecto los cuatro, en el orden de h4m_play)
 *   hilo            decodificar en OTRO hilo fijado al núcleo `nucleo=K` (1 por defecto; Vita: sceKernelCreateThread con
 *                   SCE_KERNEL_CPU_MASK_USER_K; Linux: pthread con afinidad a la K-ésima CPU permitida al proceso)
 *   carga           a la vez, un hilo que copia memoria sin parar (2 × 4 MiB, memcpy) fijado al núcleo `carga_nucleo=K` (0 por
 *                   defecto): la interferencia del bus y de la L2 compartida; el resumen da su caudal
 *   audio=0         sin el audio del vídeo; hash=0  sin comprobar (más corto; el pase no valida nada)
 *   ref=RUTA, audioref=RUTA   las referencias (por defecto <dir>/ref/fotogramas.tsv y <dir>/ref/audio.tsv)
 * Sin el juego: este pase no arranca la simulación; hace gmem_init y boot_from_iso (las tablas y la .bss del DOL, como video comprobar).
 * Vita: el trampolín de las llamadas al sistema (trampolin.S) es GLOBAL y está pensado para un solo hilo; mientras corren los hilos de
 * este pase (que solo usan su propia pila: aquí no corre ninguna corrutina) se apaga y al acabar se restaura.
 * RKO (03/12/26 07:28) — T9.12 (A): ya no: el trampolín es POR HILO (TPIDRURO) y los hilos «scon4-carga» y «scon4-video» se crean con
 * plat_hilo_crear (cada uno con su registro); el del banco sigue con el suyo mientras tanto. Nada se apaga. */
#if !defined(__vita__)
#define _GNU_SOURCE
#endif
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "banco_ext.h"
#include "boot.h"
#include "guestfn.h"
#include "guestmem.h"
#include "hvqm4/hvqm4_port.h"
#include "plataforma.h"

#if defined(__vita__)
#include <psp2/kernel/cpu.h>
#include <psp2/kernel/threadmgr.h>
#else
#include <pthread.h>
#include <sched.h>
#endif

void sha1_hex(const void* data, size_t len, char out[41]); /* port/src/sha1.c (scon4_guest) */

/* la zona del vídeo (la de video_herr.c y del modo hvqm4 de ppcdiff) */
#define BV_SEQ 0x80A00000u
#define BV_INFO 0x80A00040u
#define BV_WB 0x80A00100u
#define BV_WB_MAX (0x80A20000u - BV_WB)
#define BV_FRAME 0x80A20000u
#define BV_FRAME_MAX 0x20000u
#define BV_IMG0 0x80A40000u
#define BV_OUT_MAX 0x78000u
#define BV_IMG1 0x80AC0000u
#define BV_IMG2 0x80B40000u
#define BV_IMG_FIN 0x80BB8000u
/* la del audio, aparte (video_audio.c usaba la misma que el vídeo: aquí van a la vez) */
#define BA_CAB 0x80BC0000u
#define BA_EST 0x80BC0100u
#define BA_TRAMA 0x80BC1000u
#define BA_TRAMA_MAX 0x20000u
#define BA_OUT 0x80BE1000u
#define BA_OUT_MAX 0x78000u
#define BA_FIN (BA_OUT + BA_OUT_MAX)

#define BV_RELLENO 16u /* getBit/getByte leen hasta 3 B tras el fotograma: a cero, como el memset de video_herr.c */
#define BV_IMG_BYTES (640u * 480u * 3u / 2u) /* 450 KiB por fotograma de la cola (YUV 4:2:0) */

static const char* const BV_NOMBRES[4] = {"Tomy", "opening", "ending", "8ing"}; /* lbl_80210578 (índice de h4m_play) */

/* las 36 del vídeo y las 9 del audio que tienen que tener C (si no, el stub débil): las de video_herr.c y video_audio.c */
static const uint32_t BV_FUNCS[45] = {
    0x801D975C, 0x801D9D70, 0x801D9DD0, 0x801D9E10, 0x801D9E80, 0x801DA13C, 0x801DA314, 0x801DA6B4, 0x801DA7CC, 0x801DA97C, 0x801DABA4,
    0x801DAE1C, 0x801DB0BC, 0x801DB3C4, 0x801DB508, 0x801DB5E4, 0x801DDCA8, 0x801DDECC, 0x801DDEF0, 0x801DDF58, 0x801DE61C, 0x801DB6D8,
    0x801DB6FC, 0x801DB820, 0x801DB934, 0x801DBAA8, 0x801DBE9C, 0x801DC544, 0x801DC7BC, 0x801DCBA8, 0x801DCD34, 0x801DCF3C, 0x801DD0EC,
    0x801DD6B4, 0x801DEA70, 0x801DEA94, 0x801DEF1C, 0x801DF140, 0x801DF3A0, 0x801DF460, 0x801DF548, 0x801DF640, 0x801DF698, 0x801DF6CC,
    0x801DF820};

static uint32_t bv_be32(const uint8_t* p) { return (uint32_t)p[0] << 24 | (uint32_t)p[1] << 16 | (uint32_t)p[2] << 8 | p[3]; }
static uint32_t bv_fnv(const uint8_t* p, uint32_t n) { /* FNV-1a de 32 bits sobre palabras big-endian (build/hvqm4_ref) */
    uint32_t h = 0x811C9DC5u;
    for (uint32_t i = 0; i + 4 <= n; i += 4) h = (h ^ bv_be32(p + i)) * 0x01000193u;
    return h;
}

/* ------------------------------------------------------------------------------------------------------------ referencias -- */
typedef struct { char sha[3][41]; uint32_t fnv[3]; uint8_t ok; } BvRefV;
typedef struct { char sha[41]; uint32_t tipo, muestras; uint8_t ok; } BvRefA;
typedef struct { BvRefV* v[4]; uint32_t nv[4]; BvRefA* a[4]; uint32_t na[4]; } BvRef;

static int bv_fich(const char* n) {
    for (int k = 0; k < 4; k++)
        if (!strcmp(n, BV_NOMBRES[k])) return k;
    return -1;
}
/* fotogramas.tsv: fichero idx tipo disp sha1Y sha1U sha1V fnvY fnvU fnvV; indexada por (fichero, idx) */
static int bv_lee_ref_v(BvRef* r, const char* ruta) {
    FILE* f = fopen(ruta, "r");
    char l[512];
    int n = 0;
    if (!f) return -1;
    while (fgets(l, sizeof l, f)) {
        char fich[16], tipo[8], s[3][41];
        unsigned idx, disp, fv[3];
        if (sscanf(l, "%15s %u %7s %u %40s %40s %40s %x %x %x", fich, &idx, tipo, &disp, s[0], s[1], s[2], &fv[0], &fv[1], &fv[2]) != 10)
            continue;
        int k = bv_fich(fich);
        if (k < 0 || idx > 100000) continue;
        if (idx >= r->nv[k]) {
            uint32_t cap = idx + 1024;
            BvRefV* nv = realloc(r->v[k], cap * sizeof *nv);
            if (!nv) return fclose(f), -1;
            memset(nv + r->nv[k], 0, (cap - r->nv[k]) * sizeof *nv);
            r->v[k] = nv, r->nv[k] = cap;
        }
        BvRefV* e = &r->v[k][idx];
        for (int q = 0; q < 3; q++) memcpy(e->sha[q], s[q], 41), e->fnv[q] = fv[q];
        e->ok = 1;
        n++;
    }
    fclose(f);
    return n ? n : -1;
}
/* audio.tsv: fichero trama gop tipo muestras sha1 … */
static int bv_lee_ref_a(BvRef* r, const char* ruta) {
    FILE* f = fopen(ruta, "r");
    char l[512];
    int n = 0;
    if (!f) return -1;
    while (fgets(l, sizeof l, f)) {
        char fich[16], s[41];
        unsigned tr, gop, tipo, mu;
        if (sscanf(l, "%15s %u %u %u %u %40s", fich, &tr, &gop, &tipo, &mu, s) != 6) continue;
        int k = bv_fich(fich);
        if (k < 0 || tr > 100000) continue;
        if (tr >= r->na[k]) {
            uint32_t cap = tr + 1024;
            BvRefA* na = realloc(r->a[k], cap * sizeof *na);
            if (!na) return fclose(f), -1;
            memset(na + r->na[k], 0, (cap - r->na[k]) * sizeof *na);
            r->a[k] = na, r->na[k] = cap;
        }
        BvRefA* e = &r->a[k][tr];
        memcpy(e->sha, s, 41), e->tipo = tipo, e->muestras = mu, e->ok = 1;
        n++;
    }
    fclose(f);
    return n ? n : -1;
}

/* --------------------------------------------------------------------------------------------------------------------- ISO -- */
static int bv_leer(FILE* f, uint32_t off, uint32_t n, void* buf) {
    if (fseek(f, (long)off, SEEK_SET) != 0) return -1; /* la ISO de GNT4 mide 1,4 GB: cabe en un long de 32 bits */
    return fread(buf, 1, n, f) == n ? 0 : -1;
}
static int bv_fst(FILE* f, const char* nombre, uint32_t* off, uint32_t* tam) { /* movie/<nombre>.h4m */
    uint8_t c[8];
    char quiero[32];
    if (bv_leer(f, 0x424, 8, c) != 0) return -1;
    uint32_t fo = bv_be32(c), fs = bv_be32(c + 4);
    uint8_t* t = malloc(fs);
    if (!t || bv_leer(f, fo, fs, t) != 0) return free(t), -1;
    uint32_t n = bv_be32(t + 8), fin_movie = 0;
    const char* strs = (const char*)t + 12 * n;
    int ok = -1;
    snprintf(quiero, sizeof quiero, "%s.h4m", nombre);
    for (uint32_t i = 1; i < n && ok; i++) {
        const uint8_t* e = t + 12 * i;
        const char* nm = strs + (bv_be32(e) & 0xFFFFFF);
        if (e[0] == 1) {
            if (!strcmp(nm, "movie")) fin_movie = bv_be32(e + 8);
            continue;
        }
        if (i < fin_movie && !strcmp(nm, quiero)) *off = bv_be32(e + 4), *tam = bv_be32(e + 8), ok = 0;
    }
    free(t);
    return ok;
}

/* ------------------------------------------------------------------------------------------------------------- el trabajo -- */
/* una trama (de vídeo o de audio) del fichero, en orden, con lo medido */
typedef struct {
    uint32_t off, tam;  /* la carga (tras la cabecera de 8 B) */
    uint8_t video, id2; /* video: 0x10 I / 0x20 P / 0x30 B; audio: el tipo de trama (1, 2…) */
    uint8_t igual;      /* 1 igual a la referencia, 0 distinto, 2 sin comprobar */
    uint32_t idx;       /* índice entre las de su clase */
    uint32_t us_leer, us_dec;
} BvTrama;

typedef struct {
    const BancoCtx* ctx;
    BvRef ref;
    int quiero[4], hilo, carga, audio, hash, nucleo, carga_nucleo;
    const char *ref_v, *ref_a;
    FILE* iso;
    /* por fichero, lo medido */
    BvTrama* t[4];
    uint32_t nt[4], us_periodo[4];
    int err;                   /* ≠ 0: no se pudo (lectura, memoria…) */
    uint32_t dist_v, dist_a, hechas_v, hechas_a, sin_ref;
    char msg[256];
} BvTrabajo;

/* el reproductor (fn_800CB8CC): b = {pasada, presente, futura}; antes de un I o un P, pasada ↔ futura; tras él, presente ↔ futura */
static uint32_t bv_decodifica(int tipo, uint32_t b[3]) {
    HVQM4SeqObj* seq = DP(HVQM4SeqObj, BV_SEQ);
    uint8_t* frame = gmem_host(BV_FRAME);
    uint32_t x, dst;
    if (tipo != 0x30) x = b[0], b[0] = b[2], b[2] = x;
    dst = b[1];
    if (tipo == 0x10) HVQM4DecodeIpic(seq, frame + 4, gmem_host(b[1]));
    else if (tipo == 0x20) HVQM4DecodePpic(seq, frame + 4, gmem_host(b[1]), gmem_host(b[0]));
    else HVQM4DecodeBpic(seq, frame + 4, gmem_host(b[1]), gmem_host(b[0]), gmem_host(b[2]));
    if (tipo != 0x30) x = b[1], b[1] = b[2], b[2] = x;
    return dst;
}

/* el índice del fichero: todas las tramas en orden; las de vídeo hasta ctx->frames (0 = todas) y las de audio hasta la última de vídeo */
static int bv_indexa(BvTrabajo* w, int k, uint32_t off, const uint8_t* cab) {
    uint32_t bloques = bv_be32(cab + 0x18), pos = 0x44, cap = 0, nv = 0, na = 0, lim = w->ctx->frames;
    BvTrama* t = NULL;
    uint32_t n = 0;
    for (uint32_t b = 0; b < bloques; b++) {
        uint8_t bh[0x14];
        if (bv_leer(w->iso, off + pos, 0x14, bh) != 0) return free(t), -1;
        uint32_t p = pos + 0x14, fin = p + bv_be32(bh + 4);
        while (p < fin) {
            uint8_t h[8];
            if (bv_leer(w->iso, off + p, 8, h) != 0) return free(t), -1;
            uint32_t id1 = (uint32_t)h[0] << 8 | h[1], id2 = (uint32_t)h[2] << 8 | h[3], ft = bv_be32(h + 4);
            int es_v = id1 == 1, es_a = id1 == 0 && w->audio;
            if (es_v && lim && nv >= lim) goto hecho;
            if (es_v || es_a) {
                if (es_v && (ft > BV_FRAME_MAX - BV_RELLENO || (id2 != 0x10 && id2 != 0x20 && id2 != 0x30)))
                    return snprintf(w->msg, sizeof w->msg, "%s: fotograma %u de tipo 0x%x y 0x%x B", BV_NOMBRES[k], nv, id2, ft), free(t), -1;
                if (es_a && (ft < 4 || ft > BA_TRAMA_MAX - BV_RELLENO))
                    return snprintf(w->msg, sizeof w->msg, "%s: trama de audio %u de 0x%x B", BV_NOMBRES[k], na, ft), free(t), -1;
                if (n == cap) {
                    cap = cap ? 2 * cap : 1024;
                    BvTrama* nt = realloc(t, cap * sizeof *t);
                    if (!nt) return free(t), -1;
                    t = nt;
                }
                BvTrama* e = &t[n++];
                memset(e, 0, sizeof *e);
                e->off = off + p + 8, e->tam = ft, e->video = (uint8_t)es_v, e->id2 = (uint8_t)id2, e->idx = es_v ? nv++ : na++;
                e->igual = 2;
            }
            p += 8 + ft;
        }
        pos = fin;
    }
hecho:
    if (lim) while (n && !t[n - 1].video) n--; /* con frames = N, el audio tras el último fotograma medido, fuera */
    if (!nv) return snprintf(w->msg, sizeof w->msg, "%s: sin fotogramas", BV_NOMBRES[k]), free(t), -1;
    for (uint32_t i = 0; i < n; i++) /* el primero de vídeo tiene que ser un I */
        if (t[i].video) {
            if (t[i].id2 != 0x10) return snprintf(w->msg, sizeof w->msg, "%s: no empieza por un I", BV_NOMBRES[k]), free(t), -1;
            break;
        }
    w->t[k] = t, w->nt[k] = n;
    return 0;
}

static void bv_despierta(BvTrabajo* w, uint64_t* t_desp) {
    if (w->hilo) return; /* en la variante con hilos lo hace el hilo que espera */
    uint64_t t = plat_us();
    if (t - *t_desp > 500000u) {
        if (w->ctx->despierta) w->ctx->despierta();
        *t_desp = t;
    }
}

/* un fichero: decodifica (midiendo) y comprueba. 0 = bien (aunque haya distintos), -1 = no se pudo */
static int bv_un_fichero(BvTrabajo* w, int k, uint64_t* t_desp) {
    const char* nom = BV_NOMBRES[k];
    uint32_t off, tam;
    uint8_t cab[0x44];
    if (bv_fst(w->iso, nom, &off, &tam) != 0) return snprintf(w->msg, sizeof w->msg, "movie/%s.h4m no está en el FST", nom), -1;
    if (bv_leer(w->iso, off, 0x44, cab) != 0 || memcmp(cab, "HVQM4 1.5", 9) != 0)
        return snprintf(w->msg, sizeof w->msg, "movie/%s.h4m no es HVQM4 1.5", nom), -1;
    uint32_t ancho = (uint32_t)cab[0x34] << 8 | cab[0x35], alto = (uint32_t)cab[0x36] << 8 | cab[0x37];
    if (!cab[0x38] || !cab[0x39]) return snprintf(w->msg, sizeof w->msg, "%s: muestreo 0", nom), -1;
    uint32_t wc = ancho / cab[0x38], hc = alto / cab[0x39], ny = ancho * alto, nc = wc * hc;
    if (ny + 2 * nc > BV_OUT_MAX) return snprintf(w->msg, sizeof w->msg, "%s: %ux%u no cabe", nom, ancho, alto), -1;
    w->us_periodo[k] = bv_be32(cab + 0x24);
    if (bv_indexa(w, k, off, cab) != 0) {
        if (!w->msg[0]) snprintf(w->msg, sizeof w->msg, "%s: no se puede indexar", nom);
        return -1;
    }
    /* el estado de cero, como el reproductor (fn_800CB120) y video_herr.c: la zona a 0, InitDecoder, InitSeqObj, BuffSize, SetBuffer */
    HVQM4SeqObj* seq = DP(HVQM4SeqObj, BV_SEQ);
    HVQM4VideoInfo* info = DP(HVQM4VideoInfo, BV_INFO);
    memset(gmem_host(BV_SEQ), 0, BV_IMG_FIN - BV_SEQ);
    memset(gmem_host(BA_CAB), 0, BA_FIN - BA_CAB);
    memcpy(info, cab + 0x34, 6);
    HVQM4InitDecoder();
    HVQM4InitSeqObj(seq, info);
    uint32_t bs = HVQM4BuffSize(seq);
    if (bs > BV_WB_MAX) return snprintf(w->msg, sizeof w->msg, "%s: HVQM4BuffSize = 0x%x", nom, bs), -1;
    HVQM4SetBuffer(seq, gmem_host(BV_WB));
    /* el audio: el estado de HVQM4DecSoundCreate (cabecera + 0x3C; +0x20 = el byte de formato), como video_audio.c */
    HVQM4DecSound* ds = DP(HVQM4DecSound, BA_EST);
    memcpy(gmem_host(BA_EST), cab + 0x3C, 8);
    ds->formato_w = ds->formato;
    (void)HVQM4DecSoundMaxDecodeSize(ds, bv_be32(cab + 0x30), 1);
    uint32_t b[3] = {BV_IMG1, BV_IMG0, BV_IMG2};
    uint8_t* frame = gmem_host(BV_FRAME);
    uint8_t* trama = gmem_host(BA_TRAMA);
    uint8_t* cabt = gmem_host(BA_CAB);
    uint8_t* aout = gmem_host(BA_OUT);
    uint8_t* le = w->hash && w->audio ? malloc(BA_OUT_MAX) : NULL;
    for (uint32_t i = 0; i < w->nt[k]; i++) {
        BvTrama* e = &w->t[k][i];
        uint64_t t0, t1, t2;
        if (e->video) {
            t0 = plat_us();
            if (bv_leer(w->iso, e->off, e->tam, frame) != 0) return free(le), snprintf(w->msg, sizeof w->msg, "%s: lectura", nom), -1;
            t1 = plat_us();
            e->us_leer = (uint32_t)(t1 - t0);
            memset(frame + e->tam, 0, BV_RELLENO); /* fuera de la medida (el relleno de video_herr.c) */
            t1 = plat_us();
            uint32_t img = bv_decodifica(e->id2, b);
            t2 = plat_us();
            e->us_dec = (uint32_t)(t2 - t1);
            w->hechas_v++;
            if (w->hash) {
                const uint8_t* o = gmem_host(img);
                const BvRefV* r = e->idx < w->ref.nv[k] && w->ref.v[k][e->idx].ok ? &w->ref.v[k][e->idx] : NULL;
                char s[41];
                int igual = r != NULL;
                const uint8_t* pl[3] = {o, o + ny, o + ny + nc};
                uint32_t pn[3] = {ny, nc, nc};
                for (int q = 0; q < 3 && igual; q++) {
                    sha1_hex(pl[q], pn[q], s);
                    igual = !strcmp(s, r->sha[q]) && bv_fnv(pl[q], pn[q]) == r->fnv[q];
                }
                e->igual = (uint8_t)igual;
                if (!r) w->sin_ref++;
                if (!igual) w->dist_v++;
            }
        } else {
            t0 = plat_us();
            uint8_t h8[8];
            if (bv_leer(w->iso, e->off - 8, 8, h8) != 0 || bv_leer(w->iso, e->off, e->tam, trama) != 0)
                return free(le), snprintf(w->msg, sizeof w->msg, "%s: lectura del audio", nom), -1;
            t1 = plat_us();
            e->us_leer = (uint32_t)(t1 - t0);
            memcpy(cabt, h8, 8);
            memset(trama + e->tam, 0, BV_RELLENO);
            uint32_t n = bv_be32(trama);
            if ((uint64_t)n * 4 > BA_OUT_MAX) return free(le), snprintf(w->msg, sizeof w->msg, "%s: trama de %u muestras", nom, n), -1;
            t1 = plat_us();
            uint32_t r = HVQM4DecSoundDecode(ds, cabt, n, gmem_host(BA_TRAMA + 4), 0, aout);
            t2 = plat_us();
            e->us_dec = (uint32_t)(t2 - t1);
            w->hechas_a++;
            if (w->hash && le) { /* el PCM en orden de memoria, cada s16 volteado (video_audio.c) */
                const BvRefA* rf = e->idx < w->ref.na[k] && w->ref.a[k][e->idx].ok ? &w->ref.a[k][e->idx] : NULL;
                char s[41];
                for (uint32_t q = 0; q < 2 * n; q++) le[2 * q] = aout[2 * q + 1], le[2 * q + 1] = aout[2 * q];
                sha1_hex(le, (size_t)n * 4, s);
                int igual = rf && rf->muestras == n && rf->tipo == e->id2 && !strcmp(rf->sha, s) && r == n * 4;
                e->igual = (uint8_t)igual;
                if (!rf) w->sin_ref++;
                if (!igual) w->dist_a++;
            }
        }
        bv_despierta(w, t_desp);
    }
    free(le);
    return 0;
}

static void bv_todo(BvTrabajo* w) {
    uint64_t t_desp = plat_us();
    for (int k = 0; k < 4 && !w->err; k++)
        if (w->quiero[k] && bv_un_fichero(w, k, &t_desp) != 0) w->err = 1;
}

/* --------------------------------------------------------------------------------------------------- hilos (otro núcleo) -- */
static volatile int bv_carga_parar;
static volatile uint64_t bv_carga_bytes;
static volatile int bv_hilo_listo;

static void bv_carga_bucle(void) {
    size_t n = 4u << 20;
    uint8_t *a = malloc(n), *b = malloc(n);
    uint64_t hecho = 0;
    if (a && b) {
        memset(a, 0x5A, n), memset(b, 0xA5, n);
        while (!bv_carga_parar) {
            memcpy(b, a, n);
            memcpy(a, b, n);
            hecho += 2 * (uint64_t)n;
            bv_carga_bytes = hecho;
        }
    }
    free(a), free(b);
}

#if defined(__vita__)
/* RKO (03/12/26 07:28) — T9.12 (A): con plat_hilo_crear (registro propio en el trampolín por hilo): fn(void*) y núcleo k = bit k */
static int bv_vita_dec(void* p) {
    bv_todo((BvTrabajo*)p);
    return 0;
}
static int bv_vita_carga(void* p) {
    (void)p;
    bv_carga_bucle();
    return 0;
}
#else
static void* bv_pt_dec(void* p) {
    bv_todo((BvTrabajo*)p);
    return NULL;
}
static void* bv_pt_carga(void* p) {
    (void)p;
    bv_carga_bucle();
    return NULL;
}
/* la K-ésima CPU permitida al proceso (aislar.sh lo limita a un conjunto): -1 si no hay tantas */
static int bv_cpu(int k) {
    cpu_set_t s;
    if (sched_getaffinity(0, sizeof s, &s) != 0) return -1;
    for (int c = 0, i = 0; c < CPU_SETSIZE; c++)
        if (CPU_ISSET(c, &s) && i++ == k) return c;
    return -1;
}
#endif

/* corre bv_todo según las opciones; devuelve el caudal de la carga (MB/s, 0 sin carga) en *mbs y una línea de dónde corrió */
static int bv_correr(BvTrabajo* w, double* mbs, char* donde, size_t ndonde) {
    uint64_t t0 = plat_us();
    *mbs = 0;
    bv_carga_parar = 0, bv_carga_bytes = 0;
    if (!w->hilo && !w->carga) {
        snprintf(donde, ndonde, "en el hilo del banco (sin fijar núcleo)");
        bv_todo(w);
        return 0;
    }
#if defined(__vita__)
    if ((w->hilo && (w->nucleo < 0 || w->nucleo > 2)) || (w->carga && (w->carga_nucleo < 0 || w->carga_nucleo > 2)))
        return snprintf(w->msg, sizeof w->msg, "núcleo fuera de 0-2"), -1;
    /* RKO (03/12/26 07:28) — T9.12 (A): sin apagar el trampolín (por hilo); plat_hilo_crear registra cada hilo y plat_hilo_esperar lo borra */
    int tc = -1, td = -1;
    int r = 0;
    if (w->carga) {
        tc = plat_hilo_crear("scon4-carga", bv_vita_carga, NULL, 0x10000, 1u << w->carga_nucleo, 0); /* creado y sin arrancar: ya borrado */
        if (tc < 0) r = -1;
        else sceKernelDelayThread(200000); /* que la carga esté en marcha antes de medir */
    }
    if (r == 0 && w->hilo) {
        td = plat_hilo_crear("scon4-video", bv_vita_dec, w, 1u << 20, 1u << w->nucleo, 0);
        if (td < 0) r = -1;
        else
            while (plat_hilo_esperar(td, NULL, 500000) == 1) /* esperar despertando la Vita (≥ 1 por segundo) */
                if (w->ctx->despierta) w->ctx->despierta();
    } else if (r == 0) {
        bv_todo(w); /* carga sin hilo: el decodificador en el hilo del banco */
    }
    double s = (double)(plat_us() - t0) / 1e6;
    bv_carga_parar = 1;
    if (tc >= 0) plat_hilo_esperar(tc, NULL, 0);
    if (r != 0) return snprintf(w->msg, sizeof w->msg, "no se pudo crear un hilo (0x%08X / 0x%08X)", (unsigned)td, (unsigned)tc), -1;
    *mbs = s > 0 ? (double)bv_carga_bytes / 1e6 / s : 0;
    snprintf(donde, ndonde, "%s%s", w->hilo ? "decodificador en el hilo «scon4-video», núcleo " : "decodificador en el hilo del banco",
             "");
    if (w->hilo) snprintf(donde + strlen(donde), ndonde - strlen(donde), "%d", w->nucleo);
    if (w->carga) snprintf(donde + strlen(donde), ndonde - strlen(donde), "; carga (memcpy 2 x 4 MiB) en el núcleo %d", w->carga_nucleo);
    return 0;
#else
    pthread_t pc, pd;
    int cd = bv_cpu(w->nucleo), cc = bv_cpu(w->carga_nucleo), r = 0, hay_c = 0;
    if ((w->hilo && cd < 0) || (w->carga && cc < 0)) return snprintf(w->msg, sizeof w->msg, "no hay tantas CPU permitidas"), -1;
    if (w->carga) {
        pthread_attr_t a;
        cpu_set_t s;
        CPU_ZERO(&s);
        CPU_SET(cc, &s);
        pthread_attr_init(&a);
        pthread_attr_setaffinity_np(&a, sizeof s, &s);
        if (pthread_create(&pc, &a, bv_pt_carga, NULL) != 0) r = -1;
        else hay_c = 1;
        pthread_attr_destroy(&a);
    }
    if (r == 0 && w->hilo) {
        pthread_attr_t a;
        cpu_set_t s;
        CPU_ZERO(&s);
        CPU_SET(cd, &s);
        pthread_attr_init(&a);
        pthread_attr_setaffinity_np(&a, sizeof s, &s);
        pthread_attr_setstacksize(&a, 1u << 20);
        if (pthread_create(&pd, &a, bv_pt_dec, w) != 0) r = -1;
        else pthread_join(pd, NULL);
        pthread_attr_destroy(&a);
    } else if (r == 0) {
        bv_todo(w);
    }
    double s = (double)(plat_us() - t0) / 1e6;
    bv_carga_parar = 1;
    if (hay_c) pthread_join(pc, NULL);
    if (r != 0) return snprintf(w->msg, sizeof w->msg, "no se pudo crear un hilo"), -1;
    *mbs = s > 0 ? (double)bv_carga_bytes / 1e6 / s : 0;
    snprintf(donde, ndonde, "%s", w->hilo ? "decodificador en un hilo fijado a la CPU " : "decodificador en el hilo del banco");
    if (w->hilo) snprintf(donde + strlen(donde), ndonde - strlen(donde), "%d (índice %d entre las permitidas)", cd, w->nucleo);
    if (w->carga) snprintf(donde + strlen(donde), ndonde - strlen(donde), "; carga (memcpy 2 x 4 MiB) en la CPU %d (índice %d entre las permitidas)", cc, w->carga_nucleo);
    return 0;
#endif
}

/* ------------------------------------------------------------------------------------------------------------- resumen -- */
static int bv_cmp(const void* a, const void* b) {
    uint32_t x = *(const uint32_t*)a, y = *(const uint32_t*)b;
    return x < y ? -1 : x > y;
}
static uint32_t bv_pct(const uint32_t* v, size_t n, double p) {
    size_t i = (size_t)(p * (double)(n - 1) + 0.5);
    return v[i < n ? i : n - 1];
}
static void bv_fila(FILE* f, const BancoCtx* c, const char* nom, uint32_t* v, size_t n, uint32_t periodo) {
    uint64_t s = 0;
    size_t lentos = 0;
    if (!n) return;
    for (size_t i = 0; i < n; i++) s += v[i], lentos += periodo && v[i] > periodo;
    qsort(v, n, sizeof *v, bv_cmp);
    char l[256];
    snprintf(l, sizeof l, "%-24s %6u %9.3f %9.3f %9.3f %9.3f %9.3f %6u (%5.1f %%)\n", nom, (unsigned)n, (double)s / (double)n / 1000.0,
             bv_pct(v, n, .50) / 1000.0, bv_pct(v, n, .95) / 1000.0, bv_pct(v, n, .99) / 1000.0, v[n - 1] / 1000.0, (unsigned)lentos,
             100.0 * (double)lentos / (double)n);
    if (f) fputs(l, f);
    c->pant("%s", l);
}

/* la cola mínima: d[i] = coste del fotograma i (µs), T = periodo. Con N fotogramas de cola: el decodificador llena N (latencia S = lo
 * que tarda) y luego el fotograma j (j ≥ N) espera a que se libre el sitio del j − N (cuando acaba de mostrarse, S + (j − N + 1)·T); el
 * fotograma j tiene que estar antes de su hora, S + j·T. Devuelve si cabe con N y deja S y los tardíos (el decodificador no salta). */
static int bv_cabe(const uint32_t* d, uint32_t n, uint32_t N, uint64_t T, uint64_t* S, uint32_t* tarde) {
    uint64_t c = 0;
    uint32_t i, malos = 0;
    for (i = 0; i < n && i < N; i++) c += d[i];
    *S = c;
    for (; i < n; i++) {
        uint64_t libre = *S + (uint64_t)(i - N + 1) * T;
        uint64_t s = c > libre ? c : libre;
        c = s + d[i];
        if (c > *S + (uint64_t)i * T) malos++;
    }
    if (tarde) *tarde = malos;
    return malos == 0;
}
static void bv_cola(FILE* f, const BancoCtx* c, const char* nom, const char* que, const uint32_t* d, uint32_t n, uint32_t T) {
    uint64_t S = 0, S3 = 0;
    uint32_t N, tarde3 = 0;
    uint64_t suma = 0;
    for (uint32_t i = 0; i < n; i++) suma += d[i];
    bv_cabe(d, n, n < 3 ? n : 3, T, &S3, &tarde3);
    for (N = 1; N <= n; N++)
        if (bv_cabe(d, n, N, T, &S, NULL)) break;
    if (N > n) N = n, bv_cabe(d, n, N, T, &S, NULL);
    char l[400];
    snprintf(l, sizeof l,
             "cola %-8s %-22s media %.3f ms frente a %.3f ms; cola mínima N = %u fotogramas (%.2f MiB, latencia al empezar %.1f ms)%s; con N = 3: "
             "%u tarde\n",
             nom, que, n ? (double)suma / n / 1000.0 : 0.0, T / 1000.0, N, (double)N * BV_IMG_BYTES / 1048576.0, (double)S / 1000.0,
             N >= n && n > 3 ? " = el vídeo entero: no va al ritmo" : "", tarde3);
    if (n && suma > (uint64_t)T * n) /* la media no cabe en el periodo: lo que habría que acelerar */
        snprintf(l + strlen(l) - 1, sizeof l - strlen(l) + 1, "; la media pasa del periodo: hace falta x%.2f\n", (double)suma / n / T);
    if (f) fputs(l, f);
    c->pant("%s", l);
}

static void bv_opciones(BvTrabajo* w, const char* arg) {
    char buf[512], *p, *sv = NULL;
    int alguno = 0;
    snprintf(buf, sizeof buf, "%s", arg ? arg : "");
    for (p = strtok_r(buf, " \t\r\n", &sv); p; p = strtok_r(NULL, " \t\r\n", &sv)) {
        if (!strncmp(p, "fichero=", 8)) {
            int k = bv_fich(p + 8);
            if (k >= 0) w->quiero[k] = alguno = 1;
            else if (!strcmp(p + 8, "todos")) w->quiero[0] = w->quiero[1] = w->quiero[2] = w->quiero[3] = alguno = 1;
        } else if (!strcmp(p, "hilo")) w->hilo = 1;
        else if (!strcmp(p, "carga")) w->carga = 1;
        else if (!strncmp(p, "nucleo=", 7)) w->nucleo = atoi(p + 7);
        else if (!strncmp(p, "carga_nucleo=", 13)) w->carga_nucleo = atoi(p + 13);
        else if (!strncmp(p, "audio=", 6)) w->audio = atoi(p + 6) != 0;
        else if (!strncmp(p, "hash=", 5)) w->hash = atoi(p + 5) != 0;
        else if (!strncmp(p, "ref=", 4)) w->ref_v = strdup(p + 4);
        else if (!strncmp(p, "audioref=", 9)) w->ref_a = strdup(p + 9);
        else w->ctx->pant("pase V: opción desconocida «%s» (no se usa)\n", p);
    }
    if (!alguno) w->quiero[0] = w->quiero[1] = w->quiero[2] = w->quiero[3] = 1;
}

int banco_video(const BancoCtx* ctx) {
    static BvTrabajo w; /* grande y del pase: estático (el banco hace un pase por arranque) */
    char ruta[600], rv[600], ra[600], donde[200];
    double mbs = 0;
    memset(&w, 0, sizeof w);
    w.ctx = ctx, w.audio = 1, w.hash = 1, w.nucleo = 1, w.carga_nucleo = 0;
    bv_opciones(&w, ctx->arg);
    snprintf(rv, sizeof rv, "%s/ref/fotogramas.tsv", ctx->dir);
    snprintf(ra, sizeof ra, "%s/ref/audio.tsv", ctx->dir);
    if (!w.ref_v) w.ref_v = rv;
    if (!w.ref_a) w.ref_a = ra;
    static const char* const ext[] = {".tiempos.tsv", ".video.txt"};
    for (unsigned q = 0; q < 2; q++) snprintf(ruta, sizeof ruta, "%s%s", ctx->base, ext[q]), remove(ruta); /* Vita3K no trunca */
    ctx->pant("pase V (HVQM4): %s; frames %u por fichero (0 = todos); opciones «%s»\n", ctx->nombre, (unsigned)ctx->frames, ctx->arg ? ctx->arg : "");
    /* las 45 con C del port */
    int faltan = 0;
    for (int i = 0; i < 45; i++) {
        const GuestFn* g = gfn_by_guest(BV_FUNCS[i]);
        if (!g || gfn_is_unimpl(g)) faltan++;
    }
    if (faltan) return ctx->pant("pase V: faltan %d funciones del decodificador con C del port\n", faltan), 3;
    if (w.hash) {
        if (bv_lee_ref_v(&w.ref, w.ref_v) < 0) ctx->pant("pase V: sin la referencia %s: no se comprueban los fotogramas\n", w.ref_v);
        if (w.audio && bv_lee_ref_a(&w.ref, w.ref_a) < 0) ctx->pant("pase V: sin la referencia %s: no se comprueba el audio\n", w.ref_a);
    }
    BootState bs;
    if (gmem_init() != 0 || boot_from_iso(ctx->iso, &bs) != 0) return ctx->pant("pase V: no arranca la ISO %s\n", ctx->iso), 2;
    w.iso = fopen(ctx->iso, "rb");
    if (!w.iso) return ctx->pant("pase V: no se abre %s\n", ctx->iso), 2;
    static char isobuf[64 * 1024];
    setvbuf(w.iso, isobuf, _IOFBF, sizeof isobuf);
    uint64_t t0 = plat_us();
    int r = bv_correr(&w, &mbs, donde, sizeof donde);
    double total = (double)(plat_us() - t0) / 1e6;
    fclose(w.iso);
    if (r != 0 || w.err) return ctx->pant("pase V: %s\n", w.msg[0] ? w.msg : "error"), 2;

    /* el registro, fuera de la medida */
    snprintf(ruta, sizeof ruta, "%s.tiempos.tsv", ctx->base);
    FILE* ft = fopen(ruta, "w");
    if (ft) {
        fprintf(ft, "# RKO — scon4-banco (T8.25) pase V %s: una fila por trama en el orden del fichero (V = fotograma, A = audio)\n", ctx->nombre);
        fprintf(ft, "fichero\tclase\tidx\ttipo\tbytes\tus_leer\tus_dec\tigual\n");
        for (int k = 0; k < 4; k++)
            for (uint32_t i = 0; i < w.nt[k]; i++) {
                const BvTrama* e = &w.t[k][i];
                const char* tt = e->video ? (e->id2 == 0x10 ? "I" : e->id2 == 0x20 ? "P" : "B") : (e->id2 == 1 ? "A1" : "A2");
                fprintf(ft, "%s\t%s\t%u\t%s\t%u\t%u\t%u\t%s\n", BV_NOMBRES[k], e->video ? "V" : "A", e->idx, tt, e->tam, e->us_leer,
                        e->us_dec, e->igual == 2 ? "-" : e->igual ? "1" : "0");
            }
        fclose(ft);
    }
    snprintf(ruta, sizeof ruta, "%s.video.txt", ctx->base);
    FILE* f = fopen(ruta, "w");
    char l[600];
    snprintf(l, sizeof l, "# RKO — scon4-banco (T8.25) pase V %s: %s; %.1f s; CPU %d MHz%s\n", ctx->nombre, donde, total, plat_cpu_mhz(0),
             w.carga ? "" : "");
    if (f) fputs(l, f);
    ctx->pant("%s", l);
    if (w.carga) {
        snprintf(l, sizeof l, "carga: %.0f MB/s copiados mientras se decodificaba\n", mbs);
        if (f) fputs(l, f);
        ctx->pant("%s", l);
    }
    if (w.hash)
        snprintf(l, sizeof l, "comprobación: fotogramas %u/%u iguales a %s; tramas de audio %u/%u iguales a %s; %u sin fila en la referencia\n",
                 w.hechas_v - w.dist_v, w.hechas_v, w.ref_v, w.hechas_a - w.dist_a, w.hechas_a, w.ref_a, w.sin_ref);
    else
        snprintf(l, sizeof l, "comprobación: apagada (hash=0); %u fotogramas, %u tramas de audio\n", w.hechas_v, w.hechas_a);
    if (f) fputs(l, f);
    ctx->pant("%s", l);
    const char* cab = "qué                           n     media       p50       p95       p99       máx  > periodo   (ms)\n";
    if (f) fputs(cab, f);
    ctx->pant("%s", cab);
    /* por fichero y en total: I, P (decodificar), audio por trama, lectura por fotograma (con su audio) y el total por fotograma */
    uint32_t ntot = 0;
    for (int k = 0; k < 4; k++) ntot += w.nt[k];
    uint32_t* v = malloc((ntot ? ntot : 1) * sizeof *v);
    uint32_t* d = malloc((ntot ? ntot : 1) * sizeof *d);
    uint32_t* dd = malloc((ntot ? ntot : 1) * sizeof *dd);
    if (!v || !d || !dd) return free(v), free(d), free(dd), f ? fclose(f) : 0, ctx->pant("pase V: sin memoria para el resumen\n"), 2;
    uint32_t per_max = 0;
    for (int k = 0; k < 4; k++) if (w.nt[k] && w.us_periodo[k] > per_max) per_max = w.us_periodo[k];
    for (int k = -1; k < 4; k++) { /* -1 = todos */
        if (k >= 0 && !w.nt[k]) continue;
        uint32_t T = k >= 0 ? w.us_periodo[k] : per_max;
        const char* nom = k >= 0 ? BV_NOMBRES[k] : "todos";
        static const char* const que[5] = {"I", "P", "audio (trama)", "leer (fotog.)", "total (fotog.)"};
        for (int q = 0; q < 5; q++) {
            size_t n = 0;
            for (int kk = 0; kk < 4; kk++) {
                if (k >= 0 && kk != k) continue;
                uint32_t acc_l = 0, acc_a = 0; /* el audio y la lectura de las tramas de audio van con el fotograma siguiente */
                for (uint32_t i = 0; i < w.nt[kk]; i++) {
                    const BvTrama* e = &w.t[kk][i];
                    if (!e->video) {
                        if (q == 2) v[n++] = e->us_dec;
                        acc_l += e->us_leer, acc_a += e->us_dec;
                        continue;
                    }
                    if ((q == 0 && e->id2 == 0x10) || (q == 1 && e->id2 == 0x20)) v[n++] = e->us_dec;
                    else if (q == 3) v[n++] = e->us_leer + acc_l;
                    else if (q == 4) v[n++] = e->us_leer + acc_l + e->us_dec + acc_a;
                    acc_l = acc_a = 0;
                }
            }
            char nn[40];
            snprintf(nn, sizeof nn, "%s %s", nom, que[q]);
            bv_fila(f, ctx, nn, v, n, q == 2 ? 0 : T);
        }
    }
    /* la cola mínima, por fichero (cada vídeo empieza con su cola vacía): con lectura (todo en el mismo hilo) y sin ella (la lectura en
     * otro hilo o por adelantado) */
    for (int k = 0; k < 4; k++) {
        if (!w.nt[k]) continue;
        uint32_t n = 0, acc_l = 0, acc_a = 0;
        for (uint32_t i = 0; i < w.nt[k]; i++) {
            const BvTrama* e = &w.t[k][i];
            if (!e->video) {
                acc_l += e->us_leer, acc_a += e->us_dec;
                continue;
            }
            d[n] = e->us_leer + acc_l + e->us_dec + acc_a;
            dd[n] = e->us_dec + acc_a;
            n++;
            acc_l = acc_a = 0;
        }
        bv_cola(f, ctx, BV_NOMBRES[k], "(decodificar + audio)", dd, n, w.us_periodo[k]);
        bv_cola(f, ctx, BV_NOMBRES[k], "(+ leer de la ISO)", d, n, w.us_periodo[k]);
    }
    snprintf(l, sizeof l, "memoria fija del decodificador: workbuff 0x%x B + 3 imágenes de 450 KiB + fotograma <= 128 KiB; cola: N x 450 KiB\n",
             (unsigned)HVQM4BuffSize(DP(HVQM4SeqObj, BV_SEQ)));
    if (f) fputs(l, f), fclose(f);
    ctx->pant("%s", l);
    free(v), free(d), free(dd);
    for (int k = 0; k < 4; k++) free(w.t[k]), free(w.ref.v[k]), free(w.ref.a[k]);
    int distinto = w.hash && (w.dist_v || w.dist_a);
    ctx->pant("pase V: %s\n", !w.hash ? "medido (sin comprobar)" : distinto ? "medido, DISTINTO de la referencia" : "medido, todo igual a la referencia");
    return distinto ? 1 : 0;
}
