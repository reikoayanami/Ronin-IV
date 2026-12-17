// RKO (23/10/26 17:26) — T7.5: los bytes de gxtrad por el procesador de órdenes de aurora de verdad (lib/gx/command_processor.cpp
// y regs.cpp de aurora 8e356df), sin ventana ni GPU: como las gx_fifo_tests de aurora, se compilan su FIFO, su procesador y
// sus registros con los stubs de render de sus pruebas (tests/gx_test_stubs.cpp, MIT, del árbol fijado; no se copia nada).
// 1) La FIFO completa de gxtrad_prueba.h: lo que queda en g_gxState (arrays con puntero del host y tamaño, y los bytes que
//    aurora sube del array; texturas, TLUT, copia, matrices, luces, BP y CP) tiene que ser lo que dice el registro de gxdec.
// 2) Fuzz: FIFO al azar y mutaciones de la completa, traducidas y procesadas; un FATAL de aurora aborta el proceso y el ctest
//    falla, y cualquier error de aurora («[3] aurora…», «[4]») o un aviso que solo daría un fallo del traductor (CALL_DL
//    anidado, copia de pantalla) también (FAIL_REGULAR_EXPRESSION de src/gfx/CMakeLists.txt).
// 3) Con un argumento (carpeta), el corpus de tools/gxfifo/corpus.py (lo genera tests/gxtrad_aurora.cmake).
#include "gxtrad.h"
#include "gxtrad_prueba.h"

#include "gx/command_processor.hpp"
#include "gx/gx.hpp"

#include <atomic>
#include <bit>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>

namespace aurora::gfx {
extern uint32_t g_testDrawCount;
namespace testing {
extern std::vector<uint8_t> storageData;
extern std::atomic<uint32_t> resolvePassCount;
} // namespace testing
} // namespace aurora::gfx

namespace {
int fallos = 0;
#define COMPROBAR(c)                                                                                                       \
  do {                                                                                                                 \
    if (!(c)) {                                                                                                        \
      std::fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c);                                               \
      fallos++;                                                                                                        \
    }                                                                                                                  \
  } while (0)

std::vector<uint8_t> salida;
void sumidero(void*, const void* datos, uint32_t len) {
  const auto* p = static_cast<const uint8_t*>(datos);
  salida.insert(salida.end(), p, p + len);
}

uint8_t* ram;
GxMemView vista;
PrFifo fifo;

void reiniciar_aurora() {
  aurora::gx::g_gxState = aurora::gx::GXState{};
  aurora::gx::fifo::clear_draw_cache();
  aurora::gfx::g_testDrawCount = 0;
  aurora::gfx::testing::storageData.clear();
  aurora::gfx::testing::resolvePassCount.store(0);
}

// como process_to de lib/gx/fifo.cpp: process() vuelve en cada BP de fin de dibujo
void procesar(const std::vector<uint8_t>& b) {
  uint32_t off = 0;
  while (off < b.size()) {
    const auto r = aurora::gx::fifo::process(b.data() + off, static_cast<uint32_t>(b.size() - off));
    if (r.bytesProcessed == 0) {
      std::fprintf(stderr, "FALLO: aurora no avanza en %u\n", off);
      fallos++;
      return;
    }
    off += r.bytesProcessed;
  }
}

float f(uint32_t w) { return std::bit_cast<float>(w); }

