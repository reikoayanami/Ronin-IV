/* RKO (10/12/26 13:59) — T9.17 (A): la APP de la Vita, `scon4` (TITLEID SCON40000; ADR 008, T9.17). Esta entrega NO arranca el juego (T9.18): al arrancar mide
 * la memoria libre (con ATTRIBUTE2=12 en el param.sfo, «memoria ampliada»), crea ux0:data/scon4/{iso,registros} (con la lección del EACCES), busca la ISO de
 * SCON4 2.1.0 (iso_buscar.h: por el ID SG4JDA y el sha1 del DOL, en ux0:data/scon4/iso/ → los .iso sueltos de ux0:data/scon4/ → uma0 → imc0; o el modo de prueba si existe
 * ux0:data/scon4/pruebas/modo_prueba.txt), escribe el registro ux0:data/scon4/registros/app.txt y enseña la pantalla (app_pantalla.cpp) en el idioma del
 * sistema hasta que se pulsa START. No escribe nada fuera de iso/ (solo la crea) y registros/. */
/* RKO (10/12/26 16:21) — T9.18a (A): CON LA ISO ENCONTRADA (y fuera del modo de prueba) ARRANCA EL JUEGO (app_juego.c) desde ESA ruta; el montón de newlib a
 * 128 MiB y el POOL DE vitaGL FIJADO (vglInitWithCustomSizes: RAM 64 MiB, VRAM 88 (vglInitExtended dejaba 94 tras los búferes de pantalla), phycont 16, circular 16; antes vglInitExtended se quedaba 200 MiB
 * de RAM y todo el CDRAM y el phycont). Sin ISO, la pantalla de T9.17 como estaba. */
/* RKO (10/12/26 15:52) — T9.17 (orq): solo de la Vita, como banco.c (el análisis estático del PC, protoxtu, compila todo port/src/vita con gcc) */
#if defined(__vita__)
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#include <psp2/apputil.h>
#include <psp2/ctrl.h>
#include <psp2/io/fcntl.h>
#include <psp2/kernel/processmgr.h>
#include <psp2/kernel/sysmem.h>
#include <psp2/system_param.h>
#include <vitaGL.h>
#include <vitashark.h>

#include "app_juego.h"
#include "app_pantalla.h"
#include "imgui_impl_vgl.h" /* ivgl_st */
#include "iso_buscar.h"
#include "plataforma.h"

#ifndef SCON4_APP_VERSION
#define SCON4_APP_VERSION "?"
#endif
#ifndef SCON4_APP_TITLEID
#define SCON4_APP_TITLEID "?"
#endif
#ifndef SCON4_VITAGL_MD5
#define SCON4_VITAGL_MD5 "sin-md5"
#endif

#define MONTON_MIB 128u /* T9.18a (A): 64 → 128 (gxpaq/gxtex, el sonido y la tarjeta del juego vivo; quedan ≈ 226 MiB libres al arrancar) */
unsigned int _newlib_heap_size_user = MONTON_MIB * 1024u * 1024u; /* como el banco de T8.25 (el de los 120 MiB libres sin ATTRIBUTE2) */

/* la presentación de arranque de vitaGL fuera (como el banco: -Wl,--wrap=invoke_splashscreen) */
void __wrap_invoke_splashscreen(void);
void __wrap_invoke_splashscreen(void) {}

static const char BASE[] = "ux0:data/scon4";
static char g_reg[128 * 1024]; /* T9.18a (A): 48 → 128 KiB (una línea cada ~10 s) */
static unsigned g_reg_n;

static void R(const char* fmt, ...) {
    va_list ap;
    int n;
    if (g_reg_n >= sizeof g_reg - 1) return;
    va_start(ap, fmt);
    n = vsnprintf(g_reg + g_reg_n, sizeof g_reg - g_reg_n, fmt, ap);
    va_end(ap);
    if (n > 0) g_reg_n += (unsigned)n;
    if (g_reg_n > sizeof g_reg - 1) g_reg_n = sizeof g_reg - 1;
}

/* el registro entero a registros/app.txt (se reescribe cada vez: así lo que queda es lo último, aunque se cuelgue después) */
static int registro_volcar(void) {
    char ruta[128];
    SceUID fd;
    snprintf(ruta, sizeof ruta, "%s/registros/app.txt", BASE);
    fd = sceIoOpen(ruta, SCE_O_WRONLY | SCE_O_CREAT | SCE_O_TRUNC, 0666);
    if (fd < 0) return fd;
    sceIoWrite(fd, g_reg, (SceSize)g_reg_n);
    sceIoSyncByFd(fd, 0);
    sceIoClose(fd);
    return 0;
}

