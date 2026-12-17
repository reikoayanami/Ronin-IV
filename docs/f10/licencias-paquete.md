<!-- RKO (11/12/26 21:58) — F10, adelanto de Linux para el paquete (T10.13): las licencias de lo que trae el Dawn de Windows -->
# Paquete de Windows: licencias de las DLL de Dawn

El `dawn-windows-amd64.tar.gz` fijado en `port/src/gfx/CMakeLists.txt` trae tres DLL. Además, Dawn está compilado con MSVC y pide su runtime.

| Fichero | Qué es | Licencia | ¿Se puede meter en el zip? |
|---|---|---|---|
| `webgpu_dawn.dll` | Dawn (fork encounter/dawn de google/dawn) | BSD-3 de los autores de Dawn y Tint, más las de sus dependencias, todas en su `LICENSE` («Files: *» y siguientes) | **Sí**, con su `LICENSE` entero en el zip y la fila en `docs/PROVENANCE.md` |
| `dxcompiler.dll` 1.9.0.1 | DXC, el compilador de HLSL de Microsoft, de código abierto | LLVM Release License (NCSA) y MIT (`LICENSE-LLVM.txt`, `LICENCE-MIT.txt` de la release de DXC) | **Sí**, con sus licencias |
| `dxil.dll` 1.8.2502.11 | El firmador de DXIL de Microsoft, cerrado y con firma de Microsoft | Microsoft Software License Terms, «DirectX Shader Compiler» (`LICENSE-MS.txt`): es «distributable code» | Lo permite, con condiciones (abajo) |
| runtime de Visual C++ (`MSVCP140`, `VCRUNTIME140`, `VCRUNTIME140_1`, `MSVCP140_ATOMIC_WAIT`) | lo pide `webgpu_dawn.dll` | licencia de Visual Studio (redistribuible) | Lo permite, con condiciones |

Lo comprobé con la release oficial v1.9.2609 de DXC (`dxc_2026_09_29.zip`).

## Las condiciones de Microsoft para `dxil.dll`
Quien la redistribuye tiene que:
- añadir funcionalidad principal significativa;
- hacer que los usuarios acepten términos que protejan a Microsoft al menos tanto como su licencia;
- indemnizar a Microsoft;
- no usar sus marcas.

## El choque con la GPL
El port es **GPL-3.0-or-later**. Una DLL cerrada cargada en el mismo proceso no es una «biblioteca del sistema» en el sentido de la GPLv3
(no viene con Windows ni con el compilador con el que se compila el port, que es GCC). Meter `dxil.dll` y el runtime de MSVC en el zip, junto
al `.exe` GPL, es dudoso. Pedir a los usuarios que acepten términos de Microsoft también choca con la GPL (no se pueden añadir restricciones).

**No es una decisión técnica: la decide el usuario en T10.13.** Opciones:
1. **No redistribuir nada de Microsoft (recomendada).** El runtime de Visual C++ lo instala cada usuario con el instalador oficial de
   Microsoft (o ya lo tiene: casi todos los juegos lo instalan). Para el dibujo, elegir un backend que no necesite `dxil.dll`: Vulkan en
   Windows, o D3D12 con el compilador de shaders del sistema (`d3dcompiler_47.dll`, que sí es de Windows). **Hay que probarlo en T10.5-6**
   (Windows): arrancar sin `dxcompiler.dll` ni `dxil.dll` junto al `.exe` y ver qué backend abre y si la imagen sale igual.
2. **Excepción en la licencia del port:** el autor del código propio añade a la GPL un permiso para enlazar con esas DLL. Solo cubre el
   código propio. Lo de terceros con GPL (`docs/PROVENANCE.md`) habría que revisarlo una a una.
3. **Redistribuir tal cual:** es lo que hacen muchos proyectos, pero con el choque de arriba sin resolver.
