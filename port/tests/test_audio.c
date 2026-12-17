/* RKO (15/11/26 08:26) — T8.3 (A): pruebas de la salida de sonido del host (port/src/audio): el decodificador ADP (vectores del oráculo
 * de B y pistas reales de la ISO frente a los CRC de adp.py = ffmpeg), el render en tiempo virtual con fotos sintéticas (inicio y fin
 * dentro de un frame, pausa de la AI, pista siguiente, «parar al final», «sin hueco» y su salida, volumen, 32 kHz), el camino entero
 * (cola → hilo → render → WAV, repetible byte a byte, con la cola llena y el hilo retenido: el productor no bloquea), el apagado (ni
 * hilo ni fichero) y SDL3 con el controlador «dummy» (nunca altavoces). Uso: test_audio [G4NJDA.iso [SG4JDA.iso]]; sin ISO, las
 * partes de la ISO se saltan. Escribe sus ficheros (disco sintético y WAV) en el directorio actual (la build). */
#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#include "audio/adp.h"
#include "audio/iso.h"
#include "audio/render.h"
#include "audio/salida.h"
#include "audio/salida_prueba.h"
#include "os/sonido.h"
#include "test_audio_adp_vectores.h"

extern void (*gos_audio_frame)(void);

static int fallos;
#define OK(c, ...)                                                                                                                         \
    do {                                                                                                                                   \
        if (!(c)) {                                                                                                                        \
            fallos++;                                                                                                                      \
            fprintf(stderr, "FALLO %s:%d: ", __FILE__, __LINE__);                                                                          \
            fprintf(stderr, __VA_ARGS__);                                                                                                  \
            fputc('\n', stderr);                                                                                                           \
        }                                                                                                                                  \
    } while (0)

/* ------------------------------------------------------------------------------------------------------------- utilidades ---- */
static uint32_t crc_tab[256];
static void crc_iniciar(void) {
    for (uint32_t i = 0; i < 256; i++) {
        uint32_t c = i;
        for (int k = 0; k < 8; k++) c = c & 1 ? 0xEDB88320u ^ (c >> 1) : c >> 1;
        crc_tab[i] = c;
    }
}
static uint32_t crc32_mas(uint32_t c, const uint8_t* p, size_t n) {
    c = ~c;
    while (n--) c = crc_tab[(c ^ *p++) & 0xFF] ^ (c >> 8);
    return ~c;
}
/* CRC del PCM s16le intercalado */
static uint32_t crc_pcm(uint32_t c, const int16_t* pcm, size_t muestras) {
    uint8_t b[4];
    for (size_t i = 0; i < muestras; i++) {
        b[0] = (uint8_t)pcm[2 * i], b[1] = (uint8_t)((uint16_t)pcm[2 * i] >> 8);
        b[2] = (uint8_t)pcm[2 * i + 1], b[3] = (uint8_t)((uint16_t)pcm[2 * i + 1] >> 8);
        c = crc32_mas(c, b, 4);
    }
    return c;
}

#if defined(_WIN32)
/* RKO (11/12/26 19:22) — T10.2 (F10): en Windows no hay /proc; los hilos del proceso, con una instantánea de Toolhelp (cuenta también los
 * del grupo de hilos del cargador de ntdll, que no cambian durante la prueba: lo que se compara es la diferencia) */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <tlhelp32.h>
static int hilos(void) {
    HANDLE s = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);
    THREADENTRY32 t;
    DWORD yo = GetCurrentProcessId();
    int n = 0;
    if (s == INVALID_HANDLE_VALUE) return -1;
    t.dwSize = sizeof t;
    if (Thread32First(s, &t))
        do
            if (t.th32OwnerProcessID == yo) n++;
        while (Thread32Next(s, &t));
    CloseHandle(s);
    return n;
}
#else
static int hilos(void) {
    DIR* d = opendir("/proc/self/task");
    struct dirent* e;
    int n = 0;
    if (!d) return -1;
    while ((e = readdir(d)) != NULL)
        if (e->d_name[0] != '.') n++;
    closedir(d);
    return n;
}
#endif

static void dormir_ms(long ms) {
    struct timespec ts = {0, ms * 1000000L};
    nanosleep(&ts, NULL);
}

/* RKO (17/11/26 15:22) — T8.7 (R): los hilos tras pthread_join. El kernel despierta a pthread_join al borrar el tid del hilo (CLONE_CHILD_CLEARTID, en
 * exit_mm) y su entrada de /proc/self/task se va un poco después (release_task): con la máquina cargada, hilos() justo tras au_cerrar
 * todavía lo cuenta («wav: tras cerrar quedan 2 hilos (antes 1)», visto una vez con ctest -j3 en T8.7). Se espera hasta 2 s a que baje. */
static int hilos_tras_cerrar(int esperado) {
    int n = hilos();
    for (int i = 0; i < 400 && n > esperado; i++) dormir_ms(5), n = hilos();
    return n;
}

/* ------------------------------------------------------------------------------------------------- 1. ADP: vectores de B ---- */
static void prueba_vectores(const char* nombre, const uint8_t* blq, size_t nb, const int16_t* esp) {
    AdpEstado e;
    int16_t pcm[56];
    size_t mal = 0;

    adp_reiniciar(&e);
    for (size_t b = 0; b < nb / 32; b++) {
        adp_bloque(&e, blq + 32 * b, pcm);
        for (int i = 0; i < 56; i++)
            if (pcm[i] != esp[56 * b + i]) {
                if (!mal) fprintf(stderr, "  %s: bloque %zu muestra %d: %d, oráculo %d\n", nombre, b, i, pcm[i], esp[56 * b + i]);
                mal++;
            }
    }
    OK(mal == 0, "ADP frente al oráculo de B (%s): %zu muestras distintas", nombre, mal);
}

/* ---------------------------------------------------------------------------------------------- disco sintético en memoria ---- */
#define DISCO_TAM (96u << 10)
static uint8_t disco[DISCO_TAM];
#define A_INI 0x0000u
#define A_LEN (300u * 32)  /* 8400 muestras ≈ 175 ms */
#define B_INI 0x4000u
#define B_LEN (200u * 32)  /* 5600 muestras */
static int lecturas_mem;

