/* RKO (11/12/26 21:56) — T10.5 (F10, ADR 009): monitor.h en Windows. El de Linux (port/src/gfx/monitor.c) cambia el modo del monitor con
 * hyprctl (Hyprland), con guardián por fork y cerrojo en un socket abstracto: nada de eso existe aquí. En Windows no se cambia el modo:
 * mon_activar devuelve MON_NADA con un aviso, como en Linux sin Hyprland, y lo demás no hace nada. mon_leer_hz es el mismo que en Linux
 * (SCON4_VENTANA_MONITOR se sigue validando igual). Cambiar el refresco en Windows (ChangeDisplaySettingsEx) queda para más adelante. */
#include "monitor.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

double mon_leer_hz(const char* s) {
    char b[32], *fin;
    double hz;
    size_t i;
    if (!s || !*s || strlen(s) >= sizeof b) return 0;
    for (i = 0; s[i]; i++) b[i] = s[i] == ',' ? '.' : s[i]; /* «59,94» */
    b[i] = 0;
    hz = strtod(b, &fin);
    if (*fin != 0 || !(hz > 0) || hz > 1000) return 0;
    return hz == 1 ? 60000.0 / 1001.0 : hz; /* «1» = el de la consola */
}

MonResultado mon_activar(double hz, MonInfo* info) {
    if (info) memset(info, 0, sizeof *info);
    fprintf(stderr, "scon4: monitor: en Windows no se cambia el modo del monitor (%.3f Hz pedidos): sigue como está\n", hz);
    return MON_NADA;
}

void mon_restaurar(void) {}

int mon_comprobar_ventana(void) { return -1; }

int mon_guardian(void) { return 0; }
