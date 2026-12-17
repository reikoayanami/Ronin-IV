/* RKO (28/11/26 21:08) — T9.10a (A): gxtev, la DESCRIPCIÓN DEL MATERIAL de GX (TEV, texgens, canales y luces) y su REFERENCIA EN C, para el backend de
 * la Vita (ADR 008, filas T9.10a/b/c y «Imagen: backend propio sobre vitaGL», punto «Sombreadores»: un IR del TEV que genera CG y GLSL ES).
 * Cuelga de gxdec (el registro, GxRegFile) y nada más: ni aurora, ni gxtrad, ni gxestado. C99 puro, solo libc (memset/memcmp/memcpy, sqrtf y
 * exp2f de libm); compila con VitaSDK (-std=c99 -pedantic -Wall -Wextra) sin avisos; nada de %zu. Hay que compilarlo con -ffp-contract=off
 * (las banderas del port: port/CMakeLists.txt, add_compile_options): la referencia de coma flotante está escrita operación a operación.
 *
 * QUÉ HAY:
 *  - gxtev_describir: del registro (GxRegFile) y del banco de registros de color/konst (GxTevBanco, abajo) a un GxTevDesc normalizado:
 *      forma  = lo que cambia el SOMBREADOR (etapas, órdenes, ksel, swaps, alpha compare sin las referencias, tipo de niebla, alfa de destino,
 *               texgens, canales de color): es LA CLAVE de la caché de sombreadores (gxtev_clave + gxtev_forma_igual);
 *      val    = lo que serían UNIFORMES (registros s11 iniciales, konst, referencias del alpha compare, parámetros y color de la niebla, colores
 *               de material y ambiente, las luces usadas, las post-matrices de los texgens usados);
 *      marcas = lo que solo se detecta y se cuenta (decisión del usuario, 28/11/26): TEV indirecto, textura Z, alfa de bump, rarezas. FUERA de
 *               la clave: el sombreador se genera sin ello.
 *    NORMALIZADA: lo que no influye en el resultado va a 0 (etapas ≥ n_etapas, órdenes y swaps de entradas que no se leen, ksel sin KONST,
 *    texgens que ninguna etapa usa, canales que no se leen, componentes de swap que no se miran…). Dos dibujos con la misma forma → el mismo
 *    sombreador; con la misma forma y los mismos val → el mismo píxel y el mismo vértice con las mismas entradas.
 *  - gxtev_pixel: la referencia del PÍXEL con la aritmética ENTERA de GX (abajo, §P).
 *  - gxtev_vertice: la referencia del VÉRTICE (texgens, canales y luces) en coma flotante de 32 bits (abajo, §V). No hay hardware para
 *    compararla: la verdad es la semántica escrita aquí (con su fuente), y B la reimplementa desde los registros crudos (port/tests/gxtev_ref.c).
 *
 * FUENTES (cada regla de abajo lleva la suya): YAGCD (registros BP/XF del TEV y de la XF); el SDK (libs/dolphin/src/gx/GXTev.c, GXLight.c,
 * GXPixel.c, GXAttr.c, GXBump.c; y el C real del port en port/src/os/gx/gx_tev.c, gx_light.c, gx_pixel.c, gx_attr.c, gx_bump.c, que escriben
 * los bits); el generador WGSL de aurora (build/port-linux-gcc-ventana/_deps/aurora-src/lib/gx/shader.cpp y regs.cpp; MIT, solo citado); de
 * Dolphin, solo la descripción de la aritmética entera del TEV (VideoCommon/PixelShaderGen y el renderizador por software, sin código).
 *
 * ============================================================ LOS REGISTROS ============================================================
 * BP 0x00 genMode: bits 0-3 texgens, 4-6 canales de color, 10-13 etapas − 1, 16-18 etapas indirectas (gx_tev.c GXSetNumTevStages, gx_light.c
 *   GXSetNumChans, gx_attr.c GXSetNumTexGens, gx_bump.c GXSetNumIndStages).
 * BP 0x10 + s IND_CMD de la etapa s: 0-1 etapa ind., 2-3 formato, 4-6 bias, 7-8 alfa de bump, 9-12 matriz, 13-15 wrap s, 16-18 wrap t, 19
 *   utc_lod, 20 add_prev (gx_bump.c GXSetTevIndirect). Solo se MARCA (abajo).
 * BP 0x28 + s/2 TREF: etapa par bits 0-2 mapa, 3-5 coordenada, 6 textura activa, 7-9 canal; impar 12-14, 15-17, 18, 19-21 (gx_tev.c
 *   GXSetTevOrder; el canal con la tabla c2r del SDK {0,1,0,1,0,1,7,5,6}: 0 COLOR0A0, 1 COLOR1A1, 5 ALPHA_BUMP, 6 ALPHA_BUMPN, 7 cero).
 * BP 0xC0 + 2s color de la etapa s: d 0-3, c 4-7, b 8-11, a 12-15, bias 16-17, op 18, clamp 19, escala 20-21, destino 22-23.
 * BP 0xC1 + 2s alfa: swap ras 0-1, swap tex 2-3, d 4-6, c 7-9, b 10-12, a 13-15, bias 16-17, op 18, clamp 19, escala 20-21, destino 22-23
 *   (gx_tev.c GXSetTevColorIn/AlphaIn, gx_tev_op —con op > 1 (comparación) el SDK pone bias = 3 y escala = op >> 1—, GXSetTevSwapMode).
 * BP 0xE0 + 2i (RA) y 0xE1 + 2i (BG), i = 0-3: bit 23 = 0 registro i (0 PREV, 1 C0, 2 C1, 3 C2), rojo/azul bits 0-10 y alfa/verde 12-22 con
 *   signo (11 bits); bit 23 = 1 konst Ki, rojo/azul 0-7, alfa/verde 12-19 (gx_tev.c GXSetTevColor, GXSetTevColorS10, GXSetTevKColor; aurora
 *   regs.cpp bp_tev_reg). Comparten dirección: GxRegFile.bp[] solo guarda la última escritura → GxTevBanco.
 * BP 0xE8 rango de la niebla: 0-9 centro + 342, 10 activo; 0xE9-0xED k[2j] bits 0-11, k[2j+1] 12-23 (gx_pixel.c GXSetFogRangeAdj).
 * BP 0xEE a (bits 0-10 mantisa, 11-18 exponente, 19 signo), 0xEF b_m (0-23), 0xF0 b_s (0-4), 0xF1 c (como a) + 20 ortográfica + 21-23 tipo,
 *   0xF2 color (r 16-23, g 8-15, b 0-7) (gx_pixel.c GXSetFog; aurora regs.cpp decode_fog_float: f32 = s<<31 | e<<23 | m<<12).
 * BP 0xF3 alpha compare: ref0 0-7, ref1 8-15, comp0 16-18, comp1 19-21, op 22-23 (gx_tev.c GXSetAlphaCompare).
 * BP 0xF4/0xF5 textura Z: 0xF5 bits 2-3 op (0 = apagada) (gx_tev.c GXSetZTexture). Solo se MARCA.
 * BP 0xF6 + 2t / 0xF7 + 2t (t = 0-3): tabla de swap t (rojo 0-1 y verde 2-3 / azul 0-1 y alfa 2-3) y ksel: 0xF6 + j bits 4-8 kcsel y 9-13
 *   kasel de la etapa 2j, 14-18 y 19-23 de la 2j + 1 (gx_tev.c GXSetTevSwapModeTable, gx_tev_ksel).
 * BP 0x42 cmode1: alfa de destino bits 0-7, activo bit 8 (gx_pixel.c GXSetDstAlpha).
 * XF 0x1009 canales; 0x100A/B ambiente 0/1 y 0x100C/D material 0/1 (r 24-31, g 16-23, b 8-15, a 0-7); 0x100E COLOR0, 0x100F COLOR1, 0x1010
 *   ALPHA0, 0x1011 ALPHA1: bit 0 material del vértice, 1 luz, 2-5 luces 0-3, 6 ambiente del vértice, 7-8 difusa, 9 = (atenuación ≠ NONE), 10 =
 *   (atenuación ≠ SPEC), 11-14 luces 4-7 (gx_light.c GXSetChanCtrl, gx_chan_color; aurora regs.cpp xf_chan_ctrl).
 * XF 0x1012 bit 0: matrices de después de la transformación (dual tex) activas (gxpaq.h, GxPaqEstado.hay_post; YAGCD).
 * XF 0x103F texgens; 0x1040 + n: bit 1 proyección (1 = 3×4, STQ), 2 forma de entrada (1 = ABC1), 4-6 tipo (0 normal, 1 emboss, 2 SRTG de
 *   COLOR0, 3 SRTG de COLOR1), 7-11 fila de origen (0 posición, 1 normal, 2 colores, 3 binormal, 4 tangente, 5-12 TEX0-7), 12-14 origen del
 *   emboss, 15-17 luz del emboss; 0x1050 + n: 0-5 post-matriz (fila de XF 0x500: palabra 0x500 + 4·fila), 8 normalizar (gx_attr.c
 *   GXSetTexCoordGen2; aurora regs.cpp xf_texgen, xf_post_mtx).
 * XF 0x600 + 16·i luz i: palabra 3 color (r en el byte alto), 4-6 a0-a2 (ángulo), 7-9 k0-k2 (distancia), 10-12 posición, 13-15 dirección
 *   (gx_light.c GXLoadLightObjImm: tres ceros, el color y los 12 floats tal cual).
 *
 * ============================================================ §P EL PÍXEL ============================================================
 * Entradas (GxTevPixEnt): el texel de cada etapa tal como sale del muestreo (RGBA8, ANTES del swap), los dos colores rasterizados (RGBA8:
 * COLOR0A0, COLOR1A1), z (24 bits) y la columna x del EFB.
 * P1 Registros: PREV, C0, C1, C2 empiezan cada píxel con su valor del banco (s11: −1024..1023). Konst: RGBA8 del banco.
 * P2 Entradas de color (4 bits; GXEnum GX_CC_*): 0 PREV.rgb 1 PREV.aaa 2 C0.rgb 3 C0.aaa 4 C1.rgb 5 C1.aaa 6 C2.rgb 7 C2.aaa 8 TEXC 9 TEXA
 *    10 RASC 11 RASA 12 ONE = 255 13 HALF = 128 14 KONST 15 ZERO. De alfa (3 bits; GX_CA_*): 0 PREV.a 1 C0.a 2 C1.a 3 C2.a 4 TEXA 5 RASA 6 KONST
 *    7 ZERO. (ONE y HALF como el TEV entero de Dolphin: 255 y 128.)
 * P3 Swap (BP 0xC1 + 2s bits 0-3 y tablas de 0xF6-0xFD; aurora shader.cpp color_arg_reg: sampled.{swap.r swap.g swap.b} y .{swap.a}):
 *    TEXC = (t[sw.r], t[sw.g], t[sw.b]), TEXA = t[sw.a] con sw = tabla swap_tex; lo mismo RASC/RASA con el color rasterizado y swap_ras.
 * P4 Textura apagada en el orden (TREF bit «activa» = 0): TEXC = TEXA = 255 (aurora shader.cpp, GX_TEXMAP_NULL → vec3f(1.0)).
 *    Canal: 0 → COLOR0A0, 1 → COLOR1A1; 7 → 0 (aurora: GX_COLOR_ZERO → 0); 5/6 (alfa de bump: viene del TEV indirecto, que no se dibuja,
 *    decisión del usuario) → 0 y marcado; 2-4 (no los da el SDK) → 0 y marcado.
 * P5 KONST: kcsel 0-7 = 255, 223, 191, 159, 128, 96, 64, 32 (fracciones 8/8 … 1/8 del TEV entero de Dolphin; GXEnum GX_TEV_KCSEL_1…1_8),
 *    8-11 → 0 (reservados), 12-15 Ki.rgb, 16-19 Ki.rrr, 20-23 Ki.ggg, 24-27 Ki.bbb, 28-31 Ki.aaa (i = sel & 3). kasel: 0-7 las mismas
 *    fracciones, 8-15 → 0, 16-19 Ki.r, 20-23 Ki.g, 24-27 Ki.b, 28-31 Ki.a.
 * P6 Fórmula (por componente; Dolphin, descripción del TEV entero; la forma «d + lerp(a,b,c)·± + bias, ×escala» es la de aurora tev_op):
 *    A = a & 255, B = b & 255, C = c & 255 (las entradas a, b, c se toman de 8 bits: lo que pasa de 255 o es negativo se envuelve, como
 *    aurora tev_overflow); D = d (s11 entero).
 *    Con bias ≠ 3:  C' = C + (C >> 7);  L = A·(256 − C') + B·C';  L = L·2^izq;  L = L + (escala = 3 ? 0 : (op ? 127 : 128));  L = L >> 8;
 *                   si op (resta) L = −L;  R = (D + B0)·2^izq + L;  R = R >> der  (desplazamiento aritmético: hacia −∞)
 *                   con izq = {0, 1, 2, 0}[escala], der = {0, 0, 0, 1}[escala], B0 = {0, +128, −128}[bias].
 *    Con bias = 3 (comparación), modo = escala·2 + op; R = D + (cond ? C : 0) con cond (A y B de la ETAPA, ya enmascarados a 8 bits):
 *      color: 0 R8_GT A.r > B.r  1 R8_EQ A.r = B.r  2 GR16_GT (A.g·256 + A.r) > (B.g·256 + B.r)  3 GR16_EQ  4 BGR24_GT (A.b·65536 + A.g·256 +
 *             A.r) > (…B)  5 BGR24_EQ  (la misma cond para las tres componentes)  6 RGB8_GT y 7 RGB8_EQ, componente a componente;
 *      alfa:  0-5 igual que el color, con las entradas A y B de COLOR de la misma etapa (aurora shader.cpp: «Packed alpha comparisons use color
 *             A/B»); 6 A8_GT A.a > B.a; 7 A8_EQ.
 *    Clamp: si clamp, R a [0, 255]; si no, a [−1024, 1023] (s11). Se escribe en el registro destino (0 PREV, 1 C0, 2 C1, 3 C2): .rgb el
 *    color y .a el alfa. Las dos mitades de una etapa leen los registros de ANTES de la etapa.
 * P7 Salida del TEV: el .rgb del destino de color y el .a del destino de alfa de la ÚLTIMA etapa (aurora shader.cpp, «prev = lastStage
 *    outReg»), cada componente & 255 (aurora tev_overflow_vec4f sobre prev).
 * P8 Alpha compare (aurora shader.cpp alpha_compare; GXEnum GXCompare/GXAlphaOp) sobre ese alfa: comp 0 NEVER 1 LESS (a < ref) 2 EQUAL 3
 *    LEQUAL 4 GREATER 5 NEQUAL 6 GEQUAL 7 ALWAYS; op 0 AND 1 OR 2 XOR 3 XNOR; descartado = !(comp0 op comp1). El rgba se calcula igual.
 * P9 Niebla (tipo = BP 0xF1 bits 21-23: 0 sin niebla, 2 LIN, 4 EXP, 5 EXP2, 6 REVEXP, 7 REVEXP2; 1 y 3 no son del SDK → sin niebla y
 *    marcados; GXEnum GXFogType). En f32, operación a operación:
 *      a, c = f32 de BP 0xEE / 0xF1;  bm = BP 0xEF & 0xFFFFFF;  bs = BP 0xF0 & 31;
 *      perspectiva (bit 20 = 0): den = (float)((int32_t)bm − (int32_t)(z >> bs));  ze = (a · 16777216.0f) / den;
 *      ortográfica (bit 20 = 1): ze = (a · (float)z) / 16777216.0f;
 *        (gx_pixel.c GXSetFog: a = A/2^(B_expn+1), bm = B_mant·2^23 y bs = B_expn + 1, así que A/(B − z) = a·2^24/(bm − z·2^24/2^bs))
 *      rango (BP 0xE8 bit 10): centro = (BP 0xE8 & 0x3FF) − 342; d = |x − centro|; i = d >> 5; f = d & 31; con k[−1] = 256 y k[i ≥ 10] = k[9]:
 *        kb = k[i − 1], ka = k[i]; kf = kb·(32 − f) + ka·f; ze = ze · ((float)kf / 8192.0f)
 *        (la tabla del SDK, GXInitFogAdjTable: k[i] = 256·sqrt(1 + (x_i/near)²) a 32·(i + 1) píxeles del centro; aquí interpolada; Dolphin
 *        lo aproxima de otra forma: sin hardware, es la semántica escrita);
 *      g = ze − c; si !(g > 0) g = 0; si g > 1 g = 1;   (un NaN da 0)
 *      LIN fz = g; EXP fz = 1 − exp2f(−8·g); EXP2 fz = 1 − exp2f((−8·g)·g); REVEXP fz = exp2f(−8·(1 − g)); REVEXP2 h = 1 − g, fz = exp2f((−8·h)·h)
 *        (aurora shader.cpp, «Perspective fog», las cinco funciones);
 *      q = (int32_t)(fz·256.0f + 0.5f) recortado a [0, 256];  rgb = (rgb·(256 − q) + color·q) >> 8  (el alfa no cambia).
 * P10 Alfa de destino (BP 0x42 bit 8): alfa_efb = el alfa de BP 0x42 bits 0-7; si no está activo, rgba[3]. (El formato de píxel y la
 *    escritura de alfa son del PE: 10c.)
 * Orden: P1-P7, P8 (descartado), P9 (rgb), P10.
 *
 * ============================================================ §V EL VÉRTICE ============================================================
 * f32 (lo que hace la XF), -ffp-contract=off. Notación: mat·v por filas = ((m[r][0]·x + m[r][1]·y) + m[r][2]·z) + m[r][3]·w; dot(u, v) =
 * (u0·v0 + u1·v1) + u2·v2; norm(v) = v/sqrtf(dot(v, v)) componente a componente (división, no por el inverso), y v tal cual si
 * !(dot(v, v) > 0); byte → float = (float)b / 255.0f; sat(x): si !(x > 0) 0, si x > 1 1. (aurora shader.cpp lighting_func y el bloque de
 * texgens; precisión: la de f32 IEEE con redondeo al par; el A9 de la Vita con VFP en modo IEEE da lo mismo; no hay hardware de GX con
 * el que medir la XF real, que según YAGCD también es de 32 bits.)
 * V1 P = m_pos · (pos, 1) (posición de vista). N0 = m_nrm · nrm (3×3); N = norm(N0) si dot(N0, N0) > 1e-10f, si no N0 (aurora: «select(nrm_tmp,
 *    normalize(nrm_tmp), dot > 1e-10)»). T = m_nrm · tan, B = m_nrm · bin (sin normalizar; aurora bump_tan/bump_bin).
 * V2 Canal c (0 COLOR0 → .rgb del color c, 2 ALPHA0 → .a del color 0, etc.; XF 0x100E + c), por componente j:
 *      mat = bit 0 ? clr[j] del vértice : material (XF 0x100C + c%2); sin luz (bit 1 = 0): sal = mat.
 *      con luz: amb = bit 6 ? clr del vértice : ambiente (XF 0x100A + c%2); s = amb; por cada luz i (0-7) de la máscara, en orden:
 *        L = lpos − P; d2 = dot(L, L); d = sqrtf(d2); L = (d2 > 0) ? L/d (componente a componente) : L;
 *        atenuación (v = bit 9 + 2·bit 10: 1 SPEC, 3 SPOT, 0 y 2 NONE; aurora regs.cpp xf_chan_ctrl; v = 0 no lo da el SDK, se marca):
 *          NONE: at = 1;
 *          SPOT: cs = dot(L, ldir); si !(cs > 0) cs = 0; ca = (a0 + a1·cs) + a2·(cs·cs); da = (k0 + k1·d) + k2·d2; at = ca/da; si !(at > 0) at = 0;
 *          SPEC: t = (dot(N, L) >= 0) ? dot(N, ldir) : 0; si !(t > 0) t = 0; ca = (a0 + a1·t) + a2·(t·t);
 *                kk = (difusa ≠ NONE) ? norm(k0, k1, k2) : (k0, k1, k2); da = (kk0 + kk1·t) + kk2·(t·t); at = ca/da; si !(at > 0) at = 0;
 *          (aurora lighting_func, GX_AF_SPOT y GX_AF_SPEC; «ldir» = las palabras 13-15 de la luz);
 *        difusa (bits 7-8; GXEnum GX_DF_*): 0 NONE df = 1; 1 SIGN df = dot(L, N); 2 CLAMP df = dot(L, N), si !(df > 0) df = 0; 3 → como NONE
 *          y marcado;
 *        s = s + (at·df)·lc[j] (lc = color de la luz, byte → float);
 *      sal = mat·sat(s).
 *    Los colores de salida: clr[c] = (COLORc.r, .g, .b, ALPHAc.a); un canal que ninguna etapa ni ningún SRTG usa sale a 0.
 * V3 Texgen n (en orden 0-7; solo los usados: los que lee una etapa con textura, más los orígenes de sus emboss; los demás salen a 0):
 *    tipo 0 (normal): fila → (a, b, c): 0 pos, 1 nrm, 3 bin, 4 tan (los del vértice), 5-12 (s, t, 1) de TEXk; 2 y ≥ 13 → (0, 0, 0)
 *      marcado; v = (a, b, forma ? c : 1, 1); con proyección (s, t, q) = M · v con las tres filas de m_tex[n]; sin ella s, t con las dos
 *      primeras filas y q = 1 (aurora: «tc_tmp.z = 1.0» con MTX2x4).
 *    tipo 2/3 (SRTG): (s, t, q) = (clr[0 o 1].r, .g, 1) con los colores YA calculados en V2 (floats, antes de cuantizar) (aurora: tc = out.cc0).
 *    tipo 1 (emboss): (s, t, q) = (s_e + dot(Le, T), t_e + dot(Le, B), 1), e = origen (bits 12-14: lo que lleve el texgen e en ese momento, 0
 *      si e ≥ n), Le = norm(lpos − P) de la luz del emboss (bits 15-17); sin normalizar ni post-matriz (aurora: bump_ldir, out.tex = tc_e_proj
 *      + (dot(ldir, tan), dot(ldir, bin))).
 *    Tipos 4-7 (no los da el SDK): como el 0 y marcados.
 *    Post (XF 0x1012 bit 0 y tipo ≠ 1; YAGCD «dual texture transform»): si normalizar (XF 0x1050 + n bit 8), (s, t, q) = norm(s, t, q); luego
 *      (s, t, q) = Post · (s, t, q, 1) con las tres filas de XF 0x500 + 4·fila. Sin XF 0x1012, ni normalización ni post-matriz (aurora las
 *      aplica siempre: aquí se sigue el hardware).
 *
 * ============================================================ LA FORMA (LA CLAVE) ============================================================
 * Todo uint8_t (sin relleno ni orden de bytes: el hash es estable entre plataformas). Normalización, regla a regla:
 *   etapas ≥ n_etapas a 0; por etapa: los campos de color y alfa tal cual; kcsel si una entrada de color es KONST, kasel si una de alfa lo es (los reservados, kcsel 8-11 y kasel 8-15, todos a 8)
 *   (si no, 0); lee_tex = alguna entrada TEXC/TEXA → tex = bit activa, texmap/texcoord si tex (si no 0); swap_tex si tex (con la textura
 *   apagada todo es 255); lee_ras = alguna RASC/RASA → canal = 0/1 si el código es 0/1, 7 si da cero (2-7); si no lee, canal 0; swap_ras solo
 *   con canal 0/1. Tablas de swap: solo las componentes que se miran (TEXC/RASC → r, g, b de su tabla; TEXA/RASA → a), el resto 0.
 *   Alpha compare: comp0, comp1, op tal cual. Niebla: tipo (1, 3 → 0); ortográfica y rango solo con niebla. Alfa de destino: el bit.
 *   Texgens usados (V3) con lo que su tipo mira (forma solo en tipo 0 con filas fuera de 5-12; proyección solo en tipo 0; fila solo en tipo 0;
 *   emb_* solo en tipo 1; post y normalizar solo con tipo ≠ 1 y XF 0x1012; normalizar solo con post); los demás a 0. Canales (COLOR0/1,
 *   ALPHA0/1) que se miran (por P3 según el swap, y COLORc por un SRTG): mat_vtx, luz; con luz amb_vtx, difusa, atenuación (0 NONE, 1 SPEC,
 *   3 SPOT; v = 0 y 2 → 0) y la máscara; los demás a 0. NO van en la forma (son valores o entradas): las matrices de los texgens (por vértice),
 *   el índice de la post-matriz (su valor va en val), los colores, las luces, las referencias.
 */