static int leer_mem(void* ctx, uint32_t off, uint32_t len, uint8_t* buf) {
    (void)ctx;
    lecturas_mem++;
    for (uint32_t i = 0; i < len; i++) buf[i] = off + i < DISCO_TAM ? disco[off + i] : 0;
    return 0;
}

static void disco_iniciar(void) {
    uint32_t x = 12345;
    for (uint32_t i = 0; i < DISCO_TAM; i++) {
        x = x * 1103515245u + 12345u;
        disco[i] = (uint8_t)(x >> 16);
    }
    /* cabeceras con desplazamiento 4..11 (muestras de tamaño razonable) */
    for (uint32_t b = 0; b < DISCO_TAM / 32; b++) {
        disco[32 * b] = (uint8_t)((disco[32 * b] & 0x30) | (4 + (disco[32 * b] & 7)));
        disco[32 * b + 1] = (uint8_t)((disco[32 * b + 1] & 0x30) | (4 + (disco[32 * b + 1] & 7)));
    }
}

/* la pista decodificada desde cero */
static int16_t* ref_pista(uint32_t ini, uint32_t len) {
    uint32_t nb = len / 32;
    int16_t* p = malloc((size_t)nb * 56 * sizeof *p);
    AdpEstado e;
    adp_reiniciar(&e);
    for (uint32_t b = 0; b < nb; b++) adp_bloque(&e, disco + ini + 32 * b, p + 56 * b);
    return p;
}

/* --------------------------------------------------------------------------- la unidad, modelo mínimo para generar fotos ---- */
typedef struct Uni {
    int activo, ai, parar;
    uint32_t ini, len, sini, slen, muestras, fines, medios;
    int64_t tl;
    uint64_t frac;
} Uni;

static uint32_t mp(uint32_t len) { return len / 32 * 28; }

static void uni_avanzar(Uni* u, int64_t t) {
    if (u->ai) {
        uint64_t tot = (uint64_t)(t - u->tl) * 2 + u->frac, n = tot / u->medios;
        u->frac = tot % u->medios;
        while (u->activo && n > 0 && mp(u->len) > 0) {
            uint32_t falta = mp(u->len) - u->muestras;
            if (n < falta) {
                u->muestras += (uint32_t)n;
                break;
            }
            n -= falta;
            u->fines++;
            u->ini = u->sini, u->len = u->slen, u->muestras = 0;
            if (u->parar) u->parar = 0, u->activo = 0;
        }
    }
    u->tl = t;
}
static void uni_e1(Uni* u, int64_t t, uint32_t ini, uint32_t len) {
    uni_avanzar(u, t);
    if (u->parar) return;
    u->sini = ini, u->slen = len;
    if (!u->activo) u->ini = ini, u->len = len, u->muestras = 0, u->activo = 1;
}
static void uni_parar(Uni* u, int64_t t) { uni_avanzar(u, t), u->parar = 1; }
static void uni_ai(Uni* u, int64_t t, int on) { uni_avanzar(u, t), u->ai = on, u->frac = 0; }

static void uni_foto(Uni* u, int64_t t, AuFoto* f, uint8_t vol, uint8_t misma, uint8_t sin_hueco) {
    uni_avanzar(u, t);
    memset(f, 0, sizeof *f);
    f->t = t;
    f->s.activo = (u32)u->activo;
    f->s.corriendo = (u32)(u->activo && u->ai);
    f->s.parar_al_final = (u32)u->parar;
    f->s.inicio = u->ini, f->s.longitud = u->len, f->s.sig_inicio = u->sini, f->s.sig_longitud = u->slen;
    f->s.muestras = u->muestras;
    f->s.posicion = u->ini + 32 * (u->muestras / 28);
    f->s.fines = u->fines;
    f->s.medios = u->medios;
    f->vol_l = f->vol_r = vol;
    f->dtk_misma = misma;
    f->sin_hueco = sin_hueco;
}

#define FT 675675  /* un campo de VI a 59,94 Hz en ticks de 40,5 MHz */
#define T0 1234567 /* hora de la primera foto */
static int64_t tf(int k) { return T0 + (int64_t)k * FT; }

/* ------------------------------------------------------------------------------------------------------ captura del render ---- */
typedef struct Cap {
    int16_t* p;
    size_t n, cap;
} Cap;
static void cap_emitir(void* ctx, const int16_t* pcm, uint32_t n) {
    Cap* c = ctx;
    if (c->n + n > c->cap) {
        c->cap = (c->n + n) * 2;
        c->p = realloc(c->p, c->cap * 4);
    }
    memcpy(c->p + 2 * c->n, pcm, (size_t)n * 4);
    c->n += n;
}
static int es_cero(const Cap* c, size_t i) { return c->p[2 * i] == 0 && c->p[2 * i + 1] == 0; }
static size_t primer_no_cero(const Cap* c, size_t desde) {
    while (desde < c->n && es_cero(c, desde)) desde++;
    return desde;
}

/* guion: un vector de fotos generado con el modelo */
typedef struct Guion {
    AuFoto* f;
    int n;
} Guion;

static void render_guion(const Guion* g, Cap* c, AuRender* r) {
    memset(c, 0, sizeof *c);
    au_render_iniciar(r, leer_mem, NULL, cap_emitir, c);
    for (int i = 0; i < g->n; i++) au_render_foto(r, &g->f[i]);
}

/* (a) básico, (g) volumen, (h) 32 kHz: A con «parar al final» empieza a mitad del frame 3 */
static Guion guion_basico(int frames, uint8_t vol, uint32_t medios, int64_t* ts) {
    Guion g = {calloc((size_t)frames, sizeof(AuFoto)), frames};
    Uni u;
    memset(&u, 0, sizeof u);
    u.medios = medios, u.ai = 1, u.tl = 0;
    for (int k = 0; k < frames; k++) {
        if (k == 3) {
            *ts = tf(2) + 300001;
            uni_e1(&u, *ts, A_INI, A_LEN);
            uni_parar(&u, *ts + 1000);
        }
        uni_foto(&u, tf(k), &g.f[k], vol, 0, 0);
    }
    return g;
}

