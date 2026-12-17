/* RKO (03/12/26 01:24) — T9.11 (B): ORÁCULO INDEPENDIENTE DE LAS COPIAS DEL EFB (build/t911/REGLAS.md, «Qué es T9.11», punto 5). Desde los registros
 * crudos de BP (los 256 de gxdec, GxRegFile.bp) y un EFB físico RGBA8 + Z24 (leído del FBO de gxgl o sintético), en C y sin GL: el
 * rectángulo físico de la copia, el tamaño del destino, la caja (×2 y la huella a escala), la conversión de formato, el filtro vertical
 * (antiparpadeo), el clamp y el borrado. Escrito SIN leer gxgl.c ni el código de copias de A: las convenciones salen de GX (YAGCD; el SDK
 * del port, port/src/os/gx/gx_framebuf.c: GXSetTexCopySrc/Dst, GXCopyTex, GXCopyDisp, GXSetCopyClear, GXSetCopyClamp, GXSetCopyFilter) y
 * de aurora, la referencia (MIT; solo se cita): lib/gx/regs.cpp (bp_efb_copy, bp_clear_*), lib/gx/gx_shared.cpp (copy_tex,
 * map_logical_copy_rect, scale_copy_dst, copias_interna), lib/gfx/recording.cpp (resolve_pass_into), lib/gfx/encoding.cpp (qué camino
 * toma cada copia) y lib/gfx/tex_copy_conv.cpp (sample_efb, intensity, quantize4 y los sombreadores por formato).
 *
 * MODOS DE FORMATO (GXCR_*): AURORA = lo que deja aurora (565 sin cuantizar, RGB5A3 y RGBA8 tal cual, I4 = floor(16·y/255) con y sin
 * redondear); GX = los bytes que el hardware deja en la RAM, EXPANDIDOS como se leen (565 y 5A3 cuantizados y replicados, I4 = Y8 >> 4).
 * Los dos dan el destino como texeles RGBA8 «como se leen» (I → (i,i,i,i); IA → (i,i,i,a); RG8 → (r,r,r,g); GB8 → (g,g,g,b)...), que es
 * la disposición de las texturas de copia de aurora (RGBA8Unorm, tex_copy_conv.cpp).
 *
 * LO QUE HACE LA CAJA (aurora sample_efb, sin filtro): por texel (i, j) del destino de DW×DH, el centro en el EFB físico
 * c = rect.x + (i + 0,5)·rect.w/DW (y lo mismo en y); huella h = rect.w/DW; n = clamp(ceil(h − 0,001), 1, 8) tomas por eje en los
 * centros de n subceldas, c + ((k + 0,5)/n − 0,5)·h; cada toma con el muestreador LINEAR (borde: el último texel) si DW×DH ≠ rect.w×rect.h
 * y NEAREST si no; media de las n×n tomas (en [0, 1]) y floor(media·255 + 0,001). A escala entera las tomas caen en centros de texel:
 * exacto. Con pesos bilineales (escala no entera) la GPU interpola con su propia precisión: el oráculo lo hace en doble y lo dice
 * (gxcopia_ref_copiar devuelve cuántos texeles quedaron a menos de GXCR_DUDA de un salto de nivel).
 * EL ALFA: con un EFB sin alfa (BP 0x43 & 7 ≠ 1: RGB8_Z24, RGB565_Z16…) la copia lee alfa 1 (aurora opaqueAlpha). */
#ifndef SCON4_TESTS_GXCOPIA_REF_H
#define SCON4_TESTS_GXCOPIA_REF_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

enum { GXCR_AURORA = 0, GXCR_GX = 1 };
#define GXCR_DUDA 0.0002 /* distancia (en niveles de 8 bits) de v + 0,001 a un entero por debajo de la cual el texel es «dudoso» (un ulp de float) */
/* RKO (03/12/26 02:47) — T9.11 (R): con el bilineal a mano (escala no entera) un ulp de la COORDENADA (px, py ≤ 1024: ulp ≤ 6,1e-5; la GPU contrae a fma
 * y divide con rcp, el C no) mueve los pesos ese ulp y el valor hasta 255·(ulp_x + ulp_y) ≈ 0,031 niveles: ese es el margen de duda real del
 * camino lineal (2e-4 solo cubre el ulp del valor). Con él, todo texel distinto de radeonsi y llvmpipe cae en dudosos (build/t911/orq/informe_r.md) */