static double mib(int b) { return (double)b / 1048576.0; }

int main(void) {
    static IsoBusqueda b;
    static IsoSondeo so[2];
    int n_so;
    static char aviso[256], inf[16384], err[200];
    char raices[ISO_RAICES_MAX][ISO_RUTA_MAX];
    const char* pr[ISO_RAICES_MAX];
    SceKernelFreeMemorySizeInfo m0, m1;
    const IsoFs* fs = iso_fs_sistema();
    int lang = -1, enter = -1, forzado = -1, prueba, n, i, rc, r_iso, r_reg, r_base;
    uint64_t t0, t1;
    unsigned frames = 0;
    uint32_t antes, fpscr0;
    AppVista v;
    SceCtrlData pad;

    __asm__ volatile("vmrs %0, fpscr" : "=r"(fpscr0)); /* T9.18a (A): el FPSCR de serie (el del render y de gxcola, como el banco hilos=3) */

    /* 1. la memoria, lo primero (el montón de newlib ya está reservado) */
    memset(&m0, 0, sizeof m0);
    m0.size = sizeof m0;
    sceKernelGetFreeMemorySize(&m0);
    t0 = plat_us();
    /* 2. el idioma del sistema */
    {
        SceAppUtilInitParam ip;
        SceAppUtilBootParam bp;
        memset(&ip, 0, sizeof ip), memset(&bp, 0, sizeof bp);
        sceAppUtilInit(&ip, &bp);
        if (sceAppUtilSystemParamGetInt(SCE_SYSTEM_PARAM_ID_LANG, &lang) < 0) lang = -1;
        if (sceAppUtilSystemParamGetInt(SCE_SYSTEM_PARAM_ID_ENTER_BUTTON, &enter) < 0) enter = -1;
    }
    /* 3. las carpetas (ux0:data/scon4 puede ser del banco: mkdir da EACCES y se sigue) */
    r_base = iso_carpeta(fs, BASE);
    {
        char r[96];
        snprintf(r, sizeof r, "%s/iso", BASE);
        r_iso = iso_carpeta(fs, r);
        snprintf(r, sizeof r, "%s/registros", BASE);
        r_reg = iso_carpeta(fs, r);
    }
    if (r_base || r_iso || r_reg)
        snprintf(aviso, sizeof aviso, "mkdir: %s 0x%08X, iso 0x%08X, registros 0x%08X", BASE, (unsigned)r_base, (unsigned)r_iso, (unsigned)r_reg);
    /* 4. la búsqueda */
    prueba = iso_modo_prueba(fs, BASE, &forzado);
    n = iso_raices(BASE, prueba, raices);
    for (i = 0; i < n; i++) pr[i] = raices[i];
    b.prueba = prueba;
    t1 = plat_us();
    iso_buscar(fs, pr, n, NULL, &b);
    b.us = plat_us() - t1;
    /* RKO (10/12/26 14:09) — T9.17 (A), e2: uma0/imc0 SIEMPRE (solo informativo: no cambia el veredicto) */
    n_so = iso_sondear(fs, BASE, so);
    /* 5. el registro (antes de vitaGL: si algo se cuelga después, esto ya está) */
    R("app %s TITLEID %s versión %s (compilada %s %s), vitaGL md5 %s\n", "scon4", SCON4_APP_TITLEID, SCON4_APP_VERSION, __DATE__, __TIME__, SCON4_VITAGL_MD5);
    R("memoria al arrancar (sceKernelGetFreeMemorySize, con el montón de newlib de %u MiB ya reservado): libre de usuario %.1f MiB, cdram %.1f MiB, phycont %.1f MiB\n",
      MONTON_MIB, mib(m0.size_user), mib(m0.size_cdram), mib(m0.size_phycont));
    R("idioma: SCE_SYSTEM_PARAM_ID_LANG %d, forzado %d -> %s; botón de confirmar %d\n", lang, forzado, iso_idioma(lang, forzado) == ISO_ES ? "es" : "en", enter);
    R("carpetas: %s 0x%08X, iso 0x%08X, registros 0x%08X (0 = está)\n", BASE, (unsigned)r_base, (unsigned)r_iso, (unsigned)r_reg);
    R("modo de prueba: %s\n", prueba ? "SÍ (pruebas/modo_prueba.txt)" : "no");
    iso_informe(&b, inf, sizeof inf);
    R("%s", inf);
    R("sha1 esperado %s\n", ISO_SHA1_210);
    for (i = 0; i < n_so; i++) {
        char l[160];
        iso_sondeo_txt(ISO_ES, &so[i], l, sizeof l);
        R("sondeo %s: dispositivo 0x%08X, %sdata/scon4/iso 0x%08X -> %s\n", so[i].disp, (unsigned)so[i].err_disp, so[i].disp, (unsigned)so[i].err_dir, l);
    }
    t1 = plat_us();
    rc = registro_volcar();
    /* 6. vitaGL y la pantalla (RKO 10/12/26 14:25 — T9.17 (A), e3 (R8): con el tiempo de cada paso en el registro) */
    {
        const uint64_t tv = plat_us();
        /* T9.18a (A): el pool fijado (ver arriba); medido en el banco VV de T9.16b: RAM 63 MiB con 27 libres, VRAM 94 MiB con 82 libres */
        SceGxmMultisampleMode msaa = SCE_GXM_MULTISAMPLE_NONE;
        { /* RKO (11/12/26 11:25) — T9.19 (B): DIAGNÓSTICO pruebas/app_gpu_msaa.txt «2» o «4» → MSAA 2× / 4× (vitaGL: la pantalla y los FBO; para medirlo) */
            char r[96];
            int m = 0;
            FILE* f;
            snprintf(r, sizeof r, "%s/pruebas/app_gpu_msaa.txt", BASE);
            if ((f = fopen(r, "r")) != NULL) {
                if (fscanf(f, "%d", &m) == 1) msaa = m == 4 ? SCE_GXM_MULTISAMPLE_4X : m == 2 ? SCE_GXM_MULTISAMPLE_2X : SCE_GXM_MULTISAMPLE_NONE;
                fclose(f);
                R("DIAGNÓSTICO (B): pruebas/app_gpu_msaa.txt «%d» → MSAA %s\n", m, msaa == SCE_GXM_MULTISAMPLE_4X ? "4x" : msaa == SCE_GXM_MULTISAMPLE_2X ? "2x" : "no");
            }
        }
        { /* RKO (11/12/26 12:57) — T9.19 (B2): DIAGNÓSTICO pruebas/app_gpu_bufs.txt «P D V F» en KiB (0 = el de vitaGL: P 16384, D 128, V 2048, F 512): el
           * búfer de parámetros de GXM (si una escena no cabe, GXM la parte: guarda y recarga todos los tiles a mitad) y los anillos de órdenes (VDM),
           * de vértices y de fragmentos (si se llenan, la CPU del render espera a la GPU dentro de las llamadas de dibujo); al arrancar */
            char r[96];
            unsigned kb[4] = {0, 0, 0, 0};
            FILE* f;
            snprintf(r, sizeof r, "%s/pruebas/app_gpu_bufs.txt", BASE);
            if ((f = fopen(r, "r")) != NULL) {
                const int n = fscanf(f, "%u %u %u %u", &kb[0], &kb[1], &kb[2], &kb[3]);
                fclose(f);
                if (kb[0]) vglSetParamBufferSize(kb[0] * 1024u);
                if (kb[1]) vglSetVDMBufferSize(kb[1] * 1024u);
                if (kb[2]) vglSetVertexBufferSize(kb[2] * 1024u);
                if (kb[3]) vglSetFragmentBufferSize(kb[3] * 1024u);
                R("DIAGNÓSTICO (B): pruebas/app_gpu_bufs.txt (%d leídos) → parámetros %u, VDM %u, vértices %u, fragmentos %u KiB (0 = el de vitaGL)\n", n, kb[0], kb[1],
                  kb[2], kb[3]);
            }
        }
        { /* RKO (11/12/26 14:03) — T9.19 (B2): DIAGNÓSTICO pruebas/app_gpu_cache.txt (al arrancar) → vglUseCachedMem(GL_TRUE): los pools de vitaGL en memoria CON
           * caché. La v7 (480, fases): copiar ≈ 1,3 MiB de vértices, matrices e índices a la memoria de vitaGL cuesta ≈ 11 ms de CPU del render por frame
           * (con un glBufferData por lote o con uno por frame, lo mismo): ≈ 120 MB/s, lo de escribir en memoria SIN caché. vitaGL no limpia la caché
           * (su libvitaGL.a no llama a sceKernelDcache*): si la GPU leyera datos viejos se verían vértices o colores rotos → mirar la foto */
            char r[96];
            FILE* f;
            snprintf(r, sizeof r, "%s/pruebas/app_gpu_cache.txt", BASE);
            if ((f = fopen(r, "r")) != NULL) {
                fclose(f);
                vglUseCachedMem(GL_TRUE);
                R("DIAGNÓSTICO (B): pruebas/app_gpu_cache.txt → vglUseCachedMem(GL_TRUE) (pools de vitaGL con caché)\n");
            }
        }
        vglSetCircularPoolSize(16u * 1024u * 1024u);
        vglInitWithCustomSizes(0, 960, 544, 64 * 1024 * 1024, 88 * 1024 * 1024, 16 * 1024 * 1024, 0, msaa); /* T9.19 (B): msaa */
        R("tiempos: 1.er volcado del registro %.1f ms; vglInitWithCustomSizes %.1f ms; ", (double)(tv - t1) / 1000.0, (double)(plat_us() - tv) / 1000.0);
    }
    t1 = plat_us();
    vglSetupRuntimeShaderCompiler(SHARK_OPT_DEFAULT, 0, 0, 0);
    vglWaitVblankStart(GL_TRUE);
    R("compilador + vblank %.1f ms\n", (double)(plat_us() - t1) / 1000.0);
    memset(&m1, 0, sizeof m1);
    m1.size = sizeof m1;
    sceKernelGetFreeMemorySize(&m1);
    R("tras vitaGL: libre de usuario %.1f MiB, cdram %.1f, phycont %.1f; pools de vitaGL libres/total KiB: RAM %u/%u VRAM %u/%u SLOW %u/%u\n", mib(m1.size_user),
      mib(m1.size_cdram), mib(m1.size_phycont), (unsigned)(vglMemFree(VGL_MEM_RAM) / 1024u), (unsigned)(vglMemTotal(VGL_MEM_RAM) / 1024u),
      (unsigned)(vglMemFree(VGL_MEM_VRAM) / 1024u), (unsigned)(vglMemTotal(VGL_MEM_VRAM) / 1024u), (unsigned)(vglMemFree(VGL_MEM_SLOW) / 1024u),
      (unsigned)(vglMemTotal(VGL_MEM_SLOW) / 1024u));
    t1 = plat_us();
    if (app_pantalla_iniciar(SCON4_VITAGL_MD5, err, sizeof err) != 0) {
        R("ImGui: FALLA %s\n", err);
        registro_volcar();
        plat_salir(1);
    }
    R("ImGui listo en %.1f ms (programa %s en %.1f ms); %.1f ms desde main\n", (double)(plat_us() - t1) / 1000.0, ivgl_st.compilado ? "compilado" : "otro",
      (double)ivgl_st.us_programa / 1000.0, (double)(plat_us() - t0) / 1000.0);
    if (rc != 0) R("(el 1.er volcado del registro falló: 0x%08X)\n", (unsigned)rc);
    registro_volcar();
    /* T9.18a (A): la ISO buena (y no el modo de prueba, cuyas ISO son sintéticas): el juego, desde ESA ruta (no vuelve) */
    if (!prueba && b.veredicto == ISO_V_ENCONTRADA && b.elegida >= 0) {
        AppRegistro ar;
        ar.buf = g_reg, ar.cap = (unsigned)sizeof g_reg, ar.n = &g_reg_n, ar.volcar = registro_volcar;
        R("juego: arranco %s\n", b.cand[b.elegida].ruta);
        registro_volcar();
        app_juego_arrancar(b.cand[b.elegida].ruta, &ar, t0, fpscr0);
    }
    memset(&v, 0, sizeof v);
    v.idioma = iso_idioma(lang, forzado);
    v.b = &b;
    v.libre_mib = mib(m0.size_user), v.cdram_mib = mib(m0.size_cdram), v.phycont_mib = mib(m0.size_phycont);
    v.monton_mib = MONTON_MIB;
    v.aviso = aviso;
    v.version = "v" SCON4_APP_VERSION;
    v.sondeo = so, v.n_sondeo = n_so;
    /* 7. el bucle: START (pulsado después de arrancar) sale */
    sceCtrlSetSamplingMode(SCE_CTRL_MODE_DIGITAL);
    memset(&pad, 0, sizeof pad);
    sceCtrlPeekBufferPositive(0, &pad, 1);
    antes = pad.buttons;
    for (;;) {
        memset(&pad, 0, sizeof pad);
        sceCtrlPeekBufferPositive(0, &pad, 1);
        if ((pad.buttons & SCE_CTRL_START) && !(antes & SCE_CTRL_START)) break;
        antes = pad.buttons;
        app_pantalla_frame(&v);
        vglSwapBuffers(GL_FALSE);
        frames++;
    }
    R("salida: START tras %u frames (%.1f s desde main)\n", frames, (double)(plat_us() - t0) / 1e6);
    registro_volcar();
    plat_salir(0);
    return 0;
}
#endif /* __vita__ */