static void prueba_basico(void) {
    int64_t ts;
    Guion g = guion_basico(40, 255, AI_MEDIOS_TICKS_48K, &ts);
    Cap c;
    AuRender r;
    int16_t* A = ref_pista(A_INI, A_LEN);
    size_t s0, mal = 0, ceros_fuera = 0;
    uint64_t esp_ini;

    render_guion(&g, &c, &r);
    OK(c.n == au_render_reloj(&r, tf(39)), "básico: %zu muestras, el reloj dice %llu", c.n, (unsigned long long)au_render_reloj(&r, tf(39)));
    s0 = primer_no_cero(&c, 0);
    esp_ini = (uint64_t)(ts - T0) * 2 / AI_MEDIOS_TICKS_48K;
    OK(s0 + 2 >= esp_ini && s0 <= esp_ini + 2, "básico: A empieza en la muestra %zu, el reloj dice %llu", s0, (unsigned long long)esp_ini);
    for (size_t i = 0; i < mp(A_LEN) && s0 + i < c.n; i++)
        if (c.p[2 * (s0 + i)] != A[2 * i] || c.p[2 * (s0 + i) + 1] != A[2 * i + 1]) mal++;
    OK(mal == 0 && s0 + mp(A_LEN) <= c.n, "básico: %zu muestras de A distintas", mal);
    for (size_t i = s0 + mp(A_LEN); i < c.n; i++)
        if (!es_cero(&c, i)) ceros_fuera++;
    OK(ceros_fuera == 0, "básico: %zu muestras no nulas tras el final de A", ceros_fuera);
    OK(r.fotos == 40 && r.errores == 0 && r.saltos == 0, "básico: fotos %u errores %u saltos %u", r.fotos, r.errores, r.saltos);
    /* (g) volumen 128 fijo: s · 128 · 256 / 65280, truncando */
    {
        Guion g2 = guion_basico(40, 128, AI_MEDIOS_TICKS_48K, &ts);
        Cap c2;
        AuRender r2;
        size_t mal2 = 0;
        render_guion(&g2, &c2, &r2);
        OK(c2.n == c.n, "volumen: longitud %zu frente a %zu", c2.n, c.n);
        for (size_t i = 0; i < mp(A_LEN); i++) {
            int32_t el = (int32_t)((int64_t)A[2 * i] * 32768 / 65280), er = (int32_t)((int64_t)A[2 * i + 1] * 32768 / 65280);
            if (c2.p[2 * (s0 + i)] != el || c2.p[2 * (s0 + i) + 1] != er) mal2++;
        }
        OK(mal2 == 0, "volumen 128: %zu muestras distintas", mal2);
        free(c2.p), free(g2.f);
    }
    /* (h) 32 kHz: 2 → 3 */
    {
        Guion g3 = guion_basico(40, 255, AI_MEDIOS_TICKS_32K, &ts);
        Cap c3;
        AuRender r3;
        size_t nz = 0, a, b;
        render_guion(&g3, &c3, &r3);
        a = primer_no_cero(&c3, 0);
        b = c3.n;
        while (b > a && es_cero(&c3, b - 1)) b--;
        nz = b - a;
        OK(nz + 3 >= mp(A_LEN) * 3 / 2 && nz <= mp(A_LEN) * 3 / 2 + 3, "32 kHz: %zu muestras de salida para %u de entrada", nz, mp(A_LEN));
        OK(c3.n == au_render_reloj(&r3, tf(39)), "32 kHz: longitud %zu, reloj %llu", c3.n, (unsigned long long)au_render_reloj(&r3, tf(39)));
        /* referencia independiente: la salida q (desde el principio de la pista, con x[−1] = 0) interpola entre x[j−1] y x[j] con
         * j = q·1686 / 2529 y fracción q·1686 % 2529 (la primera salida es x[−1] = 0: a − 1) */
        {
            size_t mal3 = 0, q0 = a - 1;
            for (size_t q = 0; q < (size_t)mp(A_LEN) * 3 / 2 - 2; q++) {
                uint64_t pos = (uint64_t)q * 1686;
                size_t jj = (size_t)(pos / 2529);
                int64_t fr = (int64_t)(pos % 2529);
                for (int ch = 0; ch < 2; ch++) {
                    int32_t x0 = jj ? A[2 * (jj - 1) + ch] : 0, x1 = A[2 * jj + ch];
                    int32_t e = x0 + (int32_t)((int64_t)(x1 - x0) * fr / 2529);
                    if (c3.p[2 * (q0 + q) + ch] != e) mal3++;
                }
            }
            OK(mal3 == 0, "32 kHz: %zu muestras distintas de la interpolación de referencia", mal3);
        }
        free(c3.p), free(g3.f);
    }
    free(A), free(c.p), free(g.f);
}

/* (b) pausa de la AI a mitad: A[0..m) + silencio + A[m..] */
static void prueba_pausa(void) {
    Guion g = {calloc(60, sizeof(AuFoto)), 60};
    Uni u;
    Cap c;
    AuRender r;
    int16_t* A = ref_pista(A_INI, A_LEN);
    size_t s0, j = 0, mal = 0, ceros = 0, i;
    int64_t tp = tf(5) + 111111, tr = tf(11) + 222222;

    memset(&u, 0, sizeof u);
    u.medios = AI_MEDIOS_TICKS_48K, u.ai = 1;
    for (int k = 0; k < 60; k++) {
        if (k == 2) uni_e1(&u, tf(1) + 5000, A_INI, A_LEN), uni_parar(&u, tf(1) + 6000);
        if (k == 6) uni_ai(&u, tp, 0);
        if (k == 12) uni_ai(&u, tr, 1);
        uni_foto(&u, tf(k), &g.f[k], 255, 0, 0);
    }
    render_guion(&g, &c, &r);
    s0 = primer_no_cero(&c, 0);
    /* A[0..m) seguido, luego el silencio de la pausa (z muestras, ±3 de lo que dura) y A[m..] seguido; m = muestras al pausar */
    {
        uint32_t m = g.f[6].s.muestras;
        uint64_t esp = (uint64_t)(tr - tp) * 2 / AI_MEDIOS_TICKS_48K;
        int hallado = -1;
        for (i = 0; i < m; i++)
            if (c.p[2 * (s0 + i)] != A[2 * i] || c.p[2 * (s0 + i) + 1] != A[2 * i + 1]) mal++;
        OK(mal == 0, "pausa: %zu muestras distintas antes de la pausa", mal);
        for (int z = (int)esp - 3; z <= (int)esp + 3 && hallado < 0; z++) {
            size_t o = s0 + m + (size_t)z, bien = 1;
            for (i = 0; i < (size_t)z && bien; i++) bien = es_cero(&c, s0 + m + i);
            for (j = m; j < mp(A_LEN) && bien && o + j - m < c.n; j++) bien = c.p[2 * (o + j - m)] == A[2 * j] && c.p[2 * (o + j - m) + 1] == A[2 * j + 1];
            if (bien && o + mp(A_LEN) - m <= c.n) hallado = z;
        }
        OK(hallado >= 0, "pausa: tras %llu muestras (±3) de silencio no sigue A desde la muestra %u", (unsigned long long)esp, m);
        (void)ceros;
    }
    OK(c.n == au_render_reloj(&r, tf(59)), "pausa: longitud %zu, reloj %llu", c.n, (unsigned long long)au_render_reloj(&r, tf(59)));
    free(A), free(c.p), free(g.f);
}

