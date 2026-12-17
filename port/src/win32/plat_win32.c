/* RKO (11/12/26 18:41) — T10.1 (F10, ADR 009): lo de POSIX que el port usa y Windows no tiene, detrás de las cabeceras de port/src/win32/compat
 * (sys/mman.h, unistd.h, stdlib.h, signal.h, execinfo.h). Solo se compila en WIN32 (port/src/win32/CMakeLists.txt), en scon4_guest, que
 * enlazan todos los binarios del port. Nada de esto toca el estado de la simulación: ficheros, memoria del host, señales y diagnóstico. */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#include <errno.h>
#include <fcntl.h>
#include <io.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>
#include <execinfo.h>

/* ---- ficheros ---- */

/* pread: ReadFile con el desplazamiento en OVERLAPPED. EOF (ERROR_HANDLE_EOF) = 0 bytes, como POSIX. Lee en trozos de < 4 GiB (DWORD). */
ssize_t pread(int fd, void* buf, size_t n, off_t off) {
    HANDLE h = (HANDLE)_get_osfhandle(fd);
    size_t hecho = 0;
    if (h == INVALID_HANDLE_VALUE) return errno = EBADF, -1;
    if (off < 0) return errno = EINVAL, -1;
    while (hecho < n) {
        OVERLAPPED o;
        DWORD quiere = (DWORD)((n - hecho) > 0x40000000u ? 0x40000000u : (n - hecho)), leidos = 0;
        unsigned long long pos = (unsigned long long)off + hecho;
        memset(&o, 0, sizeof o);
        o.Offset = (DWORD)pos;
        o.OffsetHigh = (DWORD)(pos >> 32);
        if (!ReadFile(h, (char*)buf + hecho, quiere, &leidos, &o)) {
            if (GetLastError() == ERROR_HANDLE_EOF) break;
            if (hecho) break;
            return errno = EIO, -1;
        }
        if (leidos == 0) break;
        hecho += leidos;
    }
    return (ssize_t)hecho;
}

/* realpath: _fullpath (absoluta, sin «.» ni «..») y, como POSIX, NULL + ENOENT si no existe. RKO (11/12/26 19:23) — T10.2: con «/» en vez
 * de «\\» («C:/x/y»), que Windows acepta igual: el port parte y une rutas por «/» (fpk_dump.c, video_herr.c). */
char* realpath(const char* ruta, char* resuelta) {
    char tmp[_MAX_PATH];
    char* r;
    if (ruta == NULL) return errno = EINVAL, NULL;
    if (_fullpath(tmp, ruta, sizeof tmp) == NULL) return errno = ENAMETOOLONG, NULL;
    if (GetFileAttributesA(tmp) == INVALID_FILE_ATTRIBUTES) return errno = ENOENT, NULL;
    for (r = tmp; *r; r++)
        if (*r == '\\') *r = '/';
    if (resuelta) return strcpy(resuelta, tmp); /* POSIX: el búfer del que llama tiene PATH_MAX (260 en MinGW = _MAX_PATH) */
    r = (char*)malloc(strlen(tmp) + 1);
    if (r == NULL) return errno = ENOMEM, NULL;
    return strcpy(r, tmp);
}

/* rename de POSIX: sustituye el destino si existe (MoveFileEx con MOVEFILE_REPLACE_EXISTING); compat/stdio.h lo pone en lugar del de la UCRT */
#undef rename
int scon4_rename(const char* de, const char* a) {
    if (de == NULL || a == NULL) return errno = EINVAL, -1;
    if (MoveFileExA(de, a, MOVEFILE_REPLACE_EXISTING | MOVEFILE_COPY_ALLOWED)) return 0;
    switch (GetLastError()) {
    case ERROR_FILE_NOT_FOUND:
    case ERROR_PATH_NOT_FOUND: errno = ENOENT; break;
    case ERROR_ACCESS_DENIED: errno = EACCES; break;
    default: errno = EIO; break;
    }
    return -1;
}

