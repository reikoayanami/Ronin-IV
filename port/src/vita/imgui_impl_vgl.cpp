/* RKO (08/12/26 15:52) — T9.16a (A): el backend propio de ImGui sobre vitaGL (imgui_impl_vgl.h dice qué y por qué). Solo la Vita. */
#if defined(__vita__)
#include "imgui_impl_vgl.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <vitaGL.h>

#include "imgui.h"
extern "C" {
#include "plataforma.h" /* plat_us */
}

IvglStats ivgl_st;

/* los sombreadores CG (como los de gxgl: vitaGL los pasa a libshacccg). La posición en píxeles de ImGui → recorte con u_esc = (2/W, −2/H, −1, 1);
 * el color en u8 normalizado (0..1); salida = textura × color */
static const char* const VS =
    "void main(float2 a_pos, float2 a_uv, float4 a_col, uniform float4 u_esc,\n"
    "          out float4 o_pos : POSITION, out float2 o_uv : TEXCOORD0, out float4 o_col : TEXCOORD1) {\n"
    "  o_pos = float4(a_pos * u_esc.xy + u_esc.zw, 0.5, 1.0);\n"
    "  o_uv = a_uv;\n"
    "  o_col = a_col;\n"
    "}\n";
static const char* const FS =
    "float4 main(float2 v_uv : TEXCOORD0, float4 v_col : TEXCOORD1, uniform sampler2D u_t) : COLOR {\n"
    "  return tex2D(u_t, v_uv) * v_col;\n"
    "}\n";

static GLuint g_prog, g_vb, g_ib, g_vb_blit, g_atlas;
static GLint g_u_esc = -1, g_u_t = -1;

static uint64_t fnv64(uint64_t h, const void* p, size_t n) {
    const uint8_t* b = (const uint8_t*)p;
    while (n--) h = (h ^ *b++) * 0x100000001b3ull;
    return h;
}

/* la caché: «SC4I», u32 n.º de trozos (3) y por trozo u32 largo + bytes (md5 de vitaGL, VS, FS); u32 formato, u32 largo y el binario */
#define CACHE_BUF (256u * 1024u)
static int cache_leer(const char* ruta, const char* const tro[3], const uint32_t lar[3], GLuint prog) {
    FILE* f = fopen(ruta, "rb");
    uint8_t* b;
    size_t n, pos = 8;
    uint32_t fmt, nbin, k;
    GLint ok = 0;
    if (f == NULL) return -1;
    if ((b = (uint8_t*)malloc(CACHE_BUF)) == NULL) return fclose(f), -1;
    n = fread(b, 1, CACHE_BUF, f);
    fclose(f);
    if (n < 8 || memcmp(b, "SC4I", 4) != 0) return free(b), -2;
    for (k = 0; k < 3u; k++) {
        uint32_t l;
        if (pos + 4u > n) return free(b), -2;
        memcpy(&l, b + pos, 4), pos += 4;
        if (l != lar[k] || pos + l > n || memcmp(b + pos, tro[k], l) != 0) return free(b), -3;
        pos += l;
    }
    if (pos + 8u > n) return free(b), -2;
    memcpy(&fmt, b + pos, 4), memcpy(&nbin, b + pos + 4, 4), pos += 8;
    if (pos + nbin > n) return free(b), -2;
    glProgramBinary(prog, (GLenum)fmt, b + pos, (GLsizei)nbin);
    free(b);
    glGetProgramiv(prog, GL_LINK_STATUS, &ok);
    return ok ? 0 : -4;
}
static int cache_escribir(const char* ruta, const char* const tro[3], const uint32_t lar[3], GLuint prog) {
    /* como gxgl (R M1 de T9.13b-2b): a <ruta>.tmp con cada escritura comprobada y luego rename */
    uint8_t* b = (uint8_t*)malloc(CACHE_BUF);
    GLsizei len = 0;
    GLenum fmt = 0;
    char tmp[300];
    FILE* f;
    uint32_t u, k;
    int bien = 1;
    if (b == NULL) return -1;
    glGetProgramBinary(prog, (GLsizei)CACHE_BUF, &len, &fmt, b);
    snprintf(tmp, sizeof tmp, "%s.tmp", ruta);
    if (len <= 0 || (f = fopen(tmp, "wb")) == NULL) return free(b), -1;
    bien &= fwrite("SC4I", 1, 4, f) == 4u, u = 3u, bien &= fwrite(&u, 4, 1, f) == 1u;
    for (k = 0; k < 3u; k++) bien &= fwrite(&lar[k], 4, 1, f) == 1u, bien &= fwrite(tro[k], 1, lar[k], f) == lar[k];
    u = (uint32_t)fmt, bien &= fwrite(&u, 4, 1, f) == 1u, u = (uint32_t)len, bien &= fwrite(&u, 4, 1, f) == 1u;
    bien &= fwrite(b, 1, (size_t)len, f) == (size_t)len;
    bien &= fflush(f) == 0;
    bien &= fclose(f) == 0;
    free(b);
    if (bien) {
        remove(ruta);
        bien = rename(tmp, ruta) == 0;
    }
    if (!bien) remove(tmp);
    return bien ? 0 : -1;
}