/* (c) pista siguiente sin «parar al final»: A y luego B en bucle, de seguido */
static void prueba_siguiente(void) {
    Guion g = {calloc(50, sizeof(AuFoto)), 50};
    Uni u;
    Cap c;
    AuRender r;
    int16_t *A = ref_pista(A_INI, A_LEN), *B = ref_pista(B_INI, B_LEN);
    size_t s0, mal = 0, i;

    memset(&u, 0, sizeof u);
    u.medios = AI_MEDIOS_TICKS_48K, u.ai = 1;
    for (int k = 0; k < 50; k++) {
        if (k == 2) uni_e1(&u, tf(1) + 77777, A_INI, A_LEN);
        if (k == 4) uni_e1(&u, tf(3) + 1, B_INI, B_LEN);
        uni_foto(&u, tf(k), &g.f[k], 255, 0, 0);
    }
    render_guion(&g, &c, &r);
    s0 = primer_no_cero(&c, 0);
    for (i = s0; i < c.n; i++) {
        size_t j = i - s0;
        const int16_t* e = j < mp(A_LEN) ? &A[2 * j] : &B[2 * ((j - mp(A_LEN)) % mp(B_LEN))];
        if (c.p[2 * i] != e[0] || c.p[2 * i + 1] != e[1]) mal++;
    }
    OK(mal == 0 && c.n > s0 + mp(A_LEN) + 2 * mp(B_LEN), "siguiente: %zu muestras distintas de A+B+B… (%zu muestras)", mal, c.n - s0);
    free(A), free(B), free(c.p), free(g.f);
}

/* (c2) pista diminuta (3 bloques = 84 muestras) sin «parar al final»: ~10 finales por frame, la salida sigue la pista de seguido */
static void prueba_vueltas(void) {
    Guion g = {calloc(30, sizeof(AuFoto)), 30};
    Uni u;
    Cap c;
    AuRender r;
    int16_t* T = ref_pista(B_INI, 96);
    size_t s0, mal = 0, i;

    memset(&u, 0, sizeof u);
    u.medios = AI_MEDIOS_TICKS_48K, u.ai = 1;
    for (int k = 0; k < 30; k++) {
        if (k == 2) uni_e1(&u, tf(1) + 1234, B_INI, 96);
        uni_foto(&u, tf(k), &g.f[k], 255, 0, 0);
    }
    render_guion(&g, &c, &r);
    s0 = primer_no_cero(&c, 0);
    for (i = s0; i < c.n; i++) {
        size_t j = (i - s0) % 84;
        if (c.p[2 * i] != T[2 * j] || c.p[2 * i + 1] != T[2 * j + 1]) mal++;
    }
    {
        uint64_t e = (uint64_t)(tf(1) + 1234 - T0) * 2 / AI_MEDIOS_TICKS_48K;
        OK(s0 + 2 >= e && s0 <= e + 2, "vueltas: T empieza en la muestra %zu, el reloj dice %llu", s0, (unsigned long long)e);
    }
    OK(mal == 0 && g.f[29].s.fines > 200 && c.n + 2 >= au_render_reloj(&r, tf(29)) && c.n <= au_render_reloj(&r, tf(29)) + 2,
       "vueltas: %zu muestras distintas de T+T+…, %u finales, %zu muestras (reloj %llu)", mal, g.f[29].s.fines, c.n,
       (unsigned long long)au_render_reloj(&r, tf(29)));
    free(T), free(c.p), free(g.f);
}

/* (g2) rampa de volumen: el juego baja de 255 a 0 entre dos fotos; a mitad del intervalo suena a la mitad */
static void prueba_rampa(void) {
    int64_t ts;
    Guion g = guion_basico(40, 255, AI_MEDIOS_TICKS_48K, &ts);
    Cap c;
    AuRender r;
    int16_t* A = ref_pista(A_INI, A_LEN);
    size_t s0;
    double a0 = 0, am = 0, r0 = 0, rm = 0;

    for (int k = 7; k < 40; k++) g.f[k].vol_l = g.f[k].vol_r = 0; /* de 255 en la foto 6 a 0 en la 7 */
    render_guion(&g, &c, &r);
    s0 = primer_no_cero(&c, 0);
    {
        size_t i6 = (size_t)au_render_reloj(&r, tf(6)), n = (size_t)(au_render_reloj(&r, tf(7)) - au_render_reloj(&r, tf(6)));
        for (size_t i = 0; i < 100; i++) {
            size_t q0 = i6 + 2 + i, qm = i6 + n / 2 - 50 + i;
            a0 += abs(A[2 * (q0 - s0)]), r0 += abs(c.p[2 * q0]);
            am += abs(A[2 * (qm - s0)]), rm += abs(c.p[2 * qm]);
        }
    }
    OK(r0 > 0.9 * a0 && rm > 0.4 * am && rm < 0.6 * am, "rampa: al principio del intervalo %.2f y a la mitad %.2f del volumen", r0 / a0, rm / am);
    free(A), free(c.p), free(g.f);
    /* RKO (15/11/26 09:25) — T8.3 (R): el arranque como __DTKStartAi (volumen y AI a la vez): la foto de antes tiene volumen 0 y el stream sin
     * empezar; la primera muestra de A ya va con el volumen nuevo (128), sin rampa de un frame */
    {
        Guion g3 = guion_basico(40, 128, AI_MEDIOS_TICKS_48K, &ts);
        size_t mal = 0;

        A = ref_pista(A_INI, A_LEN);
        for (int k = 0; k < 3; k++) g3.f[k].vol_l = g3.f[k].vol_r = 0;
        render_guion(&g3, &c, &r);
        s0 = primer_no_cero(&c, 0);
        for (size_t i = 0; i < 2000 && s0 + i < c.n; i++)
            if (c.p[2 * (s0 + i)] != (int16_t)((int64_t)A[2 * i] * 128 * 256 / 65280) ||
                c.p[2 * (s0 + i) + 1] != (int16_t)((int64_t)A[2 * i + 1] * 128 * 256 / 65280))
                mal++;
        OK(mal == 0, "arranque: %zu de las 2000 primeras muestras de A no van con el volumen nuevo (rampa)", mal);
        free(A), free(c.p), free(g3.f);
    }
}