void prueba_completa() {
  GxTrad t;
  pr_ram_llenar(ram);
  pr_fifo_completa(&fifo, ram);
  gxtrad_iniciar(&t, sumidero, nullptr);
  t.arrays_exactos = 1; // RKO (05/11/26 19:02) — T7.14 (B): tamaños exactos (el redondeo lo prueba test_gxtrad)
  salida.clear();
  COMPROBAR(gxtrad_frame(&t, fifo.b, fifo.n, &vista) == GXDEC_OK);
  reiniciar_aurora();
  procesar(salida);
  const auto& g = aurora::gx::g_gxState;
  const GxRegFile& r = t.es.dec.r;

  // dibujos: TRIANGLES indexado, QUADS2→QUADS, QUADS recortado, TRIANGLES recortado y POINTS de la DL
  COMPROBAR(aurora::gfx::g_testDrawCount == 5);
  // arrays: puntero del host y tamaño; aurora subió exactamente esos bytes de la RAM (POS 36 y CLR0 16, en el 1.er dibujo)
  COMPROBAR(g.arrays[GX_VA_POS].data == ram + PR_POS && g.arrays[GX_VA_POS].size == 36 && g.arrays[GX_VA_POS].stride == 6);
  COMPROBAR(g.arrays[GX_VA_CLR0].data == ram + PR_CLR && g.arrays[GX_VA_CLR0].size == 16 && !g.arrays[GX_VA_CLR0].le);
  COMPROBAR(g.arrays[GX_POS_MTX_ARRAY].data == ram + PR_MTX && g.arrays[GX_POS_MTX_ARRAY].size == 144);
  const auto& st = aurora::gfx::testing::storageData;
  COMPROBAR(st.size() == 36 + 16);
  if (st.size() == 36 + 16) {
    COMPROBAR(std::memcmp(st.data(), ram + PR_POS, 36) == 0);
    COMPROBAR(std::memcmp(st.data() + 36, ram + PR_CLR, 16) == 0);
  }
  // texturas
  const auto& t0 = g.loadedTextures[0];
  COMPROBAR(t0.data == ram + PR_TEX && t0.width() == 8 && t0.height() == 8 && t0.format() == GX_TF_RGBA8);
  COMPROBAR(t0.texObjId == 1 && t0.texDataVersion == gxtrad_hash(ram + PR_TEX, 256) && !t0.has_mips());
  const auto& t5 = g.loadedTextures[5];
  COMPROBAR(t5.data == ram + PR_TEXC && t5.width() == 8 && t5.height() == 4 && t5.format() == GX_TF_C8);
  COMPROBAR(t5.tlut == GX_TLUT3 && t5.has_mips() && t5.mip_count() == 2 && t5.texObjId == 2);
  COMPROBAR(t5.texDataVersion == gxtrad_hash(ram + PR_TEXC, 64));
  // TLUT: ranura 3, con el formato de la textura (RGB5A3)
  const auto& tl = g.loadedTluts[3];
  COMPROBAR(tl.data == ram + PR_TLUT && tl.numEntries == 256 && tl.format == GX_TL_RGB5A3 && tl.tlutObjId == 2);
  COMPROBAR(tl.tlutDataVersion == gxtrad_hash(ram + PR_TLUT, 512));
  // copia a textura: una, con su origen, destino y formato; la de pantalla no ha llegado
  COMPROBAR(aurora::gfx::testing::resolvePassCount.load() == 1);
  COMPROBAR(g.copyTextures.contains(ram + PR_COPIA));
  COMPROBAR(g.texCopySrc.x == 16 && g.texCopySrc.y == 8 && g.texCopySrc.width == 64 && g.texCopySrc.height == 32);
  COMPROBAR(g.texCopyDstWidth == 32 && g.texCopyDstHeight == 16 && g.texCopyFmt == GX_TF_RGBA8);
  COMPROBAR(t.es.fin_frame == 1);
  // matrices: posición 0 (escrita a trozos y por LOAD_INDX no admitido), 1 (LOAD_INDX), 9 (0x6C) y la de textura 0 (0x78)
  for (uint32_t i = 0; i < 12; i++) {
    const float* p0 = reinterpret_cast<const float*>(&g.pnMtx[0].pos);
    const float* p1 = reinterpret_cast<const float*>(&g.pnMtx[1].pos);
    const float* p9 = reinterpret_cast<const float*>(&g.pnMtx[9].pos);
    const float* t0m = reinterpret_cast<const float*>(&g.texMtxs[0]);
    COMPROBAR(std::bit_cast<uint32_t>(p0[i]) == r.xf_mem[i]);
    COMPROBAR(std::bit_cast<uint32_t>(p1[i]) == r.xf_mem[12 + i]);
    COMPROBAR(std::bit_cast<uint32_t>(p9[i]) == r.xf_mem[0x6C + i]);
    COMPROBAR(std::bit_cast<uint32_t>(t0m[i]) == r.xf_mem[0x78 + i]);
  }
  COMPROBAR(r.xf_mem[3] == 0x3F800030u); // el LOAD_INDX no admitido (índice 1, 4 palabras en 0x003) llegó entero
  // luces: la escritura que cruzaba de la luz 0 a la 1 (0x604-0x611)
  COMPROBAR(g.lights[0].pos.x() == f(r.xf_mem[0x60A]) && g.lights[0].dir.z() == f(r.xf_mem[0x60F]));
  COMPROBAR(g.lights[0].cosAtt.x() == f(r.xf_mem[0x604]) && r.xf_mem[0x60A] == 0x3F800006u);
  // BP: el registro de aurora es el de gxdec (la máscara plegada), salvo la copia de pantalla y la carga de TLUT
  for (uint32_t reg = 0; reg < 0x100; reg++) {
    if (reg == 0xFE || reg == 0x52 || reg == 0x65 || !g.bpRegValid.test(reg)) continue;
    if ((g.bpRegCache[reg] & 0xFFFFFFu) != r.bp[reg]) {
      std::fprintf(stderr, "  BP %02x: aurora %06x, gxdec %06x\n", reg, g.bpRegCache[reg] & 0xFFFFFFu, r.bp[reg]);
      fallos++;
    }
  }
  COMPROBAR((g.bpRegCache[0x41] & 0xFFFFFFu) == 0xABCD56u);
  COMPROBAR((g.bpRegCache[0x52] & 0xFFFFFFu) == ((6u << 4) | (2u << 15) | (1u << 9) | (1u << 11)));
  COMPROBAR((g.bpRegCache[0x65] & 0x3FFu) == 3); // dialecto de aurora: ranura
  // CP: VCD, VAT y pasos (VAT 1 normalizado)
  for (uint32_t reg : {0x50u, 0x60u, 0x70u, 0xB0u, 0xB2u, 0xBCu}) COMPROBAR(g.cpRegCache[reg] == r.cp[reg]);
  COMPROBAR(g.cpRegCache[0x71] == (5u << 14) && r.cp[0x71] == ((1u << 31) | (7u << 14)));
  gxtrad_cerrar(&t);
}