#ifndef SCON4_GFX_GXTEV_H
#define SCON4_GFX_GXTEV_H

#include <stdint.h>
#include <stddef.h>

#include "gxdec.h"

#ifdef __cplusplus
extern "C" {
#endif

#define GXTEV_NETAPAS 16u
#define GXTEV_NTEXGEN 8u

/* la sombra de BP 0xE0-0xE7 (los 24 bits de cada escritura): registros (bit 23 = 0) y konst (bit 23 = 1) */
typedef struct GxTevBanco {
    uint32_t ra[4], bg[4];   /* registro i: BP 0xE0 + 2i (rojo, alfa) y 0xE1 + 2i (azul, verde) */
    uint32_t kra[4], kbg[4]; /* konst i */
} GxTevBanco;
/* desde un registro (inicial): cada bp[0xE0 + j] a su sitio según su bit 23; lo otro a 0 */
void gxtev_banco_iniciar(GxTevBanco* k, const GxRegFile* r);
/* en cada escritura BP 0xE0-0xE7 (reg y GxCmd.valor); otro reg no hace nada */
void gxtev_banco_bp(GxTevBanco* k, unsigned reg, uint32_t valor);

typedef struct GxTevEtapa {
    uint8_t c_a, c_b, c_c, c_d, c_op, c_bias, c_esc, c_clamp, c_dest; /* color (BP 0xC0 + 2s) */
    uint8_t a_a, a_b, a_c, a_d, a_op, a_bias, a_esc, a_clamp, a_dest; /* alfa (BP 0xC1 + 2s) */
    uint8_t swap_ras, swap_tex;                                       /* tablas 0-3 */
    uint8_t kcsel, kasel;                                             /* 0-31 */
    uint8_t tex, texmap, texcoord;                                    /* tex = 1: la etapa muestrea texmap con texcoord */
    uint8_t canal;                                                    /* 0 COLOR0A0, 1 COLOR1A1, 7 cero */
} GxTevEtapa;

typedef struct GxTevTexgen {
    uint8_t usado;
    uint8_t tipo;            /* 0 normal, 1 emboss, 2 SRTG COLOR0, 3 SRTG COLOR1 */
    uint8_t proy, forma, fila;
    uint8_t emb_src, emb_luz;
    uint8_t post, normalizar;
} GxTevTexgen;

typedef struct GxTevCanal {  /* 0 COLOR0, 1 COLOR1, 2 ALPHA0, 3 ALPHA1 */
    uint8_t usado, mat_vtx, luz, amb_vtx, difusa, atenuacion, luces;
} GxTevCanal;

typedef struct GxTevForma {
    uint8_t n_etapas;                  /* 1-16 */
    uint8_t ac_comp0, ac_comp1, ac_op; /* alpha compare */
    uint8_t niebla, niebla_orto, niebla_rango;
    uint8_t dst_alfa;
    uint8_t swap[4][4];                /* tablas de swap (r, g, b, a: 0-3) */
    GxTevCanal canal[4];
    GxTevTexgen tg[GXTEV_NTEXGEN];
    GxTevEtapa etapa[GXTEV_NETAPAS];   /* al final: el hash recorre solo hasta etapa[n_etapas − 1] (las demás son 0) */
} GxTevForma;

typedef struct GxTevLuz {
    uint8_t color[4];
    float a[3], k[3], pos[3], dir[3];
} GxTevLuz;

typedef struct GxTevValores {
    int16_t reg[4][4];                 /* PREV, C0, C1, C2: RGBA s11 (registros que alguna etapa lee; los demás 0) */
    uint8_t kon[4][4];                 /* K0-K3 RGBA8 (las referidas por un ksel; las demás 0) */
    uint8_t ac_ref0, ac_ref1;          /* 0 con comparación NEVER/ALWAYS */
    uint8_t dst_alfa;
    uint8_t niebla_color[3];
    float niebla_a, niebla_c;
    uint32_t niebla_bm, niebla_bs;
    int32_t niebla_centro;
    uint16_t niebla_k[10];
    uint8_t mat[2][4], amb[2][4];      /* XF 0x100C/D y 0x100A/B por componente (rgb del COLORc, a del ALPHAc), solo lo que se lee */
    GxTevLuz luz[8];                   /* las de las máscaras de los canales con luz y las de los emboss; las demás 0 */
    float post[GXTEV_NTEXGEN][12];     /* post-matriz de cada texgen que la usa (3×4 por filas); si no, 0 */
} GxTevValores;

/* marcas (fuera de la clave) */
enum {
    GXTEV_M_IND = 1u << 0,      /* alguna etapa con TEV indirecto (ind_etapas) o etapas indirectas en genMode */
    GXTEV_M_ZTEX = 1u << 1,     /* textura Z activa (BP 0xF5 op ≠ 0) */
    GXTEV_M_BUMP = 1u << 2,     /* una etapa lee el canal ALPHA_BUMP/BUMPN (5/6) */
    GXTEV_M_RARO = 1u << 3      /* algo que el SDK no produce: canal 2-4, tipo de niebla 1/3, texgen de tipo 4-7 o fila sin definir,
                                 * difusa 3, atenuación v = 0, texcoord de un texgen ≥ XF 0x103F, canal ≥ XF 0x1009 */
};

typedef struct GxTevDesc {
    GxTevForma forma;
    GxTevValores val;
    uint32_t marcas;
    uint16_t ind_etapas;   /* etapas < n_etapas con BP 0x10 + s con efecto (matriz, wrap, add_prev o alfa de bump ≠ 0) */
    uint8_t n_ind;         /* genMode bits 16-18 */
} GxTevDesc;

void gxtev_describir(const GxRegFile* r, const GxTevBanco* k, GxTevDesc* d);
/* hash estable de 64 bits de d->forma (FNV-1a de 64 sobre sus bytes hasta la última etapa) */
uint64_t gxtev_clave(const GxTevDesc* d);
/* 1 si las dos formas son iguales (memcmp) */
int gxtev_forma_igual(const GxTevDesc* x, const GxTevDesc* y);

/* ---- el píxel (§P) ---- */
typedef struct GxTevPixEnt {
    uint8_t tex[GXTEV_NETAPAS][4]; /* texel de cada etapa, antes del swap */
    uint8_t ras[2][4];             /* COLOR0A0, COLOR1A1 */
    uint32_t z;                    /* 24 bits */
    int32_t x;                     /* columna del EFB */
} GxTevPixEnt;
typedef struct GxTevPixSal {
    uint8_t rgba[4];
    uint8_t descartado;
    uint8_t alfa_efb;
} GxTevPixSal;
void gxtev_pixel(const GxTevDesc* d, const GxTevPixEnt* e, GxTevPixSal* s);

/* ---- el vértice (§V) ---- */
typedef struct GxTevVtxEnt {
    float pos[3], nrm[3], bin[3], tan[3];
    uint8_t clr[2][4];
    float tex[8][2];
    float m_pos[12], m_nrm[9], m_tex[GXTEV_NTEXGEN][12]; /* por valor: 3×4 por filas, la normal 3×3 */
} GxTevVtxEnt;
typedef struct GxTevVtxSal {
    float pos[3], nrm[3];
    float clr[2][4];
    float tex[GXTEV_NTEXGEN][3];
} GxTevVtxSal;
void gxtev_vertice(const GxTevDesc* d, const GxTevVtxEnt* e, GxTevVtxSal* s);

/* volcado legible de la forma, los valores y las marcas (una línea por cosa, con «\n»); devuelve lo que escribiría (como snprintf) */
int gxtev_texto(const GxTevDesc* d, char* out, size_t n);

/* RKO (02/12/26 19:08) — T9.10b (A): la MEMO de describir (pendiente de T9.10a: describir en cada lote cuesta 1,3-1,8 ms por frame en la Vita).
 * Guarda una FOTO de los registros que lee gxtev_describir y solo vuelve a describir si cambia algo de ella:
 *   BP 0x00, 0x10-0x1F, 0x28-0x2F, 0x42, 0xC0-0xDF, 0xE8-0xFD; XF 0x1009-0x1012, 0x103F, 0x1040-0x1047, 0x1050-0x1057; el GxTevBanco entero;
 *   y, si todo eso es igual (así las luces y las post-matrices usadas son las mismas), las palabras de XF que la descripción anterior copió en
 *   val: las 12 de cada post-matriz usada (XF 0x500 + 4·fila) y las palabras 3-15 de cada luz usada (XF 0x600 + 16·i), comparadas bit a bit.
 * Es todo lo que lee gxtev_describir (gxtev.c): misma foto ⇒ el mismo GxTevDesc byte a byte (lo prueban test_gxsomb con mutaciones de una
 * palabra y gxsomb_medir en las .dff). GXTEV_MEMO_ENT entradas (19:18: los lotes alternan materiales A, B, A, B…), la última acertada primero,
 * se reemplazan en rueda. El puntero devuelto vale hasta la siguiente llamada que describa; si es el mismo que el de la llamada anterior y
 * nueva = 0, la descripción es la misma y el backend puede saltarse la clave y los uniformes. */
#define GXTEV_MEMO_N 123u
#define GXTEV_MEMO_ENT 8u
typedef struct GxTevMemoEnt {
    uint32_t foto[GXTEV_MEMO_N];
    GxTevDesc d;
} GxTevMemoEnt;
typedef struct GxTevMemo {
    GxTevMemoEnt e[GXTEV_MEMO_ENT];
    uint8_t n, ultima, sig;       /* entradas llenas, la última devuelta, la siguiente a reemplazar */
    uint32_t describe, reutiliza; /* cuentas */
} GxTevMemo;
void gxtev_memo_iniciar(GxTevMemo* m);
/* el GxTevDesc de (r, k): el de una entrada con la misma foto (y las mismas palabras de XF); si no hay, gxtev_describir en una entrada.
 * *nueva (si no es NULL) = 1 si describió */
const GxTevDesc* gxtev_describir_memo(GxTevMemo* m, const GxRegFile* r, const GxTevBanco* k, int* nueva);

#ifdef __cplusplus
}
#endif
#endif
