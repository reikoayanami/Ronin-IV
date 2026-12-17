/* RKO (11/12/26 19:17) — T10.2 (F10, ADR 009): lo que todo ejecutable del port pone al arrancar en Windows. Va como biblioteca OBJECT
 * (port/src/win32/CMakeLists.txt): el objeto entra siempre en el ejecutable, aunque nadie lo nombre.
 * - Modo BINARIO en todo el programa (open/fopen sin «b» ni O_BINARY), como en Linux: sin esto, un «\n» escrito sale «\r\n»
 *   (test_tarjeta_corte_bak: el GCI de 16448 B salía de 16513, uno por cada 0x0A). El binmode.o de MinGW no sirve con la UCRT (_get_fmode
 *   sigue en 0: probado con GCC 16.2). RKO (11/12/26 19:35) — T10.3: también la salida estándar y la de error (_setmode): lo que escribe un
 *   ejecutable del port por ahí lo leen scripts que lo comparan byte a byte con lo de Linux (test_tarjeta.py: «\r\n» frente a «\n»).
 *   La consola de Windows 10 muestra bien un «\n» solo.
 * - RKO (11/12/26 19:24): temporizador del sistema a 1 ms (timeBeginPeriod, por proceso desde Windows 10 2004): con los 15,6 ms de serie, un
 *   nanosleep de 16,7 ms dura ≈ 31 (test_salida_disp: 538 bloques en vez de ≈ 281), y el ritmo de 60 fps del juego lo necesitará igual.
 * - RKO (17/12/26 10:08) — T10.13a: la consola en UTF-8 (SetConsoleOutputCP(CP_UTF8)). Todo lo que escribe el port es UTF-8 y la consola de
 *   Windows en español va en la página 850: sin esto, «está» sale «est├í». La página de la consola es de la CONSOLA, no del proceso: al
 *   salir se devuelve la que había (atexit), para no dejar cambiada la de quien lo lanzó. El hijo de plat_relanzar hereda la variable
 *   SCON4_CONSOLA_CP con la de antes del padre: el padre sale con ExitProcess sin pasar por sus atexit, y es el hijo, que acaba antes, quien
 *   la devuelve. Sin consola (el lanzador scon4.exe, redirigido a un .log) no hace nada. */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <timeapi.h>
#include <fcntl.h>
#include <io.h>
#include <stdio.h>
#include <stdlib.h>

static UINT cp_antes; /* la página de salida de la consola al arrancar (0 = sin consola o no se cambió) */

static void devolver_cp(void) {
    if (cp_antes != 0) SetConsoleOutputCP(cp_antes);
}

static void __attribute__((constructor(101))) scon4_arranque_win32(void) {
    _set_fmode(_O_BINARY);
    _setmode(0, _O_BINARY);
    _setmode(1, _O_BINARY);
    _setmode(2, _O_BINARY);
    timeBeginPeriod(1);
    { /* T10.13a: la consola en UTF-8, y la de antes al salir */
        const char* e = getenv("SCON4_CONSOLA_CP");
        UINT cp = GetConsoleOutputCP(); /* 0 sin consola */
        if (cp != 0 && cp != CP_UTF8) cp_antes = cp;
        if (e != NULL && *e != '\0' && cp != 0) cp_antes = (UINT)strtoul(e, NULL, 10); /* el hijo de plat_relanzar: la del primer proceso */
        if (cp_antes != 0 && SetConsoleOutputCP(CP_UTF8)) {
            char v[16];
            snprintf(v, sizeof v, "%u", cp_antes);
            SetEnvironmentVariableA("SCON4_CONSOLA_CP", v); /* para los hijos (CreateProcessW hereda el entorno del proceso) */
            _putenv_s("SCON4_CONSOLA_CP", v);
            atexit(devolver_cp);
        } else {
            cp_antes = 0;
        }
    }
}
