/* RKO (10/12/26 08:02) — T9.16b (A): SDL3 VACÍO para el visor en la Vita. visor_sobre.cpp y visor_paneles.cpp (el visor sobre la imagen del PC) usan de
 * port/src/visor/visor2d.c solo lo que no toca SDL (visor2d_golpea, visor2d_color_jugador, visor2d_panel, visor2d_chakra_pct, visor_hist_*), pero
 * visor2d.c entero referencia el renderizador de SDL3 (su ventana del visor 2D) y entrada_sdl. El banco de la Vita NO enlaza SDL3 (orq, AVISOS
 * 10/12/26 07:58, nota 5): estas definiciones vacías cierran el enlace. Ninguna se llama en la Vita (visor2d_abrir no se llama nunca: si se
 * llamara, SDL_InitSubSystem falla y visor2d no abre nada). Las de matemáticas, con la libm (por si acaso: visor2d_panel no las usa).
 * Los prototipos los da el SDL3 de VitaSDK (solo sus cabeceras): el compilador comprueba que casan. Solo en la Vita (CMake). */
#include <SDL3/SDL.h>
#include <math.h>

#include "entrada_sdl.h"

SDL_Surface* SDL_ConvertSurface(SDL_Surface* s, SDL_PixelFormat f) { (void)s, (void)f; return NULL; }
float SDL_cosf(float x) { return cosf(x); }
float SDL_sinf(float x) { return sinf(x); }
float SDL_sqrtf(float x) { return sqrtf(x); }
float SDL_fabsf(float x) { return fabsf(x); }
bool SDL_CreateDirectory(const char* p) { (void)p; return false; }
SDL_Renderer* SDL_CreateRenderer(SDL_Window* w, const char* n) { (void)w, (void)n; return NULL; }
SDL_Renderer* SDL_CreateSoftwareRenderer(SDL_Surface* s) { (void)s; return NULL; }
SDL_Surface* SDL_CreateSurface(int w, int h, SDL_PixelFormat f) { (void)w, (void)h, (void)f; return NULL; }
SDL_Window* SDL_CreateWindow(const char* t, int w, int h, SDL_WindowFlags f) { (void)t, (void)w, (void)h, (void)f; return NULL; }
void SDL_DelayPrecise(Uint64 ns) { (void)ns; }
void SDL_DestroyRenderer(SDL_Renderer* r) { (void)r; }
void SDL_DestroySurface(SDL_Surface* s) { (void)s; }
void SDL_DestroyWindow(SDL_Window* w) { (void)w; }
const char* SDL_GetCurrentVideoDriver(void) { return NULL; }
const char* SDL_GetError(void) { return "sin SDL3 en la Vita (sdl_vacio.c)"; }
SDL_Keycode SDL_GetKeyFromName(const char* n) { (void)n; return SDLK_UNKNOWN; }
Uint64 SDL_GetTicksNS(void) { return 0; }
SDL_WindowID SDL_GetWindowID(SDL_Window* w) { (void)w; return 0; }
bool SDL_InitSubSystem(SDL_InitFlags f) { (void)f; return false; }
bool SDL_PollEvent(SDL_Event* e) { (void)e; return false; }
bool SDL_PushEvent(SDL_Event* e) { (void)e; return false; }
bool SDL_RenderClear(SDL_Renderer* r) { (void)r; return false; }
bool SDL_RenderDebugText(SDL_Renderer* r, float x, float y, const char* s) { (void)r, (void)x, (void)y, (void)s; return false; }
bool SDL_RenderFillRect(SDL_Renderer* r, const SDL_FRect* q) { (void)r, (void)q; return false; }
bool SDL_RenderGeometry(SDL_Renderer* r, SDL_Texture* t, const SDL_Vertex* v, int nv, const int* i, int ni) {
    (void)r, (void)t, (void)v, (void)nv, (void)i, (void)ni;
    return false;
}
bool SDL_RenderLine(SDL_Renderer* r, float x1, float y1, float x2, float y2) { (void)r, (void)x1, (void)y1, (void)x2, (void)y2; return false; }
bool SDL_RenderLines(SDL_Renderer* r, const SDL_FPoint* p, int n) { (void)r, (void)p, (void)n; return false; }
bool SDL_RenderPresent(SDL_Renderer* r) { (void)r; return false; }
SDL_Surface* SDL_RenderReadPixels(SDL_Renderer* r, const SDL_Rect* q) { (void)r, (void)q; return NULL; }
bool SDL_RenderRect(SDL_Renderer* r, const SDL_FRect* q) { (void)r, (void)q; return false; }
bool SDL_SavePNG(SDL_Surface* s, const char* f) { (void)s, (void)f; return false; }
bool SDL_SetHint(const char* n, const char* v) { (void)n, (void)v; return false; }
bool SDL_SetRenderClipRect(SDL_Renderer* r, const SDL_Rect* q) { (void)r, (void)q; return false; }
bool SDL_SetRenderDrawBlendMode(SDL_Renderer* r, SDL_BlendMode b) { (void)r, (void)b; return false; }
bool SDL_SetRenderDrawColor(SDL_Renderer* r, Uint8 cr, Uint8 cg, Uint8 cb, Uint8 ca) { (void)r, (void)cr, (void)cg, (void)cb, (void)ca; return false; }
bool SDL_SetRenderLogicalPresentation(SDL_Renderer* r, int w, int h, SDL_RendererLogicalPresentation m) { (void)r, (void)w, (void)h, (void)m; return false; }
SDL_InitFlags SDL_WasInit(SDL_InitFlags f) { (void)f; return 0; }

/* entrada_sdl (port/src/input, con SDL3): el visor 2D registra sus atajos y pregunta por la pausa del port; en la Vita no hay ninguna de las dos */
int entrada_sdl_pausado(void) { return 0; }
void entrada_sdl_registrar_visor(const EntradaSdlVisor* v) { (void)v; }