#define GXCR_DUDA_LIN 0.04

/* GXTexFmt de las copias (los del SDK: _GX_TF_CTF = 0x20, _GX_TF_ZTF = 0x10) */
enum {
    GXCR_I4 = 0x0, GXCR_I8 = 0x1, GXCR_IA4 = 0x2, GXCR_IA8 = 0x3, GXCR_RGB565 = 0x4, GXCR_RGB5A3 = 0x5, GXCR_RGBA8 = 0x6,
    GXCR_R4 = 0x20, GXCR_RA4 = 0x22, GXCR_RA8 = 0x23, GXCR_YUVA8 = 0x26, GXCR_A8 = 0x27, GXCR_R8 = 0x28, GXCR_G8 = 0x29, GXCR_B8 = 0x2A,
    GXCR_RG8 = 0x2B, GXCR_GB8 = 0x2C,
    GXCR_Z8 = 0x11, GXCR_Z16 = 0x13, GXCR_Z24X8 = 0x16, GXCR_Z4 = 0x30, GXCR_Z8M = 0x39, GXCR_Z8L = 0x3A, GXCR_Z16L = 0x3C,
    GXCR_DESCONOCIDO = -1
};

/* una copia descrita desde los registros crudos */
typedef struct GxCopiaRef {
    /* BP 0x52 */
    uint32_t cpv;
    uint8_t pantalla;   /* bit 14: al XFB */
    uint8_t borrar;     /* bit 11 */
    uint8_t mip;        /* bit 9: la caja ×2 (copias a textura) */
    uint8_t intensidad; /* bit 15 (bits 15-16 = 3 en I4/I8/IA4/IA8/YUVA8, 2 en el resto: SDK GXSetTexCopyDst) */
    uint8_t pf;         /* bit 3 << 3 | bits 4-6: el formato de PE de la copia (0-15) */
    uint8_t clamp;      /* bits 0-1: arriba / abajo */
    uint8_t gamma;      /* bits 7-8 (copias al XFB: 0 = 1,0, 1 = 1,7, 2 = 2,2) */
    uint8_t escala_y;   /* bit 10: la escala vertical de BP 0x4E (copias al XFB) */
    uint8_t f2f;        /* bits 12-13: frame2field */
    uint8_t z;          /* copia de Z: BP 0x43 & 7 == 3 (Z24; el SDK lo pone con cpTexZ, GXCopyTex) */
    int fmt;            /* GXCR_* (de pf, intensidad y z) */
    /* BP 0x49/0x4A/0x4B/0x4D/0x4E */
    uint32_t x, y, w, h;      /* origen y tamaño lógicos */
    uint32_t dw, dh;          /* destino lógico: con mip, w/2 × h/2 (la caja de 2×2) */
    uint32_t fis;             /* física del destino (0x4B << 5) */
    uint32_t paso;            /* 0x4D: líneas de caché de 32 bytes por fila de teselas */
    uint32_t paso_esperado;   /* el que daría GXSetTexCopyDst con dw y el formato (0 = formato desconocido) */
    uint32_t yscale;          /* 0x4E (9 bits, 256 = 1,0) */
    /* EFB y borrado (BP 0x43, 0x41 cmode0, 0x40 zmode, 0x4F-0x51) */
    uint8_t pix_fmt, efb_alfa;
    uint8_t borra_rgb, borra_a, borra_z;
    uint8_t clr[4];           /* r, g, b, a */
    uint32_t clr_z;
    /* filtro vertical (BP 0x53/0x54): pesos arriba / centro / abajo (aurora resolve_pass_into); filtro = se aplica */
    uint32_t vf[3];
    uint8_t filtro;
    /* lo físico: EFB W×H, lógico lw×lh, escalas, rectángulo (map_logical_copy_rect) y destino (scale_copy_dst o el lógico) */
    uint32_t W, H, lw, lh;
    float ex, ey;
    int32_t rx, ry, rw, rh;
    uint32_t DW, DH;
    uint8_t lineal;           /* muestreador LINEAR (DW×DH ≠ rect) */
} GxCopiaRef;

