/* RKO (08/12/26 15:51) — T9.16a (A): el backend PROPIO de ImGui 1.91.9b (el de aurora) sobre vitaGL, para el menú de la Vita (menu_vita.cpp). Solo la Vita.
 *
 * Por qué no los de ImGui: imgui_impl_opengl2 usa la tubería fija (glVertexPointer…), que vitaGL resuelve generando sombreadores y compilándolos EN
 * CALIENTE con libshacccg la primera vez (≈ 1,8 s por programa en la PSTV, docs/f9/vitagl-banco.md §3); imgui_impl_opengl3 trae GLSL con #version y
 * su propio cargador de funciones. Este es el de opengl3 reducido a lo que vitaGL admite y ya está probado en gxgl (docs/f9/vitagl-banco.md §2):
 *   - UN programa CG (GL_CG_VERTEX_SHADER_EXT / GL_CG_FRAGMENT_SHADER_EXT, como gxgl) con 3 atributos SIN huecos (a_pos 0, a_uv 1, a_col 2: libshacccg
 *     no quita ninguno porque los tres se usan) y la proyección como un vec4 (escala y desplazamiento; nada de matrices ni transposiciones);
 *   - vértices e índices en VBO/IBO con glBufferData (vitaGL los COPIA: con arrays del cliente lee los datos al cerrar la escena, en el swap);
 *   - el programa por la CACHÉ GXP de disco (glGetProgramBinary / glProgramBinary, como gxgl: <dir>/imgui_<fnv64>.vglb con la clave entera —md5 de
 *     vitaGL y los dos textos—): solo la 1.ª vez en una consola se compila (≈ 2 s), después se lee (ms). Sin caché (dir NULL) compila siempre.
 *   - el atlas de la fuente en RGBA8 (GetTexDataAsRGBA32), NEAREST (la fuente se pide a tamaño entero: menu_vita.cpp).
 * Además ivgl_blit: un cuadro texturizado a la pantalla (el mismo programa, color blanco), para llevar la imagen presentada de gxgl (su FBO de
 * 960×544) al framebuffer 0 antes del menú. */
#ifndef SCON4_VITA_IMGUI_IMPL_VGL_H
#define SCON4_VITA_IMGUI_IMPL_VGL_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct IvglStats {
    uint32_t listas, comandos, vertices, indices; /* del último ivgl_render */
    uint32_t compilado, de_cache, cache_mal, cache_escrito; /* el programa: 1 si se compiló / se leyó de la caché / la caché no valía / se escribió */
    uint64_t us_programa;                          /* crear el programa (compilar o leer la caché) */
    uint32_t atlas_w, atlas_h;                     /* el atlas de la fuente */
    char error[160];                               /* vacío = bien */
} IvglStats;
extern IvglStats ivgl_st;

/* el programa y los búferes (basta para ivgl_blit; no necesita ImGui; una vez: la 2.ª llamada no hace nada); gxp_dir = carpeta de la caché GXP o NULL;
 * vgl_md5 = la versión de vitaGL (entra en la clave). 0 = bien */
int ivgl_iniciar(const char* gxp_dir, const char* vgl_md5);
/* tras ImGui::CreateContext y tras cargar las fuentes: sube el atlas (RKO 08/12/26 16:18 — T9.16a (A): separado de ivgl_iniciar para el blit sin menú) */
int ivgl_fuente(void);
void ivgl_cerrar(void);
/* dibuja ImGui::GetDrawData() en el framebuffer 0 (960×544); deja programa 0, sin blend ni scissor y los buffers desatados, pero el FRAMEBUFFER 0 y el
 * VIEWPORT de 960×544 PUESTOS: quien pinta después (gxgl) tiene que reponer los suyos (RKO 08/12/26 — T9.16a (A), R1: banco_menu.c lo hace tras el menú) */
void ivgl_render(void);
/* la textura tex (fila 0 de GL abajo, como un FBO) a la pantalla entera (framebuffer 0, 960×544), NEAREST */
void ivgl_blit(uint32_t tex);
/* RKO (11/12/26 06:44) — T9.18b (A): el FBO donde pintan ivgl_render e ivgl_blit. En la app (MV_APP, solo scon4_app_obj) la variable ivgl_fbo de app_juego.c:
 * el visor y el menú se pintan en el FBO de la presentación de gxgl antes del blit. Sin MV_APP (el banco), 0, como antes (mismo objeto). */
#ifdef MV_APP
extern unsigned ivgl_fbo;
#define IVGL_FBO ivgl_fbo
#else
#define IVGL_FBO 0
#endif

#ifdef __cplusplus
}
#endif
#endif
