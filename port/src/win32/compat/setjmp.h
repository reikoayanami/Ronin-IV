/* RKO (11/12/26 18:38) — T10.1 (F10, ADR 009): setjmp.h de MinGW + sigsetjmp/siglongjmp (fpk_dump.c: sobrevivir a un .fpk malo saltando
 * desde el manejador de SIGSEGV). Windows no tiene máscara de señales que guardar: son setjmp/longjmp. El longjmp de MinGW x64 desenrolla
 * con RtlUnwind: dentro de una corrutina hace falta que el TEB tenga los límites de su pila (coro_x86_64_win.S los cambia en cada salto). */
#ifndef SCON4_WIN32_SETJMP_H
#define SCON4_WIN32_SETJMP_H
#include_next <setjmp.h>
typedef jmp_buf sigjmp_buf;
#define sigsetjmp(b, guarda) ((void)(guarda), setjmp(b))
#define siglongjmp(b, v) longjmp((b), (v))
#endif