/* (d) repetición 2 como el DTK: A con «parar al final»; al acabar, 90 frames después se vuelve a preparar A. salida_b: en el segundo
 * hueco el juego prepara B en vez de A (el render sale del bucle). Devuelve el número de finales. */
static Guion guion_repite(int frames, uint8_t sin_hueco, int salida_b) {
    Guion g = {calloc((size_t)frames, sizeof(AuFoto)), frames};
    Uni u;
    int espera = -1, ciclos = 0;
    uint8_t vol = 255, estado = 1;

    memset(&u, 0, sizeof u);
    u.medios = AI_MEDIOS_TICKS_48K, u.ai = 1;
    for (int k = 0; k < frames; k++) {
        uint8_t misma = 1;
        if (k == 2) uni_e1(&u, tf(1) + 4321, A_INI, A_LEN), uni_parar(&u, tf(1) + 5000);
        uni_avanzar(&u, tf(k) - 60000);
        if (!u.activo && espera < 0 && k > 2) espera = k + 90;
        /* el re-arranque como el DTK: __DTKStopAi (volumen 0 y la AI en pausa, estado 3), E1 + «parar al final» y, un frame
         * después, __DTKStartAi (volumen y la AI en marcha, estado 1) */
        if (espera >= 0 && k == espera - 2) uni_ai(&u, tf(k) - 50000, 0), vol = 0, estado = 3;
        if (k == espera) {
            ciclos++;
            if (salida_b && ciclos == 2) uni_e1(&u, tf(k) - 3333, B_INI, B_LEN);
            else uni_e1(&u, tf(k) - 3333, A_INI, A_LEN);
            uni_parar(&u, tf(k) - 2000);
        }
        if (espera >= 0 && k == espera + 1) uni_ai(&u, tf(k) - 40000, 1), vol = 255, estado = 1, espera = -1;
        if (salida_b && ciclos >= 2) misma = 0;
        uni_foto(&u, tf(k), &g.f[k], vol, misma, sin_hueco);
        g.f[k].dtk_estado = estado;
        g.f[k].dtk_vol_l = g.f[k].dtk_vol_r = 255;
        if (salida_b && ciclos == 2 && u.activo && u.ini == B_INI && u.muestras > 3000) {   /* acaba con B sonando */
            g.n = k + 1;
            break;
        }
    }
    return g;
}

static void prueba_sin_hueco(void) {
    int16_t *A = ref_pista(A_INI, A_LEN), *B = ref_pista(B_INI, B_LEN);
    Cap c, c2;
    AuRender r, r2;
    size_t s0, i, mal = 0, ceros = 0;
    Guion g = guion_repite(400, 0, 0), g1 = guion_repite(400, 1, 0), g2;

    /* fiel: A, hueco, A, hueco… */
    render_guion(&g, &c, &r);
    s0 = primer_no_cero(&c, 0);
    for (i = s0; i < c.n; i++) ceros += es_cero(&c, i);
    OK(r.bucles == 0 && ceros > 2 * 80 * 801, "fiel: bucles %u, %zu muestras de silencio (los huecos)", r.bucles, ceros);
    /* sin hueco: A en bucle sin un solo cero desde el principio, y el re-arranque absorbido */
    render_guion(&g1, &c2, &r2);
    s0 = primer_no_cero(&c2, 0);
    for (i = s0; i < c2.n; i++) {
        size_t j = (i - s0) % mp(A_LEN);
        if (c2.p[2 * i] != A[2 * j] || c2.p[2 * i + 1] != A[2 * j + 1]) mal++;
    }
    OK(r2.bucles == 1 && r2.salidas_bucle == 0 && mal == 0, "sin hueco: bucles %u salidas %u, %zu muestras distintas de A+A+…", r2.bucles,
       r2.salidas_bucle, mal);
    OK(c2.n == c.n, "sin hueco: misma longitud que el fiel (%zu frente a %zu)", c2.n, c.n);
    /* (i) repetible */
    {
        Cap c3;
        AuRender r3;
        render_guion(&g1, &c3, &r3);
        OK(c3.n == c2.n && memcmp(c3.p, c2.p, c2.n * 4) == 0, "sin hueco: dos renders distintos");
        free(c3.p);
    }
    free(c.p), free(c2.p), free(g.f), free(g1.f);
    /* el DTK no la va a repetir (dtk_misma = 0): con «sin hueco» no hay bucle y sale como el fiel */
    {
        Guion gf = guion_repite(400, 0, 0), gs = guion_repite(400, 1, 0);
        Cap cf, cs;
        AuRender rf, rs;
        for (int k = 0; k < gs.n; k++) gs.f[k].dtk_misma = 0;
        render_guion(&gf, &cf, &rf);
        render_guion(&gs, &cs, &rs);
        OK(rs.bucles == 0 && cf.n == cs.n && memcmp(cf.p, cs.p, cf.n * 4) == 0, "sin repetición del DTK: bucles %u, distinto del fiel", rs.bucles);
        free(cf.p), free(cs.p), free(gf.f), free(gs.f);
    }
    /* (f) salida del bucle: en el segundo hueco suena B → fundido y luego B tal cual */
    g2 = guion_repite(600, 1, 1);
    render_guion(&g2, &c, &r);
    {
        const AuFoto* fin = &g2.f[g2.n - 1];
        size_t L = 2000, m = fin->s.muestras;
        mal = 0;
        OK(fin->s.inicio == B_INI && fin->s.activo && m > L, "salida: el guion no acaba en B (inicio %X, muestras %zu)", fin->s.inicio, m);
        for (i = 0; i < L && m >= L; i++) {
            size_t o = c.n - L + i, j = m - L + i;
            if (c.p[2 * o] != B[2 * j] || c.p[2 * o + 1] != B[2 * j + 1]) mal++;
        }
        OK(r.bucles == 1 && r.salidas_bucle == 1 && mal == 0, "salida del bucle: bucles %u salidas %u, cola de B con %zu distintas", r.bucles,
           r.salidas_bucle, mal);
        /* el fundido: antes de B hay silencio y, antes, el bucle bajando en 240 muestras (las últimas, mucho más flojas) */
        {
            size_t sb = c.n - m, e = sb - 1, ii;
            double fin = 0, ini = 0;
            while (e > 0 && es_cero(&c, e)) e--;
            for (ii = 0; ii < 20; ii++) fin += abs(c.p[2 * (e - ii)]) + abs(c.p[2 * (e - ii) + 1]);
            for (ii = 0; ii < 20; ii++) ini += abs(c.p[2 * (e - 239 + ii)]) + abs(c.p[2 * (e - 239 + ii) + 1]);
            OK(sb - e > 100 && fin < 0.25 * ini, "salida del bucle: sin fundido (las 20 últimas %.0f frente a las 20 primeras %.0f; hueco %zu)", fin, ini,
               sb - e);
        }
    }
    free(c.p), free(g2.f), free(A), free(B);
}

