/* RKO (10/12/26 13:56) — T9.17 (A): la E/S de la búsqueda de la ISO (IsoFs de iso_buscar.h): sceIo* en la Vita (los códigos de error crudos 0x8001xxxx, para decir
 * por qué no se lee uma0/imc0) y POSIX en el PC (el error es -errno). */
#include "iso_buscar.h"

#include <stdio.h>
#include <string.h>

#if defined(__vita__)
#include <psp2/io/dirent.h>
#include <psp2/io/fcntl.h>
#include <psp2/io/stat.h>

static int v_listar(void* ud, const char* dir, void (*cb)(void* c, const char* nombre, int es_dir), void* c) {
    SceIoDirent e;
    SceUID d = sceIoDopen(dir);
    (void)ud;
    if (d < 0) return d;
    if (cb) {
        memset(&e, 0, sizeof e);
        while (sceIoDread(d, &e) > 0) {
            if (strcmp(e.d_name, ".") != 0 && strcmp(e.d_name, "..") != 0) cb(c, e.d_name, SCE_S_ISDIR(e.d_stat.st_mode));
            memset(&e, 0, sizeof e);
        }
    }
    sceIoDclose(d);
    return 0;
}
static int v_abrir(void* ud, const char* ruta) {
    (void)ud;
    return sceIoOpen(ruta, SCE_O_RDONLY, 0);
}
static int64_t v_leer(void* ud, int fd, uint64_t off, void* buf, uint32_t n) {
    uint32_t hecho = 0;
    (void)ud;
    while (hecho < n) { /* sceIoPread puede devolver menos: hasta el final o un error */
        int r = sceIoPread(fd, (char*)buf + hecho, n - hecho, (SceOff)(off + hecho));
        if (r < 0) return hecho ? (int64_t)hecho : r;
        if (r == 0) break;
        hecho += (uint32_t)r;
    }
    return hecho;
}
static int64_t v_tam(void* ud, int fd) {
    SceIoStat st;
    int r;
    (void)ud;
    memset(&st, 0, sizeof st);
    r = sceIoGetstatByFd(fd, &st);
    return r < 0 ? r : (int64_t)st.st_size;
}
static void v_cerrar(void* ud, int fd) {
    (void)ud;
    sceIoClose(fd);
}
static int v_mkdir(void* ud, const char* ruta) {
    int r;
    (void)ud;
    r = sceIoMkdir(ruta, 0777);
    return r < 0 ? r : 0;
}
static int v_es_dir(void* ud, const char* ruta) {
    SceIoStat st;
    (void)ud;
    memset(&st, 0, sizeof st);
    return sceIoGetstat(ruta, &st) >= 0 && SCE_S_ISDIR(st.st_mode);
}
static int v_clase(int err) {
    switch ((unsigned)err) {
    case 0x80010002u: return ISO_E_NOEXISTE;                    /* ENOENT */
    case 0x80010001u: case 0x8001000Du: return ISO_E_PERMISO;   /* EPERM, EACCES */
    case 0x80010013u: case 0x80010006u: return ISO_E_NODISP;    /* ENODEV, ENXIO */
    default: return ISO_E_OTRO;
    }
}
static const IsoFs FS = {NULL, v_listar, v_abrir, v_leer, v_tam, v_cerrar, v_mkdir, v_es_dir, v_clase};
#else
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

static int p_listar(void* ud, const char* dir, void (*cb)(void* c, const char* nombre, int es_dir), void* c) {
    DIR* d = opendir(dir);
    struct dirent* e;
    (void)ud;
    if (d == NULL) return -errno;
    while (cb && (e = readdir(d)) != NULL) {
        char r[ISO_RUTA_MAX * 2];
        struct stat st;
        if (strcmp(e->d_name, ".") == 0 || strcmp(e->d_name, "..") == 0) continue;
        snprintf(r, sizeof r, "%s/%s", dir, e->d_name);
        cb(c, e->d_name, stat(r, &st) == 0 && S_ISDIR(st.st_mode));
    }
    closedir(d);
    return 0;
}
static int p_abrir(void* ud, const char* ruta) {
    int fd;
    (void)ud;
    fd = open(ruta, O_RDONLY);
    return fd < 0 ? -errno : fd;
}
static int64_t p_leer(void* ud, int fd, uint64_t off, void* buf, uint32_t n) {
    uint32_t hecho = 0;
    (void)ud;
    while (hecho < n) {
        ssize_t r = pread(fd, (char*)buf + hecho, n - hecho, (off_t)(off + hecho));
        if (r < 0) return hecho ? (int64_t)hecho : -errno;
        if (r == 0) break;
        hecho += (uint32_t)r;
    }
    return hecho;
}
static int64_t p_tam(void* ud, int fd) {
    struct stat st;
    (void)ud;
    return fstat(fd, &st) == 0 ? (int64_t)st.st_size : -errno;
}
static void p_cerrar(void* ud, int fd) {
    (void)ud;
    close(fd);
}
static int p_mkdir(void* ud, const char* ruta) {
    (void)ud;
    return mkdir(ruta, 0777) == 0 ? 0 : -errno;
}
static int p_es_dir(void* ud, const char* ruta) {
    struct stat st;
    (void)ud;
    return stat(ruta, &st) == 0 && S_ISDIR(st.st_mode);
}
static int p_clase(int err) {
    return err == -ENOENT || err == -ENOTDIR ? ISO_E_NOEXISTE : err == -EACCES || err == -EPERM ? ISO_E_PERMISO : err == -ENODEV || err == -ENXIO ? ISO_E_NODISP : ISO_E_OTRO;
}
static const IsoFs FS = {NULL, p_listar, p_abrir, p_leer, p_tam, p_cerrar, p_mkdir, p_es_dir, p_clase};
#endif

const IsoFs* iso_fs_sistema(void) { return &FS; }
