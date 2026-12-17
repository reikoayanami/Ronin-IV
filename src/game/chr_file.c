/* RKO (27/09/26 10:30) — T5.22: game/chr_file.c, TU PARCIAL (0x80040094-0x800407D8, G4NJDA; nombre propio): rutas de
 * los ficheros por tipo de recurso. fpk_sprintf_concat da el .fpk («fpack/chr/%s», «fpack/cmn%02d%02d»…) y
 * file_sprintf_concat el nombre dentro del paquete («chr/%s/0100»…). El personaje sale de la tabla de 42 nombres
 * (lbl_80208800) y el número de 4 cifras de (a + b / 100) % 100 y b % 100 (traje/variante). Las cadenas de formato son
 * de la reserva .rodata del DOL (lbl_801FE7C8): van como externos. C en el DOL. */
#include "game/game.h"

extern char lbl_801FE7C8[0x7D0];     /* reserva de cadenas de formato */
extern gu32 lbl_80208800[42];        /* nombres de los personajes (punteros de consola) */
extern char lbl_80278970[8];         /* ".fpk" (datos pequeños) */
extern char lbl_80278978[8];         /* "chr/%s" */
extern char lbl_80278980[8];         /* "stg/cmn" */
extern char lbl_80278988[8];         /* "par/%s" */
#if defined(__MWERKS__)
int sprintf(char* s, const char* fmt, ...);
#else
/* RKO (22/10/26 10:59) — T5.73: en el port, el sprintf de MSL (port/src/os/osreport.c), no el del host (ADR 005): estas
 * rutas solo usan %s y %0Nd, que salen igual en los dos salvo con un NAME(idx) NULL (MSL no escribe nada; el host,
 * «(null)»). El C es común con el DOL: el cambio va por macro y MWCC ve lo mismo que antes */
int msl_sprintf(char* s, const char* fmt, ...);
#define sprintf msl_sprintf
#endif
char* strcat(char* dst, const char* src);

#define NAME(i) DP(char, lbl_80208800[i].v)

void fpk_sprintf_concat(char* dst, u32 kind, int idx, int a, int b, char* ext) {
    char* pool = lbl_801FE7C8;

    switch (kind) {
    case 0:
        sprintf(dst, pool + 0x65C, (a + b / 100) % 100, b % 100); /* fpack/cmn%02d%02d */
        break;
    case 4:
        sprintf(dst, pool + 0x670, (a + b / 100) % 100, b % 100); /* fpack/game%02d%02d */
        break;
    case 1:
        if (idx < 42) {
            sprintf(dst, pool + 0x684, NAME(idx)); /* fpack/chr/%s */
        } else {
            sprintf(dst, pool + 0x694, idx); /* fpack/chr/%03d */
        }
        break;
    case 2:
        if (idx == 0) {
            sprintf(dst, pool + 0x6A4); /* fpack/stg/cmn */
        } else {
            sprintf(dst, pool + 0x6B4, idx); /* fpack/stg/%03d */
        }
        break;
    case 3:
        if (idx < 42) {
            sprintf(dst, pool + 0x684, NAME(idx));
        } else {
            sprintf(dst, pool + 0x694, idx);
        }
        break;
    case 11:
        if (idx < 42) {
            sprintf(dst, pool + 0x6C4, NAME(idx)); /* fpack/par/%s */
        } else {
            sprintf(dst, pool + 0x6D4, idx); /* fpack/par/%03d */
        }
        break;
    case 12:
        sprintf(dst, pool + 0x6E4, idx, b); /* fpack/unite/%03d%04d */
        break;
    }
    if ((int)kind != 0 && (int)kind != 4 && (int)kind != 12) {
        sprintf(dst + 13, pool + 0x6FC, (a + b / 100) % 100, b % 100); /* %02d%02d tras «fpack/chr/xxx» */
    }
    if (ext != NULL) {
        strcat(dst, ext);
    } else {
        strcat(dst, lbl_80278970);
    }
}

void file_sprintf_concat(char* dst, u32 kind, int idx, int a, int b, char* ext) {
    char* pool = lbl_801FE7C8;

    switch (kind) {
    case 0:
        sprintf(dst, pool + 0x708, (a + b / 100) % 100, b % 100); /* cmn/%02d%02d */
        break;
    case 4:
        sprintf(dst, pool + 0x718, (a + b / 100) % 100, b % 100); /* game/%02d%02d */
        break;
    case 1:
        if (idx < 42) {
            sprintf(dst, lbl_80278978, NAME(idx)); /* chr/%s */
        } else {
            sprintf(dst, pool + 0x728, idx); /* chr/%03d */
        }
        break;
    case 2:
        if (idx == 0) {
            sprintf(dst, lbl_80278980); /* stg/cmn */
        } else {
            sprintf(dst, pool + 0x734, idx); /* stg/%03d */
        }
        break;
    case 3:
        if (idx < 42) {
            sprintf(dst, lbl_80278978, NAME(idx));
        } else {
            sprintf(dst, pool + 0x728, idx);
        }
        break;
    case 5:
        sprintf(dst, pool + 0x740, (a + b / 100) % 100, b % 100); /* etc/ */
        break;
    case 6:
        sprintf(dst, pool + 0x750, (a + b / 100) % 100, b % 100); /* story/ */
        break;
    case 7:
        sprintf(dst, pool + 0x760, (a + b / 100) % 100, b % 100); /* title/ */
        break;
    case 8:
        sprintf(dst, pool + 0x770, (a + b / 100) % 100, b % 100); /* sel/ */
        break;
    case 9:
        sprintf(dst, pool + 0x780, (a + b / 100) % 100, b % 100); /* shop/ */
        break;
    case 10:
        sprintf(dst, pool + 0x790, (a + b / 100) % 100, b % 100); /* omake/ */
        break;
    case 11:
        if (idx < 42) {
            sprintf(dst, lbl_80278988, NAME(idx)); /* par/%s */
        } else {
            sprintf(dst, pool + 0x7A0, idx); /* par/%03d */
        }
        break;
    case 12:
        sprintf(dst, pool + 0x7AC, idx, a % 100, b % 100); /* unite/%03d/%02d%02d */
        break;
    }
    switch (kind) {
    case 1:
    case 2:
    case 3:
    case 11:
        sprintf(dst + 7, pool + 0x7C0, (a + b / 100) % 100, b % 100); /* /%02d%02d tras «chr/xxx» */
        break;
    }
    if (ext != NULL) {
        strcat(dst, ext);
    }
}
