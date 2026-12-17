/* RKO (12/12/26 14:00) — T10.10 (F10, red local; ADR 009; buzón 20261212-1233/1238/1309): plat_relanzar en Windows
 * (contrato: port/include/plat/relanzar.h; en POSIX, port/src/core/relanzar_posix.c con execv).
 * Windows no tiene exec: _wexecv crea otro proceso y termina este, y quien esperaba al primero (la consola, el lanzador, red_dos_win.py) lo
 * ve salir enseguida con un código que no es el de la partida. Aquí, en cambio:
 * - el hijo es ESTE .exe (GetModuleFileNameW), con argv pasado de UTF-8 a UTF-16 y con las comillas de CommandLineToArgvW, y el entorno
 *   de este momento (_putenv_s de la UCRT también cambia el del sistema);
 * - se crea suspendido, entra en un job con KILL_ON_JOB_CLOSE (si matan al padre, muere el hijo) y solo hereda stdin/stdout/stderr
 *   (PROC_THREAD_ATTRIBUTE_HANDLE_LIST; los sockets ya no se heredan: WSA_FLAG_NO_HANDLE_INHERIT);
 * - el padre espera y termina con ExitProcess(código del hijo): desde fuera es un exec (la misma espera y los mismos 0/2/3/4/5).
 *   Se llama DENTRO de exit() (el último atexit de red_menu.c): por eso ExitProcess y nunca exit(). La ventana, D3D12 y el audio ya
 *   están cerrados; el padre se queda solo con la consola (y su memoria del juego, reservada pero sin usar);
 * - AllowSetForegroundWindow(ASFW_ANY): el padre recibió la última pulsación (la del menú), así que puede ceder el primer plano y la
 *   ventana del hijo sale delante y no detrás.
 * Si algo falla antes de crear el hijo, devuelve -1 con errno y dice el motivo de Windows por stderr. */
#include "plat/relanzar.h"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

#define LINEA_MAX 32767 /* el tope de CreateProcessW, con el 0 final */

typedef struct {
    wchar_t* p;
    size_t n, cap;
} Linea;

static int poner(Linea* l, wchar_t c) {
    if (l->n + 1 >= l->cap) return -1;
    l->p[l->n++] = c;
    l->p[l->n] = 0;
    return 0;
}

/* un argumento en UTF-8 a la línea, con las reglas de CommandLineToArgvW / la CRT. argv[0] (el nombre del programa) se lee con otra
 * regla: entre comillas no hay escapes, así que solo se rodea de comillas y no puede llevar «"». */
static int poner_arg(Linea* l, const char* a, int es_cero) {
    const int nw = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, a, -1, NULL, 0);
    if (nw <= 0) return errno = EINVAL, -1;
    wchar_t* w = malloc((size_t)nw * sizeof *w);
    if (!w) return errno = ENOMEM, -1;
    MultiByteToWideChar(CP_UTF8, 0, a, -1, w, nw);
    int r = 0;
    if (l->n > 0) r |= poner(l, L' ');
    const int comillas = w[0] == 0 || wcspbrk(w, L" \t\n\v\"") != NULL;
    if (es_cero) {
        if (wcschr(w, L'"')) return free(w), errno = EINVAL, -1;
        if (comillas) r |= poner(l, L'"');
        for (const wchar_t* c = w; *c; c++) r |= poner(l, *c);
        if (comillas) r |= poner(l, L'"');
    } else if (!comillas) {
        for (const wchar_t* c = w; *c; c++) r |= poner(l, *c);
    } else {
        r |= poner(l, L'"');
        for (const wchar_t* c = w;; c++) {
            size_t barras = 0;
            while (*c == L'\\') barras++, c++;
            if (*c == 0) { /* antes de la comilla final, las barras se doblan */
                for (size_t i = 0; i < 2 * barras; i++) r |= poner(l, L'\\');
                break;
            }
            if (*c == L'"') /* barras dobladas, y una más para la comilla */
                for (size_t i = 0; i < 2 * barras + 1; i++) r |= poner(l, L'\\');
            else
                for (size_t i = 0; i < barras; i++) r |= poner(l, L'\\');
            r |= poner(l, *c);
        }
        r |= poner(l, L'"');
    }
    free(w);
    return r ? (errno = E2BIG, -1) : 0;
}

static int errno_de(DWORD e) {
    switch (e) {
    case ERROR_FILE_NOT_FOUND:
    case ERROR_PATH_NOT_FOUND: return ENOENT;
    case ERROR_ACCESS_DENIED: return EACCES;
    case ERROR_NOT_ENOUGH_MEMORY:
    case ERROR_OUTOFMEMORY: return ENOMEM;
    case ERROR_FILENAME_EXCED_RANGE: return E2BIG;
    default: return EAGAIN;
    }
}

/* «scon4: <donde>: <mensaje del sistema> (n)» por stderr y errno; -1 */
static int fallo(const char* donde, DWORD e) {
    char m[200] = "error";
    wchar_t w[160];
    DWORD n = FormatMessageW(FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS, NULL, e, 0, w, 160, NULL);
    while (n > 0 && (w[n - 1] == L'\r' || w[n - 1] == L'\n' || w[n - 1] == L' ' || w[n - 1] == L'.')) w[--n] = 0;
    if (n > 0) WideCharToMultiByte(CP_UTF8, 0, w, -1, m, sizeof m, NULL, NULL);
    fprintf(stderr, "scon4: relanzar: %s: %s (%lu)\n", donde, m, (unsigned long)e);
    fflush(stderr);
    return errno = errno_de(e), -1;
}