static GLuint compilar(GLenum tipo, const char* src) {
    GLuint s = glCreateShader(tipo);
    GLint ok = 0;
    glShaderSource(s, 1, &src, NULL);
    glCompileShader(s);
    glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        char log[256] = "";
        glGetShaderInfoLog(s, sizeof log, NULL, log);
        snprintf(ivgl_st.error, sizeof ivgl_st.error, "%s no compila: %.100s", tipo == GL_CG_VERTEX_SHADER_EXT ? "VS" : "FS", log);
        glDeleteShader(s);
        return 0;
    }
    return s;
}

int ivgl_iniciar(const char* gxp_dir, const char* vgl_md5) {
    if (g_prog) return 0; /* ya (el banco lo inicia para el blit, con o sin menú) */
    const char* const tro[3] = {vgl_md5 ? vgl_md5 : "?", VS, FS};
    const uint32_t lar[3] = {(uint32_t)strlen(tro[0]), (uint32_t)strlen(VS), (uint32_t)strlen(FS)};
    char ruta[300] = "";
    const uint64_t t0 = plat_us();
    int rc = -1;
    memset(&ivgl_st, 0, sizeof ivgl_st);
    g_prog = glCreateProgram();
    if (gxp_dir) {
        uint64_t h = 0xcbf29ce484222325ull;
        for (int k = 0; k < 3; k++) h = fnv64(h, tro[k], lar[k]);
        snprintf(ruta, sizeof ruta, "%s/imgui_%016llx.vglb", gxp_dir, (unsigned long long)h);
        rc = cache_leer(ruta, tro, lar, g_prog);
        if (rc == 0) ivgl_st.de_cache = 1;
        else if (rc != -1) ivgl_st.cache_mal = 1, glDeleteProgram(g_prog), g_prog = glCreateProgram();
    }
    if (rc != 0) {
        GLuint vs, fs;
        GLint ok = 0;
        if (!(vs = compilar(GL_CG_VERTEX_SHADER_EXT, VS)) || !(fs = compilar(GL_CG_FRAGMENT_SHADER_EXT, FS))) return -1;
        glAttachShader(g_prog, vs), glAttachShader(g_prog, fs);
        glBindAttribLocation(g_prog, 0, "a_pos"), glBindAttribLocation(g_prog, 1, "a_uv"), glBindAttribLocation(g_prog, 2, "a_col");
        glLinkProgram(g_prog), glGetProgramiv(g_prog, GL_LINK_STATUS, &ok);
        if (!ok) return snprintf(ivgl_st.error, sizeof ivgl_st.error, "el programa no enlaza"), -1;
        ivgl_st.compilado = 1;
        if (gxp_dir && cache_escribir(ruta, tro, lar, g_prog) == 0) ivgl_st.cache_escrito = 1;
    }
    ivgl_st.us_programa = plat_us() - t0;
    g_u_esc = glGetUniformLocation(g_prog, "u_esc"), g_u_t = glGetUniformLocation(g_prog, "u_t");
    if (glGetAttribLocation(g_prog, "a_pos") != 0 || glGetAttribLocation(g_prog, "a_uv") != 1 || glGetAttribLocation(g_prog, "a_col") != 2)
        snprintf(ivgl_st.error, sizeof ivgl_st.error, "atributos en otra posición: %d %d %d", glGetAttribLocation(g_prog, "a_pos"),
                 glGetAttribLocation(g_prog, "a_uv"), glGetAttribLocation(g_prog, "a_col"));
    glGenBuffers(1, &g_vb), glGenBuffers(1, &g_ib), glGenBuffers(1, &g_vb_blit);
    return ivgl_st.error[0] ? -1 : 0;
}