// RKO (23/10/26 17:51) — T7.5 (R2): el muestreador y los niveles de mip, en el estado de aurora.
// 1) La misma imagen con otro wrap llega con otra texObjId (aurora no reenlaza una id y versión ya enlazadas y el muestreador
//    sale del GXTexObj_ del enlace: lib/gx/texture.cpp resolve_sampled_textures, lib/gfx/texture.cpp get_descriptor).
// 2) Con max_lod de más y min_lod > max_lod, lo que aurora usaría para crear la textura y el muestreador es válido en WebGPU
//    (mip_count <= 1 + log2(máx(ancho, alto)) y min_lod <= max_lod); si no, Dawn da un error de validación y aurora hace FATAL.
uint32_t niveles_webgpu(uint32_t w, uint32_t h) {
  uint32_t lim = 1, d = w > h ? w : h;
  while ((d >>= 1) != 0) lim++;
  return lim;
}

void prueba_muestreador_lod() {
  GxTrad t;
  pr_ram_llenar(ram);
  gxtrad_iniciar(&t, sumidero, nullptr);
  t.arrays_exactos = 1; // RKO (05/11/26 19:02) — T7.14 (B): tamaños exactos (el redondeo lo prueba test_gxtrad)
  fifo.n = 0;
  pr_cp(&fifo, 0x50, 1u << 9), pr_cp(&fifo, 0x60, 0), pr_cp(&fifo, 0x71, 0);
  pr_bp(&fifo, 0x80, 4u << 5);
  pr_bp(&fifo, 0x88, 7u | (7u << 10) | (6u << 20));
  pr_bp(&fifo, 0x94, 0x3000 >> 5);
  pr_dib(&fifo, 0xB8, 1, 1), pr16(&fifo, 0);
  pr_bp(&fifo, 0x80, (4u << 5) | 1u | (1u << 2)); // REPEAT
  pr_dib(&fifo, 0xB8, 1, 1), pr16(&fifo, 0);
  salida.clear();
  COMPROBAR(gxtrad_frame(&t, fifo.b, fifo.n, &vista) == GXDEC_OK);
  reiniciar_aurora();
  procesar(salida);
  const auto& s0 = aurora::gx::g_gxState.loadedTextures[0];
  COMPROBAR(s0.texObjId == 2 && s0.wrap_s() == GX_REPEAT && s0.data == ram + 0x3000);

  fifo.n = 0;
  pr_bp(&fifo, 0x81, 6u << 5);
  pr_bp(&fifo, 0x85, (160u << 8) | 48u); // max_lod 10, min_lod 3
  pr_bp(&fifo, 0x89, 7u | (7u << 10) | (1u << 20));
  pr_bp(&fifo, 0x95, 0x3400 >> 5);
  pr_dib(&fifo, 0xB8, 1, 1), pr16(&fifo, 0);
  salida.clear();
  COMPROBAR(gxtrad_frame(&t, fifo.b, fifo.n, &vista) == GXDEC_OK);
  procesar(salida);
  const auto& s1 = aurora::gx::g_gxState.loadedTextures[1];
  COMPROBAR(s1.has_mips() && s1.mip_count() == 4 && s1.mip_count() <= niveles_webgpu(s1.width(), s1.height()));
  COMPROBAR(s1.min_lod() <= s1.max_lod());

  fifo.n = 0;
  pr_bp(&fifo, 0x85, (16u << 8) | 64u); // min_lod 4 > max_lod 1
  pr_dib(&fifo, 0xB8, 1, 1), pr16(&fifo, 0);
  salida.clear();
  COMPROBAR(gxtrad_frame(&t, fifo.b, fifo.n, &vista) == GXDEC_OK);
  procesar(salida);
  COMPROBAR(s1.mip_count() == 2 && s1.min_lod() <= s1.max_lod());
  COMPROBAR(t.es.dec.r.bp[0x85] == ((16u << 8) | 64u)); // el registro de gxdec no cambia
  gxtrad_cerrar(&t);
}