/* ----------------------------------------------------------------------------------- el camino entero: cola, hilo y WAV ---- */
static unsigned char* leer_fichero(const char* ruta, size_t* n) {
    FILE* f = fopen(ruta, "rb");
    unsigned char* p;
    long t;
    if (!f) return NULL;
    fseek(f, 0, SEEK_END);
    t = ftell(f);
    fseek(f, 0, SEEK_SET);
    p = malloc((size_t)t + 1);
    *n = fread(p, 1, (size_t)t, f);
    fclose(f);
    return p;
}

static uint32_t rd32le(const unsigned char* p) { return p[0] | (uint32_t)p[1] << 8 | (uint32_t)p[2] << 16 | (uint32_t)p[3] << 24; }

static void prueba_wav(const char* disco_f) {
    Guion g = guion_repite(3000, 1, 0);
    Cap ref;
    AuRender r;
    AuCuentas k;
    const char* w[2] = {"test_audio_1.wav", "test_audio_2.wav"};
    unsigned char* d[2] = {0, 0};
    size_t n[2] = {0, 0};
    int h0 = hilos();

    render_guion(&g, &ref, &r);
    gos_sonido_fijar(1);
    for (int v = 0; v < 2; v++) {
        OK(au_abrir(disco_f, 0, w[v]) == 0, "wav: au_abrir");
        au_prueba_cuentas(&k);
        OK(k.abierto && k.wav && !k.sdl && gos_audio_frame != NULL, "wav: abierto %d wav %d sdl %d gancho %p", k.abierto, k.wav, k.sdl,
           (void*)gos_audio_frame);
        OK(hilos() == h0 + 1, "wav: %d hilos (antes %d): falta el de audio", hilos(), h0);
        au_prueba_retener(1);   /* el hilo no saca nada: la cola se llena (1024) y el resto va a la lista privada */
        for (int i = 0; i < 1500; i++) au_prueba_foto(&g.f[i]);
        au_prueba_cuentas(&k);
        OK(k.fotos_render == 0 && k.pendientes == 1500u - 1024u, "wav: con el hilo retenido, %u fotos hechas y %u pendientes (esperaba 0 y %u)",
           k.fotos_render, k.pendientes, 1500u - 1024u);
        au_prueba_retener(0);
        dormir_ms(100);         /* el hilo vacía el anillo; las fotos nuevas tienen que ir DETRÁS de las 476 de la lista (orden) */
        for (int i = 1500; i < g.n; i++) au_prueba_foto(&g.f[i]);
        au_cerrar();
        au_prueba_cuentas(&k);
        OK(k.fotos_render == (uint32_t)g.n && !k.abierto && gos_audio_frame == NULL, "wav: tras cerrar, %u fotos hechas (de %d)", k.fotos_render, g.n);
        OK(hilos_tras_cerrar(h0) == h0, "wav: tras cerrar quedan %d hilos (antes %d)", hilos(), h0);
        au_cerrar(); /* idempotente */
        d[v] = leer_fichero(w[v], &n[v]);
        OK(d[v] != NULL && n[v] == 44 + ref.n * 4, "wav: %zu bytes, esperaba %zu", n[v], 44 + ref.n * 4);
        if (d[v] && n[v] >= 44) {
            OK(memcmp(d[v], "RIFF", 4) == 0 && memcmp(d[v] + 8, "WAVEfmt ", 8) == 0 && rd32le(d[v] + 24) == AU_HZ && rd32le(d[v] + 40) == n[v] - 44 &&
                   rd32le(d[v] + 4) == n[v] - 8 && d[v][22] == 2 && d[v][34] == 16,
               "wav: cabecera");
            if (n[v] == 44 + ref.n * 4) {
                size_t mal = 0;
                for (size_t i = 0; i < ref.n * 2; i++)
                    if ((int16_t)(d[v][44 + 2 * i] | d[v][45 + 2 * i] << 8) != ref.p[i]) mal++;
                OK(mal == 0, "wav: %zu muestras distintas del render directo", mal);
            }
        }
    }
    OK(n[0] == n[1] && d[0] && d[1] && memcmp(d[0], d[1], n[0]) == 0, "wav: dos ejecuciones dan ficheros distintos");
    free(d[0]), free(d[1]), free(ref.p), free(g.f);
}