int ivgl_fuente(void) {
    { /* el atlas de la fuente */
        ImGuiIO& io = ImGui::GetIO();
        unsigned char* px;
        int w, h;
        io.Fonts->GetTexDataAsRGBA32(&px, &w, &h);
        glGenTextures(1, &g_atlas);
        glBindTexture(GL_TEXTURE_2D, g_atlas);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST), glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE), glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, px);
        glBindTexture(GL_TEXTURE_2D, 0);
        io.Fonts->SetTexID((ImTextureID)(uintptr_t)g_atlas);
        io.Fonts->ClearTexData(); /* el atlas ya está en la GPU: la copia del montón fuera */
        ivgl_st.atlas_w = (uint32_t)w, ivgl_st.atlas_h = (uint32_t)h;
        io.BackendRendererName = "imgui_impl_vgl (SCON4)";
    }
    return 0;
}

void ivgl_cerrar(void) {
    /* vitaGL libera en diferido (docs/f9/imagen-vita.md §2): se borra al salir, cuando ya no se pinta nada más */
    if (g_atlas) glDeleteTextures(1, &g_atlas), g_atlas = 0;
    if (g_vb) glDeleteBuffers(1, &g_vb), glDeleteBuffers(1, &g_ib), glDeleteBuffers(1, &g_vb_blit), g_vb = g_ib = g_vb_blit = 0;
    if (g_prog) glDeleteProgram(g_prog), g_prog = 0;
}

static void preparar(float w, float h) {
    glBindFramebuffer(GL_FRAMEBUFFER, IVGL_FBO); /* T9.18b (A): 0 salvo en la app (MV_APP: imgui_impl_vgl.h) */
    glViewport(0, 0, (GLsizei)w, (GLsizei)h);
    glDisable(GL_DEPTH_TEST), glDisable(GL_CULL_FACE), glDisable(GL_STENCIL_TEST);
    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
    glUseProgram(g_prog);
    glUniform4f(g_u_esc, 2.0f / w, -2.0f / h, -1.0f, 1.0f);
    glUniform1i(g_u_t, 0);
    glActiveTexture(GL_TEXTURE0);
}
static void atributos(void) {
    glEnableVertexAttribArray(0), glEnableVertexAttribArray(1), glEnableVertexAttribArray(2);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(ImDrawVert), (void*)offsetof(ImDrawVert, pos));
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(ImDrawVert), (void*)offsetof(ImDrawVert, uv));
    glVertexAttribPointer(2, 4, GL_UNSIGNED_BYTE, GL_TRUE, sizeof(ImDrawVert), (void*)offsetof(ImDrawVert, col));
}
static void restaurar(void) {
    glDisableVertexAttribArray(0), glDisableVertexAttribArray(1), glDisableVertexAttribArray(2);
    glBindBuffer(GL_ARRAY_BUFFER, 0), glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
    glDisable(GL_BLEND), glDisable(GL_SCISSOR_TEST);
    glUseProgram(0);
}