void prueba_fuzz() {
  uint64_t s = UINT64_C(0xA0A0C0DE);
  uint32_t dibujos = 0, bytes = 0, errores_gxdec = 0;
  for (uint32_t k = 0; k < 600; k++) {
    GxTrad t;
    pr_ram_llenar(ram);
    if (k % 3 == 2) {
      pr_fifo_completa(&fifo, ram);
      const uint32_t m = 1 + pr_azar(&s) % 4;
      for (uint32_t j = 0; j < m; j++) fifo.b[pr_azar(&s) % fifo.n] ^= static_cast<uint8_t>(1u << (pr_azar(&s) % 8));
    } else {
      pr_fifo_azar(&fifo, &s, 40 + pr_azar(&s) % 200);
    }
    gxtrad_iniciar(&t, sumidero, nullptr);
  t.arrays_exactos = 1; // RKO (05/11/26 19:02) — T7.14 (B): tamaños exactos (el redondeo lo prueba test_gxtrad)
    salida.clear();
    if (gxtrad_frame(&t, fifo.b, fifo.n, &vista) != GXDEC_OK) errores_gxdec++;
    reiniciar_aurora();
    procesar(salida);
    dibujos += aurora::gfx::g_testDrawCount;
    bytes += static_cast<uint32_t>(salida.size());
    gxtrad_cerrar(&t);
  }
  std::printf("fuzz: 600 FIFO (%u acaban en error de gxdec), %u dibujos y %u bytes por el procesador de aurora\n",
              errores_gxdec, dibujos, bytes);
  COMPROBAR(dibujos > 1000);
}
// RKO (24/10/26 19:52) — T7.10 (B): el origen del viewport (XF 0x101D/0x101E). El hardware le suma 342 (SDK __GXSetViewport) y aurora
// le resta 340 (regs.cpp xf_load_viewport): gxtrad saca 2,0 menos y el viewport lógico de aurora tiene que ser el del juego,
// con la escritura entera, con un trozo (se reemite entero desde el registro) y al restaurar el estado.
uint32_t bits(float x) { return std::bit_cast<uint32_t>(x); }
void prueba_viewport() {
  GxTrad t;
  const auto& g = aurora::gx::g_gxState;
  // GXSetViewport(16, 8, 256, 192, 0, 1) como el SDK: sx = wd/2, sy = -ht/2, sz y oz con zScale = 16777215
  uint32_t w[6] = {bits(128.f), bits(-96.f), bits(16777215.f), bits(342.f + 16.f + 128.f), bits(342.f + 8.f + 96.f),
                   bits(16777215.f)};
  gxtrad_iniciar(&t, sumidero, nullptr);
  t.arrays_exactos = 1; // RKO (05/11/26 19:02) — T7.14 (B): tamaños exactos (el redondeo lo prueba test_gxtrad)
  fifo.n = 0;
  pr_xf(&fifo, 0x101A, 6, w);
  salida.clear();
  COMPROBAR(gxtrad_frame(&t, fifo.b, fifo.n, &vista) == GXDEC_OK);
  reiniciar_aurora();
  procesar(salida);
  COMPROBAR(g.logicalViewport.left == 16.f && g.logicalViewport.top == 8.f);
  COMPROBAR(g.logicalViewport.width == 256.f && g.logicalViewport.height == 192.f);
  COMPROBAR(g.logicalViewport.znear == 0.f && g.logicalViewport.zfar == 1.f);
  COMPROBAR(t.es.dec.r.xf_reg[0x1D] == w[3] && t.es.dec.r.xf_reg[0x1E] == w[4]); // el registro de gxdec es el del hardware
  // un trozo: solo 0x101D (aurora no lo admite: sale el viewport entero desde el registro)
  const uint32_t ox = bits(342.f + 32.f + 128.f);
  fifo.n = 0;
  pr_xf(&fifo, 0x101D, 1, &ox);
  salida.clear();
  COMPROBAR(gxtrad_frame(&t, fifo.b, fifo.n, &vista) == GXDEC_OK);
  procesar(salida);
  COMPROBAR(g.logicalViewport.left == 32.f && g.logicalViewport.top == 8.f && g.logicalViewport.width == 256.f);
  // al restaurar el estado
  GxRegFile r = t.es.dec.r;
  r.xf_reg[0x1E] = bits(342.f + 40.f + 96.f);
  salida.clear();
  gxtrad_restaurar(&t, &r);
  reiniciar_aurora();
  procesar(salida);
  COMPROBAR(g.logicalViewport.left == 32.f && g.logicalViewport.top == 40.f && g.logicalViewport.height == 192.f);
  gxtrad_cerrar(&t);
}

