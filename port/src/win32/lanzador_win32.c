/* RKO (17/12/26 10:08) — T10.13a (F10, ADR 009; buzón 20261217-0955 y 1003): ronin-iv.exe, el lanzador del paquete de Windows. Hace lo de
 * tools/deck/ronin-iv.sh en la Steam Deck: arranca ronin-iv-core.exe con la ventana, el mando y la ISO del usuario, sin consola, y deja un registro
 * por partida. RKO (17/12/26 18:53) — Rōnin IV (buzón 1846/1847): los nombres y los títulos que ve el jugador; la ISO sigue siendo SCON4
 * 2.1.0 (SG4JDA) y los datos siguen en %APPDATA%\scon4 (U1). Programa de subsistema GUI, todo con las llamadas «W» (no lleva el manifiesto UTF-8 de scon4-core: no lo necesita).
 *   ronin-iv.exe [ISO] [más opciones de scon4-core]
 * LA ISO, en este orden, reconocida por el ID del disco (los 6 primeros bytes: SG4JDA = SCON4 2.1.0; G4NJDA = Naruto GNT4), no por el nombre:
 *   1. el primer argumento que no empiece por «-», o SCON4_ISO (ahí también vale G4NJDA)
 *   2. <carpeta de ronin-iv.exe>\iso\     3. %APPDATA%\scon4\iso\   (cualquier *.iso o *.gcm; primero una SG4JDA de las dos, si no, una G4NJDA)
 * Si no hay ninguna, una ventana en español e inglés con esas carpetas y se abre iso\ en el Explorador.
 * ANTES DE ARRANCAR comprueba lo que, si falta, daría un error de Windows poco claro:
 *   - el runtime de VC++ que pide webgpu_dawn.dll (MSVCP140, MSVCP140_ATOMIC_WAIT, VCRUNTIME140, VCRUNTIME140_1). No va en el paquete
 *     (decisión del usuario U1, 17/12/26): si falta, se explica qué instalar y se ofrece abrir la página de Microsoft;
 *   - Vulkan (vulkan-1.dll): el port dibuja con Vulkan por defecto, y dxil.dll/dxcompiler.dll (D3D12) no van en el paquete (U3). Si falta, se
 *     dice y no se arranca (salvo que SCON4_AURORA_BACKEND venga puesta: quien la pone sabe lo que hace).
 * Pone (si no vienen ya puestas): SCON4_UNIMPL=tolerant y SCON4_UNIMPL_MAX_CALLS (como tools/jugar.sh), SCON4_VENTANA_DIR=<carpeta>\datos
 * (las cachés de aurora y de los sombreadores) y, con GRABAR=1 (por defecto; GRABAR=0 lo quita), SCON4_PAD_RECORD y SCON4_PAD_LOG en
 * <carpeta>\registros\AAAAMMDD-HHMMSS.{grabacion,frames}: lo pulsado (se reproduce con SCON4_PAD_REPLAY) y el registro por frame, para
 * repetir un fallo o una desincronía (petición de Linux, buzón 1003). Lo que escribe el port va a <carpeta>\registros\AAAAMMDD-HHMMSS.log.
 * ronin-iv-core.exe arranca sin ventana de consola (CREATE_NO_WINDOW), en un trabajo que lo cierra si el lanzador muere, y el lanzador espera:
 * plat_relanzar (la red, T10.10) hereda el .log y la espera sigue hasta el final. Si el port acaba con un error, una ventana dice dónde está
 * el .log. Sale con el código del port. */
#ifndef UNICODE
#define UNICODE
#endif
#ifndef _UNICODE
#define _UNICODE
#endif
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <shellapi.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <wchar.h>

#define RUTA 1024
#define LINEA 32767 /* el tope de CreateProcessW */

static wchar_t dir[RUTA];    /* la carpeta de ronin-iv.exe, sin «\» final */
static wchar_t reg[RUTA];    /* el .log de esta partida */
static HANDLE hlog = INVALID_HANDLE_VALUE;