void ivgl_blit(uint32_t tex) {
    /* dos triángulos de la pantalla entera; la textura con la fila 0 abajo → v = 1 arriba */
    static const ImDrawVert q[4] = {{{0, 0}, {0, 1}, 0xFFFFFFFFu}, {{960, 0}, {1, 1}, 0xFFFFFFFFu}, {{0, 544}, {0, 0}, 0xFFFFFFFFu}, {{960, 544}, {1, 0}, 0xFFFFFFFFu}};
    if (!g_prog || !tex) return;
    preparar(960.0f, 544.0f);
    glDisable(GL_BLEND), glDisable(GL_SCISSOR_TEST);
    glBindTexture(GL_TEXTURE_2D, tex);
    glBindBuffer(GL_ARRAY_BUFFER, g_vb_blit);
    glBufferData(GL_ARRAY_BUFFER, sizeof q, q, GL_STREAM_DRAW);
    atributos();
    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
    restaurar();
}

void ivgl_render(void) {
    ImDrawData* dd = ImGui::GetDrawData();
    const float W = dd ? dd->DisplaySize.x * dd->FramebufferScale.x : 0.0f, H = dd ? dd->DisplaySize.y * dd->FramebufferScale.y : 0.0f;
    ivgl_st.listas = ivgl_st.comandos = ivgl_st.vertices = ivgl_st.indices = 0;
    if (dd == NULL || W <= 0.0f || H <= 0.0f || !g_prog || dd->CmdListsCount == 0) return;
    preparar(W, H);
    glEnable(GL_BLEND);
    glBlendEquation(GL_FUNC_ADD);
    glBlendFuncSeparate(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA, GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_SCISSOR_TEST);
    const ImVec2 co = dd->DisplayPos, cs = dd->FramebufferScale;
    for (int n = 0; n < dd->CmdListsCount; n++) {
        const ImDrawList* l = dd->CmdLists[n];
        /* glBufferData: vitaGL copia los datos (VBO/IBO por lista, como gxgl con modo=1) */
        glBindBuffer(GL_ARRAY_BUFFER, g_vb);
        glBufferData(GL_ARRAY_BUFFER, (GLsizeiptr)l->VtxBuffer.Size * (GLsizeiptr)sizeof(ImDrawVert), l->VtxBuffer.Data, GL_STREAM_DRAW);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, g_ib);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, (GLsizeiptr)l->IdxBuffer.Size * (GLsizeiptr)sizeof(ImDrawIdx), l->IdxBuffer.Data, GL_STREAM_DRAW);
        atributos();
        ivgl_st.listas++, ivgl_st.vertices += (uint32_t)l->VtxBuffer.Size, ivgl_st.indices += (uint32_t)l->IdxBuffer.Size;
        for (int c = 0; c < l->CmdBuffer.Size; c++) {
            const ImDrawCmd* pc = &l->CmdBuffer[c];
            if (pc->UserCallback) {
                if (pc->UserCallback != ImDrawCallback_ResetRenderState) pc->UserCallback(l, pc);
                continue;
            }
            ImVec2 a((pc->ClipRect.x - co.x) * cs.x, (pc->ClipRect.y - co.y) * cs.y), b((pc->ClipRect.z - co.x) * cs.x, (pc->ClipRect.w - co.y) * cs.y);
            if (a.x < 0) a.x = 0;
            if (a.y < 0) a.y = 0;
            if (b.x > W) b.x = W;
            if (b.y > H) b.y = H;
            if (b.x <= a.x || b.y <= a.y) continue;
            /* el scissor de GL va con la y hacia arriba */
            glScissor((GLint)a.x, (GLint)(H - b.y), (GLsizei)(b.x - a.x), (GLsizei)(b.y - a.y));
            glBindTexture(GL_TEXTURE_2D, (GLuint)(uintptr_t)pc->GetTexID());
            glDrawElements(GL_TRIANGLES, (GLsizei)pc->ElemCount, sizeof(ImDrawIdx) == 2 ? GL_UNSIGNED_SHORT : GL_UNSIGNED_INT,
                           (void*)(uintptr_t)(pc->IdxOffset * sizeof(ImDrawIdx)));
            ivgl_st.comandos++;
        }
    }
    restaurar();
}
#else
typedef int imgui_impl_vgl_solo_vita;
#endif