/* apagado: ni hilo, ni fichero, ni gancho */
static void prueba_apagado(const char* disco_f) {
    const char* w = "test_audio_apagado_NO_DEBE_EXISTIR.wav";
    AuCuentas k;
    int h0 = hilos();
    AuFoto f;

    memset(&f, 0, sizeof f);
    gos_sonido_fijar(0);
    au_volumen(50, 50), au_silencio(1), au_sin_hueco(1), au_pausa(1); /* antes de abrir y apagado: solo guardan */
    au_volumen(100, 100), au_silencio(0), au_sin_hueco(0), au_pausa(0);
    OK(au_abrir(disco_f, 1, w) == 0, "apagado: au_abrir");
    au_prueba_cuentas(&k);
    OK(!k.abierto && gos_audio_frame == NULL && hilos() == h0 && access(w, F_OK) != 0, "apagado: abierto %d gancho %p hilos %d/%d fichero %d",
       k.abierto, (void*)gos_audio_frame, hilos(), h0, access(w, F_OK) == 0);
    au_frame();
    au_prueba_foto(&f);
    au_cerrar();
    /* encendido sin SDL ni WAV: tampoco */
    gos_sonido_fijar(1);
    OK(au_abrir(disco_f, 0, NULL) == 0, "sin salida: au_abrir");
    au_prueba_cuentas(&k);
    OK(!k.abierto && gos_audio_frame == NULL && hilos() == h0, "sin salida: abierto %d hilos %d/%d", k.abierto, hilos(), h0);
    au_cerrar();
    gos_sonido_fijar(0);
}

#ifdef SCON4_AUDIO_SDL
/* SDL3 con el controlador «dummy» (nunca altavoces): el dispositivo consume a ritmo real */
static void prueba_sdl(const char* disco_f) {
    Guion g = guion_repite(150, 1, 0);
    AuCuentas k;

    setenv("SDL_AUDIO_DRIVER", "dummy", 1);
    gos_sonido_fijar(1);
    OK(au_abrir(disco_f, 1, NULL) == 0, "sdl: au_abrir");
    au_prueba_cuentas(&k);
    OK(k.abierto && k.sdl && !k.wav, "sdl: abierto %d sdl %d wav %d", k.abierto, k.sdl, k.wav);
    for (int i = 0; i < g.n; i++) {
        au_prueba_foto(&g.f[i]);
        dormir_ms(16);
        if (i == 60) au_pausa(1);
        if (i == 75) au_pausa(0);
        if (i == 90) au_volumen(50, 80);
    }
    dormir_ms(100);
    au_prueba_cuentas(&k);
    OK(k.consumidas > 48043 / 2, "sdl: el dispositivo solo se ha llevado %llu muestras", (unsigned long long)k.consumidas);
    au_cerrar();
    au_prueba_cuentas(&k);
    OK(!k.abierto, "sdl: sigue abierto");
    /* RKO (15/11/26 09:25) — T8.3 (R): el silencio de las opciones (y el volumen 0) con el juego en marcha: el dispositivo tiene que seguir
     * consumiendo (a ganancia 0). Antes no consumía: el anillo subía hasta el umbral de salto y el callback saltaba cada ~100 ms, el PI
     * se iba al tope (+0,5 %) y al quitar el silencio sonaban hasta 100 ms viejos. Las fotos van al ritmo del juego (un campo, reloj
     * absoluto), así que sin silencio no hay saltos: se cuentan solo los de la fase callada. */
    {
        Guion g2 = guion_repite(240, 0, 0);
        AuCuentas ka, kb;
        struct timespec ts;

        memset(&ka, 0, sizeof ka), memset(&kb, 0, sizeof kb);
        OK(au_abrir(disco_f, 1, NULL) == 0, "sdl silencio: au_abrir");
        clock_gettime(CLOCK_MONOTONIC, &ts);
        for (int i = 0; i < g2.n; i++) {
            au_prueba_foto(&g2.f[i]);
            ts.tv_nsec += 16683333L; /* FT ticks = 16,683 ms */
            if (ts.tv_nsec >= 1000000000L) ts.tv_sec++, ts.tv_nsec -= 1000000000L;
            while (clock_nanosleep(CLOCK_MONOTONIC, TIMER_ABSTIME, &ts, NULL) != 0) {}
            if (i == 60) au_prueba_cuentas(&ka), au_silencio(1);
            if (i == 210) au_prueba_cuentas(&kb), au_volumen(100, 100), au_silencio(0);
            if (i == 135) au_silencio(0), au_volumen(0, 100); /* la segunda mitad, con el volumen a 0 */
        }
        au_cerrar();
        OK(kb.saltos == ka.saltos && kb.perdidas == 0 && kb.consumidas > ka.consumidas + 48043u * 2u,
           "sdl silencio: %u saltos y %u perdidas callado, %llu consumidas", kb.saltos - ka.saltos, kb.perdidas,
           (unsigned long long)(kb.consumidas - ka.consumidas));
        free(g2.f);
    }
    fprintf(stderr, "  sdl (dummy): %llu muestras consumidas, %u subflujos, %u saltos, %u perdidas\n", (unsigned long long)k.consumidas,
            k.subflujos, k.saltos, k.perdidas);
    gos_sonido_fijar(0);
    free(g.f);
}
#endif

/* ------------------------------------------------------------------------------------------------- la ISO: pistas reales ---- */
static int fst_buscar(const char* iso, const char* ruta, uint32_t* off, uint32_t* len) {
    FILE* f = fopen(iso, "rb");
    unsigned char h[8], *d;
    uint32_t fo, fs, n, i, fin[32];
    char pre[32][512];
    int prof = 0, ok = 0;

    if (!f) return 0;
    fseek(f, 0x424, SEEK_SET);
    if (fread(h, 1, 8, f) != 8) return fclose(f), 0;
    fo = (uint32_t)h[0] << 24 | h[1] << 16 | h[2] << 8 | h[3];
    fs = (uint32_t)h[4] << 24 | h[5] << 16 | h[6] << 8 | h[7];
    d = malloc(fs);
    fseek(f, fo, SEEK_SET);
    if (fread(d, 1, fs, f) != fs) return free(d), fclose(f), 0;
    fclose(f);
#define W(p) ((uint32_t)(p)[0] << 24 | (uint32_t)(p)[1] << 16 | (uint32_t)(p)[2] << 8 | (uint32_t)(p)[3])
    n = W(d + 8);
    fin[0] = n, pre[0][0] = 0;
    for (i = 1; i < n; i++) {
        uint32_t w0 = W(d + 12 * i), a = W(d + 12 * i + 4), b = W(d + 12 * i + 8);
        const char* nm = (const char*)d + n * 12 + (w0 & 0xFFFFFF);
        char full[400];
        while (prof > 0 && i >= fin[prof]) prof--;
        snprintf(full, sizeof full, "%s%s", pre[prof], nm);
        if (w0 >> 24) {
            if (prof < 31) {
                prof++;
                fin[prof] = b;
                snprintf(pre[prof], sizeof pre[prof], "%s/", full);
            }
        } else if (strcmp(full, ruta) == 0) {
            *off = a, *len = b, ok = 1;
            break;
        }
    }
#undef W
    free(d);
    return ok;
}