/* al .log, en UTF-8 (si ya está abierto) */
static void al_log(const wchar_t* fmt, ...) {
    wchar_t w[4096];
    char u[12288];
    va_list ap;
    DWORD n;
    int k;
    if (hlog == INVALID_HANDLE_VALUE) return;
    va_start(ap, fmt);
    _vsnwprintf(w, sizeof w / sizeof w[0] - 1, fmt, ap);
    va_end(ap);
    w[sizeof w / sizeof w[0] - 1] = 0;
    k = WideCharToMultiByte(CP_UTF8, 0, w, -1, u, sizeof u, NULL, NULL);
    if (k > 1) WriteFile(hlog, u, (DWORD)(k - 1), &n, NULL);
}

/* una ventana de error (y lo mismo al .log); devuelve el código de salida dado */
static int aviso(int rc, const wchar_t* fmt, ...) {
    wchar_t w[4096];
    va_list ap;
    va_start(ap, fmt);
    _vsnwprintf(w, sizeof w / sizeof w[0] - 1, fmt, ap);
    va_end(ap);
    w[sizeof w / sizeof w[0] - 1] = 0;
    al_log(L"ronin-iv.exe: %ls\n", w);
    MessageBoxW(NULL, w, L"Rōnin IV", MB_OK | MB_ICONERROR | MB_SETFOREGROUND);
    return rc;
}

/* una pregunta Sí/No con formato; devuelve IDYES o IDNO */
static int pregunta(UINT icono, const wchar_t* fmt, ...) {
    wchar_t w[4096];
    va_list ap;
    va_start(ap, fmt);
    _vsnwprintf(w, sizeof w / sizeof w[0] - 1, fmt, ap);
    va_end(ap);
    w[sizeof w / sizeof w[0] - 1] = 0;
    return MessageBoxW(NULL, w, L"Rōnin IV", MB_YESNO | icono | MB_SETFOREGROUND);
}

static int existe(const wchar_t* p) {
    DWORD a = GetFileAttributesW(p);
    return a != INVALID_FILE_ATTRIBUTES && !(a & FILE_ATTRIBUTE_DIRECTORY);
}

