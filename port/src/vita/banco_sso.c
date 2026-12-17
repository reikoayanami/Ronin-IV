/* RKO (25/11/26 20:14) — T9.1 (B): autoprueba «sso» del banco: tests/guest/sso_test.c (T8.27, el patrón de fn_800BC8A8 y la matriz big-endian de
 * PSMTXConcat con scalar_storage_order) compilada con el compilador y las opciones del banco (el gcc de VitaSDK con -O2/-O3, Thumb/ARM según el
 * preset) y EJECUTADA en el ARM de verdad (la Vita) o en Vita3K. En el PC no se puede ejecutar lo que da un compilador cruzado: tools/check.sh [10]
 * solo mira su asm (tools/vita/sso_asm.py); esto es la prueba que corre. 0 = bien; el texto, en msg. La engancha banco.c (A) con las demás. */
#include <stddef.h>

#define SSO_TEST_EMBED 1
#include "../../../tests/guest/sso_test.c"

int banco_autoprueba_sso(char *msg, size_t len);
int banco_autoprueba_sso(char *msg, size_t len) { return sso_test_correr(msg, len); }