/* decodifica la pista entera con el lector de la ISO del módulo; CRC de todo y de los 1000 primeros bloques */
static void prueba_pista(const char* iso, const char* nombre, uint32_t crc_esp, uint32_t crc1000_esp, uint32_t muestras_esp) {
    char ruta[64];
    uint32_t off, len, crc = 0, crc1000 = 0;
    AuIso s;
    AdpEstado e;
    uint8_t blq[32];
    int16_t pcm[56];

    snprintf(ruta, sizeof ruta, "audio/bgm/%s.trk", nombre);
    if (!fst_buscar(iso, ruta, &off, &len)) {
        OK(0, "ISO %s: no encuentro %s", iso, ruta);
        return;
    }
    OK(mp(len) == muestras_esp, "%s: %u muestras, el oráculo dice %u", nombre, mp(len), muestras_esp);
    OK(au_iso_abrir(&s, iso) == 0, "%s: au_iso_abrir", nombre);
    adp_reiniciar(&e);
    for (uint32_t b = 0; b < len / 32; b++) {
        if (au_iso_leer(&s, off + 32 * b, 32, blq) != 0) {
            OK(0, "%s: lectura del bloque %u", nombre, b);
            break;
        }
        adp_bloque(&e, blq, pcm);
        crc = crc_pcm(crc, pcm, 28);
        if (b < 1000) crc1000 = crc_pcm(crc1000, pcm, 28);
    }
    au_iso_cerrar(&s);
    OK(crc == crc_esp && crc1000 == crc1000_esp, "%s: CRC %08X (oráculo %08X), 1000 bloques %08X (oráculo %08X)", nombre, crc, crc_esp, crc1000,
       crc1000_esp);
}

/* m002 entera por el render con el lector de la ISO del módulo: el tramo que suena = el CRC del oráculo */
static void prueba_render_iso(const char* iso) {
    uint32_t off, len, crc;
    AuIso s;
    Cap c;
    AuRender r;
    Uni u;
    int frames = 340;
    size_t s0;

    if (!fst_buscar(iso, "audio/bgm/m002.trk", &off, &len)) return;
    OK(au_iso_abrir(&s, iso) == 0, "render ISO: au_iso_abrir");
    memset(&c, 0, sizeof c);
    memset(&u, 0, sizeof u);
    u.medios = AI_MEDIOS_TICKS_48K, u.ai = 1;
    au_render_iniciar(&r, au_iso_leer, &s, cap_emitir, &c);
    for (int k = 0; k < frames; k++) {
        AuFoto f;
        if (k == 2) uni_e1(&u, tf(1) + 99, off, len), uni_parar(&u, tf(1) + 100);
        uni_foto(&u, tf(k), &f, 255, 0, 0);
        au_render_foto(&r, &f);
    }
    s0 = primer_no_cero(&c, 0);
    crc = s0 + mp(len) <= c.n ? crc_pcm(0, c.p + 2 * s0, mp(len)) : 0;
    /* m002 empieza con silencio digital: el primer no nulo no es el principio; se busca por el reloj */
    {
        size_t e = (size_t)((uint64_t)(tf(1) + 99 - T0) * 2 / AI_MEDIOS_TICKS_48K), best = 0;
        for (size_t d = 0; d < 5 && !best; d++) {
            if (e + d >= 2 && e + d - 2 + mp(len) <= c.n && crc_pcm(0, c.p + 2 * (e + d - 2), mp(len)) == 0x36BDDBA4u) best = 1;
        }
        OK(best, "render ISO: el tramo de m002 no da el CRC del oráculo (36BDDBA4; desde el primer no nulo %08X)", crc);
    }
    OK(r.errores == 0, "render ISO: %u errores de lectura", r.errores);
    au_iso_cerrar(&s);
    free(c.p);
}

static void escribir_disco(const char* ruta) {
    FILE* f = fopen(ruta, "wb");
    if (!f) {
        OK(0, "no puedo escribir %s", ruta);
        return;
    }
    fwrite(disco, 1, DISCO_TAM, f);
    fclose(f);
}

int main(int argc, char** argv) {
    const char* disco_f = "test_audio_disco.bin";

    crc_iniciar();
    prueba_vectores("barrido", adp_blq_barrido, sizeof adp_blq_barrido, adp_esp_barrido);
    prueba_vectores("saturacion", adp_blq_saturacion, sizeof adp_blq_saturacion, adp_esp_saturacion);
    prueba_vectores("silencio", adp_blq_silencio, sizeof adp_blq_silencio, adp_esp_silencio);
    disco_iniciar();
    escribir_disco(disco_f);
    prueba_basico();
    prueba_pausa();
    prueba_siguiente();
    prueba_vueltas();
    prueba_rampa();
    prueba_sin_hueco();
    prueba_apagado(disco_f);
    prueba_wav(disco_f);
#ifdef SCON4_AUDIO_SDL
    prueba_sdl(disco_f);
#endif
    if (argc > 1 && access(argv[1], R_OK) == 0) {
        prueba_pista(argv[1], "m000", 0x86BF8D44u, 0x98C2CAFBu, 12099584u);
        prueba_pista(argv[1], "m001", 0x627B374Au, 0xCF994A8Du, 13389824u);
        prueba_pista(argv[1], "m002", 0x36BDDBA4u, 0x5F905CABu, 258048u);
        prueba_pista(argv[1], "m021", 0xB6344DB5u, 0xFD64C605u, 15081472u);
        prueba_render_iso(argv[1]);
    } else {
        fprintf(stderr, "  (sin G4NJDA: se saltan las pistas reales)\n");
    }
    if (argc > 2 && access(argv[2], R_OK) == 0) prueba_pista(argv[2], "m001", 0xC667CBA1u, 0x37E401ACu, 7770112u);
    if (fallos) {
        fprintf(stderr, "test_audio: %d FALLOS\n", fallos);
        return 1;
    }
    printf("test_audio: todo bien\n");
    return 0;
}