int plat_relanzar(char* const argv[]) {
    if (!argv || !argv[0]) return errno = EINVAL, -1;

    /* este .exe (la ruta larga cabe: GetModuleFileNameW la da entera si el búfer alcanza) */
    wchar_t* exe = malloc(LINEA_MAX * sizeof *exe);
    Linea l = {malloc(LINEA_MAX * sizeof(wchar_t)), 0, LINEA_MAX};
    if (!exe || !l.p) return free(exe), free(l.p), errno = ENOMEM, -1;
    l.p[0] = 0;
    const DWORD ne = GetModuleFileNameW(NULL, exe, LINEA_MAX);
    if (ne == 0 || ne >= LINEA_MAX) {
        const int r = fallo("GetModuleFileNameW", ne == 0 ? GetLastError() : ERROR_FILENAME_EXCED_RANGE);
        return free(exe), free(l.p), r;
    }
    for (int i = 0; argv[i]; i++)
        if (poner_arg(&l, argv[i], i == 0) != 0) {
            const int e = errno;
            fprintf(stderr, "scon4: relanzar: el argumento %d no se puede pasar (%s)\n", i, strerror(e));
            return free(exe), free(l.p), errno = e, -1;
        }

    /* solo stdin/stdout/stderr, heredables y sin repetir (stdout y stderr pueden ser el mismo) */
    HANDLE std[3], lista[3];
    int nl = 0;
    const DWORD cual[3] = {STD_INPUT_HANDLE, STD_OUTPUT_HANDLE, STD_ERROR_HANDLE};
    for (int i = 0; i < 3; i++) {
        std[i] = GetStdHandle(cual[i]);
        if (std[i] == NULL || std[i] == INVALID_HANDLE_VALUE) continue;
        if (!SetHandleInformation(std[i], HANDLE_FLAG_INHERIT, HANDLE_FLAG_INHERIT)) continue;
        int ya = 0;
        for (int j = 0; j < nl; j++) ya |= lista[j] == std[i];
        if (!ya) lista[nl++] = std[i];
    }

    STARTUPINFOEXW si;
    memset(&si, 0, sizeof si);
    si.StartupInfo.cb = sizeof si;
    si.StartupInfo.dwFlags = STARTF_USESTDHANDLES;
    si.StartupInfo.hStdInput = std[0];
    si.StartupInfo.hStdOutput = std[1];
    si.StartupInfo.hStdError = std[2];
    SIZE_T tam = 0;
    LPPROC_THREAD_ATTRIBUTE_LIST atr = NULL;
    if (nl > 0) {
        InitializeProcThreadAttributeList(NULL, 1, 0, &tam);
        atr = malloc(tam);
        if (!atr || !InitializeProcThreadAttributeList(atr, 1, 0, &tam) ||
            !UpdateProcThreadAttribute(atr, 0, PROC_THREAD_ATTRIBUTE_HANDLE_LIST, lista, (SIZE_T)nl * sizeof(HANDLE), NULL, NULL)) {
            const int r = fallo("lista de handles", atr ? GetLastError() : ERROR_NOT_ENOUGH_MEMORY);
            return free(atr), free(exe), free(l.p), r;
        }
        si.lpAttributeList = atr;
    }

    /* si matan al padre, el hijo muere con él (un job dentro de otro vale desde Windows 8) */
    HANDLE job = CreateJobObjectW(NULL, NULL);
    if (job) {
        JOBOBJECT_EXTENDED_LIMIT_INFORMATION li;
        memset(&li, 0, sizeof li);
        li.BasicLimitInformation.LimitFlags = JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE;
        if (!SetInformationJobObject(job, JobObjectExtendedLimitInformation, &li, sizeof li)) CloseHandle(job), job = NULL;
    }

    AllowSetForegroundWindow(ASFW_ANY);
    fflush(stdout);
    fflush(stderr);
    PROCESS_INFORMATION pi;
    const BOOL bien = CreateProcessW(exe, l.p, NULL, NULL, nl > 0, EXTENDED_STARTUPINFO_PRESENT | CREATE_SUSPENDED | CREATE_UNICODE_ENVIRONMENT,
                                     NULL, NULL, &si.StartupInfo, &pi);
    const DWORD e = GetLastError();
    if (atr) DeleteProcThreadAttributeList(atr);
    free(atr), free(exe), free(l.p);
    if (!bien) {
        if (job) CloseHandle(job);
        return fallo("CreateProcessW", e);
    }
    if (job && !AssignProcessToJobObject(job, pi.hProcess)) {
        fprintf(stderr, "scon4: relanzar: sin job (%lu): si se mata este proceso, el hijo sigue\n", (unsigned long)GetLastError());
        CloseHandle(job), job = NULL;
    }
    ResumeThread(pi.hThread);
    CloseHandle(pi.hThread);

    /* desde aquí no se vuelve: esperar al hijo y terminar con su código (el job se cierra al salir; el hijo ya terminó) */
    DWORD codigo = 1;
    if (WaitForSingleObject(pi.hProcess, INFINITE) != WAIT_OBJECT_0 || !GetExitCodeProcess(pi.hProcess, &codigo)) codigo = 1;
    ExitProcess(codigo);
}
