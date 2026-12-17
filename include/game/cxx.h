/* RKO (27/09/26 00:10) — T5.1: TU de juego que en el DOL son C++ (nombres mangled mezclados con extern "C").
 * El mismo fuente se compila como C++ en MWCC (DOL) y como C en el port (GCC: scalar_storage_order solo en C).
 * RKO (27/09/26 01:45) — Convención: el fuente usa SIEMPRE el nombre corto (F_LoadSize). Para cada función C++ del DOL,
 * su cabecera hace, solo en C:  CXX_NAME(F_LoadSize, F_LoadSize__FPcPvii)  →  #define F_LoadSize F_LoadSize__FPcPvii
 * (en C++ no hace nada: MWCC manglea él solo). Así declaración, definición y llamadas coinciden con el nombre del DOL
 * (el que usan symbols.txt y gen_guest). Los tipos de los parámetros deben ser los EXACTOS del mangling.
 *   EXTERN_C_BEGIN / EXTERN_C_END → extern "C" { } solo en C++. */
#ifndef GAME_CXX_H
#define GAME_CXX_H
#ifdef __cplusplus
#define EXTERN_C_BEGIN extern "C" {
#define EXTERN_C_END }
#else
#define EXTERN_C_BEGIN
#define EXTERN_C_END
#endif
#endif