/* RKO (11/12/26 19:12) — T10.2: getdelim/getline de POSIX (búfer de malloc que crece; -1 en EOF sin nada leído) */
ssize_t getdelim(char** linea, size_t* cap, int delim, FILE* f) {
    size_t n = 0;
    int c;
    if (linea == NULL || cap == NULL || f == NULL) return errno = EINVAL, -1;
    if (*linea == NULL || *cap == 0) {
        char* p = (char*)realloc(*linea, 128);
        if (p == NULL) return errno = ENOMEM, -1;
        *linea = p;
        *cap = 128;
    }
    while ((c = getc(f)) != EOF) {
        if (n + 2 > *cap) {
            char* p = (char*)realloc(*linea, *cap * 2);
            if (p == NULL) return errno = ENOMEM, -1;
            *linea = p;
            *cap *= 2;
        }
        (*linea)[n++] = (char)c;
        if (c == delim) break;
    }
    (*linea)[n] = '\0';
    return n ? (ssize_t)n : -1;
}

ssize_t getline(char** linea, size_t* cap, FILE* f) { return getdelim(linea, cap, '\n', f); }

/* freopen: «/dev/null» es «NUL» en Windows */
#undef freopen
FILE* scon4_freopen(const char* ruta, const char* modo, FILE* f) {
    return freopen(ruta && strcmp(ruta, "/dev/null") == 0 ? "NUL" : ruta, modo, f);
}

/* ---- memoria del host ---- */

static DWORD prot_win(int prot) {
    if (prot & PROT_EXEC) return (prot & PROT_WRITE) ? PAGE_EXECUTE_READWRITE : PAGE_EXECUTE_READ;
    if (prot & PROT_WRITE) return PAGE_READWRITE;
    if (prot & PROT_READ) return PAGE_READONLY;
    return PAGE_NOACCESS;
}

/* mmap: solo anónimo y sin dirección fija (las pilas del host de coro_create_host). Reservada y comprometida de una vez. */
void* mmap(void* addr, size_t len, int prot, int flags, int fd, off_t off) {
    void* p;
    (void)off;
    if (!(flags & MAP_ANONYMOUS) || fd != -1 || (flags & MAP_FIXED) || addr != NULL) return errno = ENOSYS, MAP_FAILED;
    p = VirtualAlloc(NULL, len, MEM_RESERVE | MEM_COMMIT, prot_win(prot));
    return p ? p : (errno = ENOMEM, MAP_FAILED);
}

int munmap(void* addr, size_t len) {
    (void)len; /* VirtualFree con MEM_RELEASE libera la reserva entera: el port siempre libera lo que mapeó, entero */
    return VirtualFree(addr, 0, MEM_RELEASE) ? 0 : (errno = EINVAL, -1);
}

int mprotect(void* addr, size_t len, int prot) {
    DWORD antes;
    return VirtualProtect(addr, len, prot_win(prot), &antes) ? 0 : (errno = EACCES, -1);
}

/* ---- señales ---- */

/* La UCRT vuelve a SIG_DFL antes de llamar al manejador: el trampolín lo reinstala (sin SA_RESETHAND) y llama al del port. */
#define NSIG_PORT 32
static void (*manejadores[NSIG_PORT])(int);
static int banderas[NSIG_PORT];

static void trampolin_senal(int sig) {
    void (*m)(int) = (sig >= 0 && sig < NSIG_PORT) ? manejadores[sig] : NULL;
    if (m == NULL) return;
    if (!(banderas[sig] & SA_RESETHAND)) signal(sig, trampolin_senal);
    else manejadores[sig] = NULL;
    m(sig);
}

/* RKO (11/12/26 18:44) — T10.1: las excepciones de la CPU (acceso inválido, instrucción ilegal, división entera por cero…) por un manejador
 * VECTORIZADO, no por signal(): la SIGSEGV de la UCRT/MinGW sale del filtro de nivel superior, que está en el marco de RtlUserThreadStart
 * (la pila real del hilo); desde la pila de una corrutina la cadena de marcos acaba en coro_trampoline y la excepción mataba el proceso
 * sin pasar por el manejador (test_coro lo vio). El VEH corre antes de recorrer los marcos, en la pila que falla (debajo de lo que dejó el
 * núcleo), y llama al manejador del port; si este sale con siglongjmp, el longjmp de MinGW desenrolla por ntdll hasta el setjmp; si vuelve,
 * la instrucción se repite, como en POSIX. Solo con un manejador del port puesto; si no, la excepción sigue su camino. Sin el desbordamiento
 * de pila (no queda pila para el manejador). */