// 3) El corpus del oráculo de gxdec (tools/gxfifo/corpus.py: casos a mano, dudosos y aleatorios, con su RAM), en una vista de
//    MEM1 (0x01800000 bytes) como gxdec_volcar: cada caso, traducido y procesado por aurora con su estado a cero.
std::vector<uint8_t> leer(const std::string& ruta) {
  std::ifstream f(ruta, std::ios::binary);
  return {std::istreambuf_iterator<char>(f), std::istreambuf_iterator<char>()};
}

void prueba_corpus(const char* dir) {
  constexpr uint32_t kMem1 = 0x01800000u;
  std::vector<uint8_t> mem(kMem1);
  std::ifstream lista(std::string(dir) + "/casos.lst");
  std::string caso;
  uint32_t n = 0, dibujos = 0, errores = 0;
  while (std::getline(lista, caso)) {
    if (caso.empty()) continue;
    const auto fifo_c = leer(std::string(dir) + "/" + caso + ".fifo");
    const auto ram_c = leer(std::string(dir) + "/" + caso + ".ram");
    std::fill(mem.begin(), mem.end(), 0);
    for (size_t p = 0; p + 8 <= ram_c.size();) { // [u32 BE física][u32 BE longitud][bytes]
      const uint32_t dir_f = (uint32_t(ram_c[p]) << 24) | (uint32_t(ram_c[p + 1]) << 16) | (uint32_t(ram_c[p + 2]) << 8) | ram_c[p + 3];
      const uint32_t lon = (uint32_t(ram_c[p + 4]) << 24) | (uint32_t(ram_c[p + 5]) << 16) | (uint32_t(ram_c[p + 6]) << 8) | ram_c[p + 7];
      p += 8;
      if (lon > ram_c.size() - p) break;
      if (dir_f < kMem1 && lon <= kMem1 - dir_f) std::memcpy(mem.data() + dir_f, ram_c.data() + p, lon);
      p += lon;
    }
    GxMemView v{mem.data(), kMem1};
    GxTrad t;
    gxtrad_iniciar(&t, sumidero, nullptr);
  t.arrays_exactos = 1; // RKO (05/11/26 19:02) — T7.14 (B): tamaños exactos (el redondeo lo prueba test_gxtrad)
    salida.clear();
    if (gxtrad_frame(&t, fifo_c.data(), static_cast<uint32_t>(fifo_c.size()), &v) != GXDEC_OK) errores++;
    reiniciar_aurora();
    procesar(salida);
    dibujos += aurora::gfx::g_testDrawCount;
    gxtrad_cerrar(&t);
    n++;
  }
  std::printf("corpus: %u casos (%u acaban en error de gxdec), %u dibujos por el procesador de aurora\n", n, errores, dibujos);
  COMPROBAR(n >= 300);
}
} // namespace

int main(int argc, char** argv) {
  ram = static_cast<uint8_t*>(std::malloc(PR_RAM_TAM));
  vista.base = ram;
  vista.size = PR_RAM_TAM;
  prueba_completa();
  prueba_muestreador_lod(); // RKO (23/10/26 17:51) — T7.5 (R2)
  prueba_viewport();        // RKO (24/10/26 19:52) — T7.10 (B)
  prueba_fuzz();
  if (argc > 1) prueba_corpus(argv[1]);
  std::free(ram);
  if (fallos) {
    std::fprintf(stderr, "test_gxtrad_aurora: %d fallos\n", fallos);
    return 1;
  }
  std::printf("test_gxtrad_aurora: OK\n");
  return 0;
}