/* describe la copia de bp[] (los 256 BP de gxdec tras aplicar el 0x52) sobre un EFB físico W×H con el lógico lw×lh (640×480 en aurora:
 * vi::configured_fb_size). interna = SCON4_VENTANA_COPIAS=interna (dffview y el port la ponen); antiparpadeo = el filtro vertical
 * (SCON4_VENTANA_ANTIPARPADEO, dffview --antiparpadeo). Devuelve 0, o −1 si el formato no se conoce */
int gxcopia_ref_describir(const uint32_t bp[256], uint32_t W, uint32_t H, uint32_t lw, uint32_t lh, int interna, int antiparpadeo,
                          GxCopiaRef* c);
/* el destino (DW·DH·4 bytes, RGBA8 por filas desde la 0) desde el EFB físico (rgba: W·H·4 en el orden del EFB, la fila 0 arriba; z: W·H
 * de 24 bits, puede ser NULL si la copia no es de Z). Devuelve los texeles dudosos (GXCR_DUDA) o −1 si no sabe hacer el formato */
long gxcopia_ref_copiar(const GxCopiaRef* c, int modo, const uint8_t* rgba, const uint32_t* z, uint8_t* dst);
/* el borrado tras la copia (si c->borrar): en el rectángulo físico recortado al EFB, color con cmode0 bit 3, alfa con bit 4 si el EFB
 * tiene alfa, Z con zmode bit 4 (aurora copy_tex + resolve_pass_into). z puede ser NULL. Píxeles tocados */
long gxcopia_ref_borrar(const GxCopiaRef* c, uint8_t* rgba, uint32_t* z);
/* RKO (03/12/26 01:27) — T9.11 (B): MUTANTES (para probar que la comparación con A ve un fallo de una regla): 0 = ninguno; si no, el oráculo
 * cambia UNA regla. Se usan con gxcopia_red --mutante K frente a lo que deja A: cada mutante tiene que dar diferencias */
enum {
    GXCR_M_NADA = 0,
    GXCR_M_SIN_DOCEAVO,   /* el rectángulo sin el 1/12 de píxel (lo que se le escapó al oráculo de 10c) */
    GXCR_M_CAJA_REDONDEA, /* la caja redondea en vez de truncar */
    GXCR_M_ALFA_EFB,      /* el alfa del EFB tal cual aunque no tenga alfa */
    GXCR_M_Q4_REDONDEA,   /* R4/I4: round(v·15/255) en vez de floor(16·v/255) */
    GXCR_M_BORRA_SIN_MASCARA, /* el borrado ignora las máscaras de color/alfa/Z */
    GXCR_M_DST_LOGICO,    /* el destino al tamaño lógico (sin SCON4_VENTANA_COPIAS=interna) */
    GXCR_M_CERCANO,       /* NEAREST siempre (sin los pesos bilineales a escala no entera) */
    GXCR_M_Y709,          /* la intensidad con los coeficientes de BT.709 */
    GXCR_M_SIN_CLAMP,     /* el filtro vertical sin el clamp de los bits 0-1 */
    GXCR_M_BORRA_SIN_RECORTE, /* el borrado sobre el rectángulo lógico ×escala sin ceil (floor/ceil hacia fuera) */
    GXCR_M_N
};
extern int gxcopia_ref_mutante;
/* RKO (03/12/26 01:58) — T9.11 (B): la precisión de los pesos del filtro LINEAR (escala no entera): 0 = exactos (doble); k > 0 = en 1/2^k
 * (las GPU usan 8 bits de subtexel: radeonsi, llvmpipe), redondeados o, con _trunca, truncados; −1 = el bilineal A MANO en float32 de gxgl
 * (cuatro NEAREST por toma; la aritmética convenida con A en build/t911/AVISOS.md, 01:46; toma_f32 en gxcopia_ref.c) */
extern int gxcopia_ref_pesos, gxcopia_ref_pesos_trunca;
/* si no es NULL, gxcopia_ref_copiar marca aquí (DW·DH bytes) los texeles dudosos */
extern uint8_t* gxcopia_ref_mapa_dudosos;
const char* gxcopia_ref_mutante_nombre(int m);
/* nombre del formato */
const char* gxcopia_ref_nombre(int fmt);

#ifdef __cplusplus
}
#endif
#endif