static int senal_de(DWORD codigo) {
    switch (codigo) {
    case EXCEPTION_ACCESS_VIOLATION: return SIGSEGV;
    case EXCEPTION_IN_PAGE_ERROR:
    case EXCEPTION_DATATYPE_MISALIGNMENT: return SIGBUS;
    case EXCEPTION_ILLEGAL_INSTRUCTION:
    case EXCEPTION_PRIV_INSTRUCTION: return SIGILL;
    case EXCEPTION_INT_DIVIDE_BY_ZERO:
    case EXCEPTION_INT_OVERFLOW:
    case EXCEPTION_FLT_DIVIDE_BY_ZERO:
    case EXCEPTION_FLT_INVALID_OPERATION:
    case EXCEPTION_FLT_OVERFLOW:
    case EXCEPTION_FLT_UNDERFLOW:
    case EXCEPTION_FLT_INEXACT_RESULT:
    case EXCEPTION_FLT_DENORMAL_OPERAND:
    case EXCEPTION_FLT_STACK_CHECK: return SIGFPE;
    default: return 0;
    }
}

/* RKO (11/12/26 21:59) — T10.5 (F10): el VEH corre ANTES que los __try/__except de cualquier módulo: con la ventana, Dawn (webgpu_dawn.dll,
 * MSVC) provoca y captura él mismo un acceso inválido al pedir el dispositivo, y el VEH se lo daba al manejador del port, que abortaba
 * (rc 3). Solo se atienden las excepciones del propio .exe (el juego, el port, las corrutinas) y de su runtime (UCRT, libgcc, winpthread,
 * libstdc++: un memcpy del juego con un puntero malo falla dentro de la UCRT); las de otra DLL (Dawn, drivers de la GPU, SDL…) siguen por
 * su SEH, y si nadie la captura llega a la UCRT como siempre. Los módulos se fijan al poner el VEH (todos se cargan antes de main). */
static HMODULE g_mod_propios[5];

static void fijar_modulos_propios(void) {
    static const wchar_t* const nombres[] = {L"ucrtbase.dll", L"libgcc_s_seh-1.dll", L"libwinpthread-1.dll", L"libstdc++-6.dll"};
    g_mod_propios[0] = GetModuleHandleW(NULL);
    for (int i = 0; i < 4; i++) g_mod_propios[i + 1] = GetModuleHandleW(nombres[i]);
}

static int excepcion_propia(const void* dir) {
    HMODULE m = NULL;
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, (LPCWSTR)dir, &m))
        return 1; /* fuera de cualquier módulo (pila, memoria del juego, un salto a basura): del port */
    for (int i = 0; i < 5; i++)
        if (g_mod_propios[i] != NULL && m == g_mod_propios[i]) return 1;
    return 0;
}

static LONG CALLBACK veh_senales(EXCEPTION_POINTERS* ep) {
    int sig = senal_de(ep->ExceptionRecord->ExceptionCode);
    void (*m)(int) = sig ? manejadores[sig] : NULL;
    if (m == NULL) return EXCEPTION_CONTINUE_SEARCH;
    if (!excepcion_propia(ep->ExceptionRecord->ExceptionAddress)) return EXCEPTION_CONTINUE_SEARCH;
    if (banderas[sig] & SA_RESETHAND) manejadores[sig] = NULL;
    m(sig);
    return EXCEPTION_CONTINUE_EXECUTION;
}

static int es_de_cpu(int sig) { return sig == SIGSEGV || sig == SIGBUS || sig == SIGILL || sig == SIGFPE; }

int sigaction(int sig, const struct sigaction* nueva, struct sigaction* vieja) {
    static PVOID veh;
    if (sig < 0 || sig >= NSIG_PORT) return errno = EINVAL, -1;
    if (vieja) {
        memset(vieja, 0, sizeof *vieja);
        vieja->sa_handler = manejadores[sig] ? manejadores[sig] : SIG_DFL;
        vieja->sa_flags = banderas[sig];
    }
    if (nueva) {
        void (*h)(int) = nueva->sa_handler;
        int especial = (h == SIG_DFL || h == SIG_IGN);
        if (es_de_cpu(sig)) {
            if (!veh) {
                fijar_modulos_propios();
                veh = AddVectoredExceptionHandler(1, veh_senales);
            }
            if (!veh) return errno = ENOMEM, -1;
        }
        /* signal() de la UCRT para raise()/abort()/Ctrl-C; SIGBUS no existe en la UCRT (solo llega por el VEH) */
        if (sig != SIGBUS && signal(sig, especial ? h : trampolin_senal) == SIG_ERR) return errno = EINVAL, -1;
        manejadores[sig] = especial ? NULL : h;
        banderas[sig] = nueva->sa_flags;
    }
    return 0;
}

