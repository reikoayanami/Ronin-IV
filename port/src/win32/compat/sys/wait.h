/* RKO (11/12/26 19:12) — T10.2 (F10, ADR 009): sys/wait.h para las pruebas que lanzan hijos con fork (plat_win32.c: fork por repetición,
 * waitpid con WaitForSingleObject). El estado se codifica como en Linux: salida = código << 8, señal = número de la señal. */
#ifndef SCON4_WIN32_SYS_WAIT_H
#define SCON4_WIN32_SYS_WAIT_H
#include <sys/types.h>
#define WNOHANG 1
#define WIFEXITED(s) (((s) & 0x7f) == 0)
#define WEXITSTATUS(s) (((s) >> 8) & 0xff)
#define WIFSIGNALED(s) (((s) & 0x7f) != 0)
#define WTERMSIG(s) ((s) & 0x7f)
#ifdef __cplusplus
extern "C" {
#endif
pid_t waitpid(pid_t pid, int* estado, int opciones);
#ifdef __cplusplus
}
#endif
#endif