/* el ID del disco (6 caracteres) o "" si no se puede leer */
static void id_disco(const wchar_t* p, char id[7]) {
    HANDLE h = CreateFileW(p, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    DWORD n = 0;
    int i;
    id[0] = 0;
    if (h == INVALID_HANDLE_VALUE) return;
    if (ReadFile(h, id, 6, &n, NULL) && n == 6) {
        id[6] = 0;
        for (i = 0; i < 6; i++)
            if (id[i] < 0x20 || id[i] > 0x7E) id[i] = '?';
    } else {
        id[0] = 0;
    }
    CloseHandle(h);
}

static int es_imagen(const wchar_t* nombre) {
    const wchar_t* e = wcsrchr(nombre, L'.');
    return e != NULL && (_wcsicmp(e, L".iso") == 0 || _wcsicmp(e, L".gcm") == 0);
}

/* la primera *.iso / *.gcm de la carpeta con ese ID (por orden de FindFirstFile, que en NTFS es alfabético) */
static int buscar_en(const wchar_t* carpeta, const char* quiero, wchar_t* sal) {
    wchar_t patron[RUTA];
    WIN32_FIND_DATAW f;
    HANDLE h;
    int hay = 0;
    if (_snwprintf(patron, RUTA, L"%ls\\*", carpeta) >= RUTA) return 0;
    h = FindFirstFileW(patron, &f);
    if (h == INVALID_HANDLE_VALUE) return 0;
    do {
        wchar_t p[RUTA];
        char id[7];
        if ((f.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) || !es_imagen(f.cFileName)) continue;
        if (_snwprintf(p, RUTA, L"%ls\\%ls", carpeta, f.cFileName) >= RUTA) continue;
        id_disco(p, id);
        if (strcmp(id, quiero) == 0) {
            wcscpy(sal, p);
            hay = 1;
        }
    } while (!hay && FindNextFileW(h, &f));
    FindClose(h);
    return hay;
}

/* añade un argumento a la línea de órdenes con las reglas de CommandLineToArgvW (comillas y barras delante de comillas) */
static int poner_arg(wchar_t* l, size_t* n, const wchar_t* a) {
    size_t i, barras;
    if (*n + 4 >= LINEA) return -1;
    if (*n > 0) l[(*n)++] = L' ';
    l[(*n)++] = L'"';
    for (i = 0; a[i]; i++) {
        barras = 0;
        while (a[i] == L'\\') barras++, i++;
        if (a[i] == 0) {
            barras *= 2; /* delante de la comilla de cierre */
        } else if (a[i] == L'"') {
            barras = barras * 2 + 1;
        }
        if (*n + barras + 3 >= LINEA) return -1;
        while (barras--) l[(*n)++] = L'\\';
        if (a[i] == 0) break;
        l[(*n)++] = a[i];
    }
    if (*n + 2 >= LINEA) return -1;
    l[(*n)++] = L'"';
    l[*n] = 0;
    return 0;
}

static void poner_si_falta(const wchar_t* var, const wchar_t* valor) {
    if (GetEnvironmentVariableW(var, NULL, 0) == 0) SetEnvironmentVariableW(var, valor);
}

/* ¿la encuentra el cargador como la encontraría webgpu_dawn.dll? (carpeta del programa y System32) */
static int hay_dll(const wchar_t* n) {
    HMODULE m = LoadLibraryExW(n, NULL, LOAD_LIBRARY_AS_DATAFILE | LOAD_LIBRARY_SEARCH_APPLICATION_DIR | LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (m == NULL) return 0;
    FreeLibrary(m);
    return 1;
}

static void version_windows(DWORD* ma, DWORD* mi, DWORD* comp) {
    typedef LONG(WINAPI * rtl_t)(OSVERSIONINFOW*);
    OSVERSIONINFOW v;
    rtl_t f = (rtl_t)(void*)GetProcAddress(GetModuleHandleW(L"ntdll.dll"), "RtlGetVersion");
    memset(&v, 0, sizeof v);
    v.dwOSVersionInfoSize = sizeof v;
    *ma = *mi = *comp = 0;
    if (f != NULL && f(&v) == 0) *ma = v.dwMajorVersion, *mi = v.dwMinorVersion, *comp = v.dwBuildNumber;
}

int WINAPI wWinMain(HINSTANCE inst, HINSTANCE prev, PWSTR linea_ini, int mostrar) {
    wchar_t core[RUTA], iso[RUTA] = L"", carpeta[RUTA], appdata[RUTA] = L"", iso_usr[RUTA] = L"", t[RUTA];
    wchar_t* l;
    wchar_t** argv;
    const wchar_t* origen = L"argumento";
    int argc, i, iso_arg = 0, grabar = 1;
    size_t n = 0;
    char id[7];
    SYSTEMTIME st;
    wchar_t sello[32];
    SECURITY_ATTRIBUTES sa = {sizeof sa, NULL, TRUE};
    (void)inst, (void)prev, (void)linea_ini, (void)mostrar;

    if (GetModuleFileNameW(NULL, dir, RUTA) >= RUTA - 1) return aviso(1, L"la ruta de ronin-iv.exe es demasiado larga / path too long");
    *wcsrchr(dir, L'\\') = 0;
    argv = CommandLineToArgvW(GetCommandLineW(), &argc);
    if (argv == NULL) return aviso(1, L"CommandLineToArgvW: error %lu", GetLastError());

    /* las carpetas del paquete y el .log */
    _snwprintf(carpeta, RUTA, L"%ls\\registros", dir), CreateDirectoryW(carpeta, NULL);
    _snwprintf(t, RUTA, L"%ls\\datos", dir), CreateDirectoryW(t, NULL);
    _snwprintf(t, RUTA, L"%ls\\iso", dir), CreateDirectoryW(t, NULL); /* que se vea dónde dejar la ISO */
    GetLocalTime(&st);
    _snwprintf(sello, 32, L"%04u%02u%02u-%02u%02u%02u", st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond);
    _snwprintf(reg, RUTA, L"%ls\\%ls.log", carpeta, sello);
    hlog = CreateFileW(reg, FILE_APPEND_DATA, FILE_SHARE_READ | FILE_SHARE_WRITE, &sa, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);

    /* el port */
    if (GetEnvironmentVariableW(L"SCON4_BIN", core, RUTA) == 0 || core[0] == 0) _snwprintf(core, RUTA, L"%ls\\ronin-iv-core.exe", dir);
    if (!existe(core) && GetEnvironmentVariableW(L"SCON4_BIN", NULL, 0) == 0) _snwprintf(core, RUTA, L"%ls\\scon4-core.exe", dir);  /* la build de desarrollo */
    if (!existe(core)) return aviso(1, L"No encuentro el port: %ls\n(SCON4_BIN)\n\nronin-iv-core.exe not found.", core);

    /* la ISO */
    for (i = 1; i < argc; i++)
        if (argv[i][0] != L'-') {
            wcsncpy(iso, argv[i], RUTA - 1), iso_arg = i;
            break;
        }
    if (iso[0] == 0 && GetEnvironmentVariableW(L"SCON4_ISO", iso, RUTA) != 0 && iso[0] != 0) origen = L"SCON4_ISO";
    if (GetEnvironmentVariableW(L"APPDATA", appdata, RUTA) != 0 && appdata[0] != 0) _snwprintf(iso_usr, RUTA, L"%ls\\scon4\\iso", appdata);
    if (iso[0] == 0) {
        wchar_t propia[RUTA];
        _snwprintf(propia, RUTA, L"%ls\\iso", dir);
        origen = L"búsqueda";
        if (!buscar_en(propia, "SG4JDA", iso) && !(iso_usr[0] && buscar_en(iso_usr, "SG4JDA", iso))) {
            origen = L"búsqueda (no hay SCON4: GNT4)";
            if (!buscar_en(propia, "G4NJDA", iso) && !(iso_usr[0] && buscar_en(iso_usr, "G4NJDA", iso))) iso[0] = 0;
        }
        if (iso[0] == 0) {
            ShellExecuteW(NULL, L"open", propia, NULL, NULL, SW_SHOWNORMAL);
            return aviso(1,
                         L"No encuentro la ISO de SCON4 (SG4JDA). Copia tu ISO (cualquier nombre, .iso) a una de estas carpetas:\n"
                         L"  %ls\n  %ls\n"
                         L"o arrastra la ISO encima de ronin-iv.exe.\n\n"
                         L"SCON4 disc image (SG4JDA) not found. Copy your ISO (any name, .iso) to one of these folders:\n"
                         L"  %ls\n  %ls\n"
                         L"or drop the ISO onto ronin-iv.exe.",
                         propia, iso_usr[0] ? iso_usr : L"%APPDATA%\\scon4\\iso", propia, iso_usr[0] ? iso_usr : L"%APPDATA%\\scon4\\iso");
        }
    }
    if (!existe(iso)) return aviso(1, L"No puedo leer la ISO:\n%ls\n\nCannot read the disc image.", iso);
    id_disco(iso, id);
    if (strcmp(id, "SG4JDA") != 0 && strcmp(id, "G4NJDA") != 0)
        return aviso(1, L"«%ls» no es SCON4 (SG4JDA) ni GNT4 (G4NJDA): su ID es «%hs».\n\nNot a SCON4 or GNT4 disc image.", iso, id);

    /* lo que pide webgpu_dawn.dll y Vulkan */
    {
        static const wchar_t* vc[] = {L"MSVCP140.dll", L"MSVCP140_ATOMIC_WAIT.dll", L"VCRUNTIME140.dll", L"VCRUNTIME140_1.dll"};
        wchar_t faltan[256] = L"";
        for (i = 0; i < 4; i++)
            if (!hay_dll(vc[i])) wcscat(faltan, L"  "), wcscat(faltan, vc[i]), wcscat(faltan, L"\n");
        if (faltan[0]) {
            al_log(L"ronin-iv.exe: falta el runtime de VC++:\n%ls", faltan);
            if (pregunta(MB_ICONWARNING,
                            L"Falta el runtime de Visual C++ de Microsoft, que necesita la parte gráfica del port (Dawn):\n%ls\n"
                            L"Instala «Microsoft Visual C++ Redistributable» (x64) de la web de Microsoft y vuelve a abrir Rōnin IV.\n"
                            L"¿Abro ahora la página de descarga?\n\n"
                            L"The Microsoft Visual C++ runtime (x64) is missing. Install «Microsoft Visual C++ Redistributable» (x64) "
                            L"and start Rōnin IV again. Open the download page now?",
                            faltan) == IDYES)
                ShellExecuteW(NULL, L"open", L"https://aka.ms/vs/17/release/vc_redist.x64.exe", NULL, NULL, SW_SHOWNORMAL);
            return 1;
        }
        if (GetEnvironmentVariableW(L"SCON4_AURORA_BACKEND", NULL, 0) == 0) {
            HMODULE vk = LoadLibraryExW(L"vulkan-1.dll", NULL, LOAD_LIBRARY_SEARCH_SYSTEM32);
            if (vk == NULL)
                return aviso(1, L"Este PC no tiene Vulkan (falta vulkan-1.dll), y el port dibuja con Vulkan.\n"
                                L"Actualiza el controlador de la tarjeta gráfica (NVIDIA, AMD o Intel) y vuelve a abrir Rōnin IV.\n\n"
                                L"Vulkan is not available on this PC (vulkan-1.dll is missing). Update your graphics driver.");
            FreeLibrary(vk);
        }
    }

    /* el entorno */
    poner_si_falta(L"SCON4_UNIMPL", L"tolerant");
    poner_si_falta(L"SCON4_UNIMPL_MAX_CALLS", L"100000000");
    _snwprintf(t, RUTA, L"%ls\\datos", dir), poner_si_falta(L"SCON4_VENTANA_DIR", t);
    if (GetEnvironmentVariableW(L"GRABAR", t, 8) != 0 && wcscmp(t, L"0") == 0) grabar = 0;
    if (grabar) {
        _snwprintf(t, RUTA, L"%ls\\%ls.grabacion", carpeta, sello), poner_si_falta(L"SCON4_PAD_RECORD", t);
        _snwprintf(t, RUTA, L"%ls\\%ls.frames", carpeta, sello), poner_si_falta(L"SCON4_PAD_LOG", t);
    }

    /* la línea de órdenes: scon4-core boot ISO --ventana --mando y lo demás que se haya dado */
    l = (wchar_t*)HeapAlloc(GetProcessHeap(), 0, LINEA * sizeof(wchar_t));
    if (l == NULL) return aviso(1, L"sin memoria");
    l[0] = 0;
    if (poner_arg(l, &n, core) || poner_arg(l, &n, L"boot") || poner_arg(l, &n, iso) || poner_arg(l, &n, L"--ventana") ||
        poner_arg(l, &n, L"--mando"))
        return aviso(1, L"línea de órdenes demasiado larga");
    for (i = 1; i < argc; i++)
        if (i != iso_arg && poner_arg(l, &n, argv[i])) return aviso(1, L"línea de órdenes demasiado larga");
    {
        DWORD ma, mi, comp;
        version_windows(&ma, &mi, &comp);
        al_log(L"# ronin-iv.exe %ls: %ls (ISO %hs, por %ls)\n# Windows %lu.%lu.%lu; grabar=%d\n", sello, l, id, origen, ma, mi, comp, grabar);
    }

    /* arrancar: sin consola, la salida al .log, dentro de un trabajo que lo cierra si este proceso muere */
    {
        STARTUPINFOEXW si;
        PROCESS_INFORMATION pi;
        SIZE_T tam = 0;
        HANDLE nul, her[2];
        HANDLE job = CreateJobObjectW(NULL, NULL);
        JOBOBJECT_EXTENDED_LIMIT_INFORMATION lim;
        DWORD rc = 1;
        BOOL bien;
        if (hlog == INVALID_HANDLE_VALUE) return aviso(1, L"No puedo crear el registro:\n%ls\n(error %lu)", reg, GetLastError());
        nul = CreateFileW(L"NUL", GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, &sa, OPEN_EXISTING, 0, NULL);
        memset(&si, 0, sizeof si);
        si.StartupInfo.cb = sizeof si;
        si.StartupInfo.dwFlags = STARTF_USESTDHANDLES;
        si.StartupInfo.hStdInput = nul;
        si.StartupInfo.hStdOutput = hlog;
        si.StartupInfo.hStdError = hlog;
        her[0] = hlog, her[1] = nul;
        InitializeProcThreadAttributeList(NULL, 1, 0, &tam);
        si.lpAttributeList = (LPPROC_THREAD_ATTRIBUTE_LIST)HeapAlloc(GetProcessHeap(), 0, tam);
        if (si.lpAttributeList == NULL || !InitializeProcThreadAttributeList(si.lpAttributeList, 1, 0, &tam) ||
            !UpdateProcThreadAttribute(si.lpAttributeList, 0, PROC_THREAD_ATTRIBUTE_HANDLE_LIST, her,
                                       (nul != INVALID_HANDLE_VALUE ? 2 : 1) * sizeof(HANDLE), NULL, NULL))
            return aviso(1, L"InitializeProcThreadAttributeList: error %lu", GetLastError());
        if (job != NULL) {
            memset(&lim, 0, sizeof lim);
            lim.BasicLimitInformation.LimitFlags = JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE;
            SetInformationJobObject(job, JobObjectExtendedLimitInformation, &lim, sizeof lim);
        }
        AllowSetForegroundWindow(ASFW_ANY);
        bien = CreateProcessW(core, l, NULL, NULL, TRUE, EXTENDED_STARTUPINFO_PRESENT | CREATE_SUSPENDED | CREATE_NO_WINDOW, NULL, dir,
                              &si.StartupInfo, &pi);
        if (!bien) return aviso(1, L"No se pudo arrancar el port:\n%ls\n(CreateProcessW: error %lu)", core, GetLastError());
        if (job != NULL) AssignProcessToJobObject(job, pi.hProcess);
        ResumeThread(pi.hThread);
        CloseHandle(pi.hThread);
        WaitForSingleObject(pi.hProcess, INFINITE);
        GetExitCodeProcess(pi.hProcess, &rc);
        CloseHandle(pi.hProcess);
        al_log(L"# ronin-iv.exe: el port ha terminado con el código %lu (0x%08lX)\n", rc, rc);
        if (rc != 0 && rc != 4) { /* 0: cerrado por el usuario o «Salir del port»; 4: el tope de frames (pruebas) */
            wchar_t sel[RUTA + 16];
            if (pregunta(MB_ICONERROR,
                            L"Rōnin IV se ha cerrado con un error (código 0x%08lX).\nEl registro de la partida está en:\n%ls\n\n"
                            L"¿Abro la carpeta?\n\nRōnin IV closed with an error. Open the folder with the log?",
                            rc, reg) == IDYES) {
                _snwprintf(sel, RUTA + 16, L"/select,\"%ls\"", reg);
                ShellExecuteW(NULL, L"open", L"explorer.exe", sel, NULL, SW_SHOWNORMAL);
            }
        }
        return (int)rc;
    }
}