/* ---- diagnóstico ---- */

int backtrace(void** buffer, int size) {
    if (size <= 0) return 0;
    return (int)RtlCaptureStackBackTrace(1, (DWORD)(size > 62 ? 62 : size), buffer, NULL); /* 1: sin este marco */
}

void backtrace_symbols_fd(void* const* buffer, int size, int fd) {
    for (int i = 0; i < size; i++) {
        HMODULE m = NULL;
        char nombre[MAX_PATH] = "?", linea[MAX_PATH + 64];
        const char* corto;
        int n;
        if (GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, (LPCSTR)buffer[i], &m))
            GetModuleFileNameA(m, nombre, sizeof nombre);
        corto = strrchr(nombre, '\\');
        corto = corto ? corto + 1 : nombre;
        n = snprintf(linea, sizeof linea, "%s(+0x%llx) [%p]\n", corto,
                     (unsigned long long)((const char*)buffer[i] - (const char*)m), buffer[i]);
        if (n > 0) _write(fd, linea, (unsigned)(n < (int)sizeof linea ? n : (int)sizeof linea - 1));
    }
}

/* ---- procesos (solo las pruebas) ---- */

/* RKO (11/12/26 19:12) — T10.2: setrlimit(RLIMIT_AS) con un objeto job sobre este proceso (límite de memoria comprometida). */
#include <sys/resource.h>
#include <sys/wait.h>

int setrlimit(int recurso, const struct rlimit* rl) {
    JOBOBJECT_EXTENDED_LIMIT_INFORMATION li;
    HANDLE job;
    if (recurso != RLIMIT_AS || rl == NULL) return errno = EINVAL, -1;
    if (rl->rlim_cur == RLIM_INFINITY) return 0;
    job = CreateJobObjectA(NULL, NULL);
    if (job == NULL) return errno = EPERM, -1;
    memset(&li, 0, sizeof li);
    li.BasicLimitInformation.LimitFlags = JOB_OBJECT_LIMIT_PROCESS_MEMORY;
    li.ProcessMemoryLimit = (SIZE_T)rl->rlim_cur;
    if (!SetInformationJobObject(job, JobObjectExtendedLimitInformation, &li, sizeof li) ||
        !AssignProcessToJobObject(job, GetCurrentProcess()))
        return errno = EPERM, -1;
    return 0; /* el job se queda abierto: vive lo que el proceso */
}

int getrlimit(int recurso, struct rlimit* rl) {
    if (recurso != RLIMIT_AS || rl == NULL) return errno = EINVAL, -1;
    rl->rlim_cur = rl->rlim_max = RLIM_INFINITY;
    return 0;
}

/* RKO (11/12/26 19:12) — T10.2: fork POR REPETICIÓN, para las pruebas que meten en un hijo lo que aborta o lo que «cierra la app» a
 * medias. Windows no copia procesos: el k-ésimo fork lanza el mismo programa con la misma línea de órdenes y SCON4_FORK=«k:e1,e2,…»
 * (los estados que dieron los hijos anteriores). El hijo repite el programa desde el principio con la salida estándar y la de error a NUL;
 * en cada fork j < k no lanza nada y su waitpid devuelve ej (así las decisiones que dependen de un hijo salen igual), y en el fork k
 * devuelve 0 con la salida restaurada: desde ahí es el hijo. Vale si el camino del padre hasta el fork k es determinista y lo que hace
 * fuera del proceso (ficheros) se puede repetir; un hijo no puede volver a hacer fork. El estado, como Linux (sys/wait.h): las excepciones
 * de la CPU y el abort de la UCRT (fastfail 0xC0000409) salen como señal. */
#define FORK_MAX 4096
static int fork_n;                /* forks hechos por este proceso */
static int fork_obj;              /* en un hijo que aún repite: el fork que le toca (≥ 1) */
static int fork_estado[FORK_MAX]; /* estado de cada hijo (el padre lo anota en waitpid; el hijo que repite lo trae de SCON4_FORK) */
static HANDLE fork_h[FORK_MAX];
static int fork_salida[2] = {-1, -1};
#define FORK_FALSO 0x40000000 /* pid de un hijo que no se lanza (en la repetición): FORK_FALSO + j */

static void __attribute__((constructor)) fork_arranque(void) {
    const char* v = getenv("SCON4_FORK");
    char* e;
    int j = 1, nul;
    if (v == NULL || *v == '\0') return;
    fork_obj = (int)strtol(v, &e, 10);
    if (fork_obj < 1 || fork_obj > FORK_MAX || *e != ':') {
        fork_obj = 0;
        return;
    }
    for (v = e + 1; *v && j < fork_obj; j++) {
        fork_estado[j] = (int)strtol(v, &e, 10);
        v = (*e == ',') ? e + 1 : e;
    }
    fflush(stdout);
    fflush(stderr);
    nul = _open("NUL", _O_WRONLY);
    if (nul >= 0) {
        fork_salida[0] = _dup(1);
        fork_salida[1] = _dup(2);
        _dup2(nul, 1);
        _dup2(nul, 2);
        _close(nul);
    }
}

static int estado_de(DWORD codigo) {
    if (codigo < 0xC0000000u) return (int)(codigo & 0xffu) << 8;
    switch (codigo) {
    case 0xC0000409u: /* STATUS_STACK_BUFFER_OVERRUN: __fastfail, el abort() de la UCRT */
    case 0x40000015u: return SIGABRT;
    default: {
        int s = senal_de(codigo);
        return s ? s : (codigo == 0xC00000FDu ? SIGSEGV : 9); /* desbordamiento de pila; lo demás, como SIGKILL */
    }
    }
}

int fork(void) {
    int n = ++fork_n;
    wchar_t exe[MAX_PATH], *orden;
    char var[32 + 12 * 64], *p;
    STARTUPINFOW si;
    PROCESS_INFORMATION pi;
    BOOL bien;
    if (n >= FORK_MAX) return errno = EAGAIN, -1;
    if (fork_obj) {
        if (n < fork_obj) return FORK_FALSO + n;
        fflush(stdout);
        fflush(stderr);
        if (fork_salida[0] >= 0) {
            _dup2(fork_salida[0], 1);
            _dup2(fork_salida[1], 2);
        }
        fork_obj = 0;
        _putenv_s("SCON4_FORK", "");
        return 0;
    }
    p = var + snprintf(var, sizeof var, "%d:", n);
    for (int j = 1; j < n && p < var + sizeof var - 13; j++) p += snprintf(p, 13, j > 1 ? ",%d" : "%d", fork_estado[j]);
    if (GetModuleFileNameW(NULL, exe, MAX_PATH) == 0) return errno = EAGAIN, -1;
    orden = _wcsdup(GetCommandLineW());
    if (orden == NULL) return errno = ENOMEM, -1;
    memset(&si, 0, sizeof si);
    si.cb = sizeof si;
    fflush(NULL);
    _putenv_s("SCON4_FORK", var);
    bien = CreateProcessW(exe, orden, NULL, NULL, TRUE, 0, NULL, NULL, &si, &pi);
    _putenv_s("SCON4_FORK", "");
    free(orden);
    if (!bien) return errno = EAGAIN, -1;
    CloseHandle(pi.hThread);
    fork_h[n] = pi.hProcess;
    return (int)pi.dwProcessId;
}

pid_t waitpid(pid_t pid, int* estado, int opciones) {
    if (pid > FORK_FALSO && pid < FORK_FALSO + FORK_MAX) {
        if (estado) *estado = fork_estado[pid - FORK_FALSO];
        return pid;
    }
    for (int j = 1; j <= fork_n && j < FORK_MAX; j++) {
        DWORD codigo;
        if (fork_h[j] == NULL || GetProcessId(fork_h[j]) != (DWORD)pid) continue;
        if (WaitForSingleObject(fork_h[j], (opciones & WNOHANG) ? 0 : INFINITE) != WAIT_OBJECT_0) return 0;
        GetExitCodeProcess(fork_h[j], &codigo);
        CloseHandle(fork_h[j]);
        fork_h[j] = NULL;
        fork_estado[j] = estado_de(codigo);
        if (estado) *estado = fork_estado[j];
        return pid;
    }
    return errno = ECHILD, -1;
}
