#!/usr/bin/env bash
# RKO (26/09/26 10:05) — T4.1: comprobaciones del subconjunto común MWCC/GCC (plan F4).
#  1) gcc -x c -fsyntax-only en cada TU de juego (src/game, src/scon4) y en tests/guest, en modo port.
#  2) Aviso de `long` desnudo en código de juego (32 bits en consola, 64 en x86-64: usar s32/u32).
#  3) tests/guest/gmem_host_test con ASan+UBSan (big-endian, DP/GADDR y aborto fuera de la ventana).
#  4) tests/guest/gmem_mwcc.c con MWCC GC/1.3.2 para G4NJDA y SG4JDA: los bytes de `gmem_sample` son idénticos a
#     los de GCC, y las funciones con macros generan el mismo código que sin ellas (coste cero en el DOL).
#  3b/4b) include/guest/ppcfp.h: host (vectores de hardware de Dolphin) y MWCC (cada macro = su instrucción) (T4.5).
#      T7.12b: también con la fma soft (PPCFP_FMA_SOFT=1) y ppcfp_fma_test (fma soft frente a la de glibc).
#  5) port/ (CMake, UBSan) + ctest: RAM de consola en 0x80000000, carga de los DOL y, si existen dumps/*_entry_mem1.raw
#     (tools/oracle/gdb_dump.py), secciones idénticas al volcado de Dolphin en el entry (RKO 26/09/26 11:05, T4.2).
# Uso: tools/check.sh   (sale con ≠0 si algo falla)
set -u
cd "$(dirname "$0")/.."
OUT=build/check
mkdir -p "$OUT"
fail=0
ok() { printf '  \033[32mOK\033[0m %s\n' "$1"; }
ko() { printf '  \033[31mFALLO\033[0m %s\n' "$1"; fail=1; }

GCC_FLAGS=(-x c -std=gnu11 -DTARGET_PC -Iinclude -Itests/guest -Wall -Wextra -Werror=implicit-function-declaration
           -Werror=int-conversion -Werror=incompatible-pointer-types)

echo "[1] gcc -fsyntax-only (modo port)"
mapfile -t TUS < <(find src/game src/scon4 tests/guest -name '*.c' 2>/dev/null | grep -v '_mwcc\.c$' | sort)
n=0
for f in "${TUS[@]}"; do
    if gcc "${GCC_FLAGS[@]}" -fsyntax-only "$f" 2>"$OUT/syntax.log"; then n=$((n + 1)); else ko "$f"; cat "$OUT/syntax.log"; fi
done
ok "$n/${#TUS[@]} TU"

echo "[2] long desnudo en código de juego"
if hits=$(grep -rnwE 'long' src/game src/scon4 2>/dev/null | grep -vE 'long long|//.*long|/\*.*long'); [ -n "$hits" ]; then
    printf '  \033[33mAVISO\033[0m usar s32/u32 en vez de long:\n%s\n' "$hits"
else
    ok "ninguno"
fi

echo "[3] test de gmem.h en el host (ASan+UBSan)"
if gcc -std=gnu11 -O1 -g -Wall -Wextra -fsanitize=address,undefined -fno-sanitize-recover=all -Iinclude -Itests/guest \
       tests/guest/gmem_host_test.c -o "$OUT/gmem_host_test" && "$OUT/gmem_host_test" >/dev/null; then
    ok "gmem_host_test"
else
    ko "gmem_host_test"
fi

echo "[3b] coma flotante de Gekko (ppcfp.h) en el host"
if gcc -std=gnu11 -O1 -ffp-contract=off -Wall -Wextra -fsanitize=undefined -fno-sanitize-recover=all -Iinclude \
       -Itests/guest tests/guest/ppcfp_host_test.c port/src/os/ppcfp_fma.c -lm -o "$OUT/ppcfp_host_test" && "$OUT/ppcfp_host_test" >/dev/null; then
    ok "ppcfp_host_test"
else
    ko "ppcfp_host_test"
fi
# RKO (07/11/26 12:41) — T7.12b (B): la fma soft de ppcfp.h (PPCFP_FMA_SOFT, la de la Vita): las mismas pruebas con ella y
# ppcfp_fma_test (2 M de casos por NI contra la fma de glibc, en los dos modos; hash fijado en ppcfp_vectors.h)
# RKO (26/11/26 16:32) — T9.4 (B): O3: ppcfp_fma_soft ya no está en la cabecera sino en port/src/os/ppcfp_fma.c (extern, una sola): se compila con ellas
if gcc -std=gnu11 -O1 -ffp-contract=off -Wall -Wextra -fsanitize=undefined -fno-sanitize-recover=all -DPPCFP_FMA_SOFT=1 \
       -Iinclude -Itests/guest tests/guest/ppcfp_host_test.c port/src/os/ppcfp_fma.c -lm -o "$OUT/ppcfp_host_test_soft" \
       && "$OUT/ppcfp_host_test_soft" >/dev/null; then
    ok "ppcfp_host_test con PPCFP_FMA_SOFT=1"
else
    ko "ppcfp_host_test con PPCFP_FMA_SOFT=1"
fi
for m in 0 1; do
    if gcc -std=gnu11 -O2 -ffp-contract=off -Wall -Wextra -Werror -DPPCFP_FMA_SOFT=$m -Iinclude -Itests/guest \
           tests/guest/ppcfp_fma_test.c port/src/os/ppcfp_fma.c -lm -o "$OUT/ppcfp_fma_test$m" && "$OUT/ppcfp_fma_test$m" >"$OUT/ppcfp_fma_test$m.log"; then
        ok "ppcfp_fma_test (PPCFP_FMA_SOFT=$m): fma soft = fma de glibc"
    else
        ko "ppcfp_fma_test (PPCFP_FMA_SOFT=$m)"; tail -15 "$OUT/ppcfp_fma_test$m.log"
    fi
done
# RKO (27/11/26 07:32) — T9.5 (A): O4: el camino rápido de la fma de doble frente a ppcfp_fma_lenta (2·10^6 casos, mitad con FTZ+DAZ del host) y sus
# mutantes (PPCFP_O4_MUTANTE=1..7: sin redondeo a impar, impar hacia arriba, sin prefiltro, prefiltro relajado abajo/arriba, sin el error del producto,
# Fast2Sum), que tienen que salir DISTINTOS
O4F=(-std=gnu11 -O2 -ffp-contract=off -Wall -Wextra -DPPCFP_FMA_SOFT=1 -Iinclude -Iport/tests port/tests/test_ppcfp_o4.c port/tests/ppcfp_o4_fuzz.c
     port/src/os/ppcfp_fma.c -lm)
if gcc "${O4F[@]}" -Werror -o "$OUT/ppcfp_o4" && "$OUT/ppcfp_o4" 2000000 >"$OUT/ppcfp_o4.log" 2>&1; then
    ok "ppcfp_o4: camino rápido de la fma = ppcfp_fma_lenta"
else
    ko "ppcfp_o4"; tail -15 "$OUT/ppcfp_o4.log"
fi
o4m=""
for m in 1 2 3 4 5 6 7; do
    gcc "${O4F[@]}" -DPPCFP_O4_MUTANTE=$m -o "$OUT/ppcfp_o4_m$m" && ! "$OUT/ppcfp_o4_m$m" 400000 >/dev/null 2>&1 || o4m="$o4m $m"
done
if [ -z "$o4m" ]; then ok "ppcfp_o4: los 7 mutantes salen DISTINTOS"; else ko "ppcfp_o4: mutantes que pasan:$o4m"; fi
# RKO (27/11/26 10:52) — T9.6 (A): [3c] O7: HandleReverb por el lote frente a la vía de siempre (fuzz de 20000 llamadas de 160 muestras, NI 0/1, la zona de RAM de
# consola byte a byte, y el microbanco lento = rápido) en una build suelta (reverb.c + ppcfp_lote.c + stubs, base variable), y sus mutantes
# (MX_O7_MUTANTE=1,2,4,5,6,7: sin el empate, sin el diminuto, sin la guarda de solapes, sin en ≠ sal, sin guardar preDelayPtr, fctiwz sin saturar), que
# tienen que salir DISTINTOS. El 3 (sin la cota 2^100) no se exige: el único NaN que dejaría pasar acaba en fctiwz, y rv_fctiwz da 0x80000000 con
# cualquier NaN (parche 02 de R en T9.6), así que también en ARM sale igual: la cota queda como defensa (demostrada en el comentario de O7).
O7F=(-std=gnu11 -O2 -ffp-contract=off -Wall -Wextra -DPPCFP_FMA_SOFT=1 -DGMEM_BASE_VARIABLE=1 -Iinclude -Iport/include -Iport/tests -Iport/src
     port/tests/test_mx_o7.c port/tests/mx_o7_fuzz.c port/tests/mx_o7_stubs.c port/src/musyx/reverb.c port/src/os/ppcfp_lote.c -lm)
if gcc "${O7F[@]}" -Werror -o "$OUT/mx_o7" && "$OUT/mx_o7" 20000 >"$OUT/mx_o7.log" 2>&1; then
    ok "mx_o7: HandleReverb por el lote = la vía de siempre"
else
    ko "mx_o7"; tail -15 "$OUT/mx_o7.log"
fi
o7m=""
for m in 1 2 4 5 6 7; do
    gcc "${O7F[@]}" -DMX_O7_MUTANTE=$m -o "$OUT/mx_o7_m$m" && ! "$OUT/mx_o7_m$m" 100000 >/dev/null 2>&1 || o7m="$o7m $m"
done
if [ -z "$o7m" ]; then ok "mx_o7: los 6 mutantes salen DISTINTOS"; else ko "mx_o7: mutantes que pasan:$o7m"; fi

echo "[4] MWCC GC/1.3.2 frente a GCC"
MWCC=(build/tools/wibo build/compilers/GC/1.3.2/mwcceppc.exe -nodefaults -proc gekko -align powerpc -enum int
      -fp hardware -Cpp_exceptions off -O4,p -inline auto -nosyspath -RTTI off -fp_contract on -str reuse -lang=c
      -i include -i libs/dolphin/include -i tests/guest
      -i libs/PowerPC_EABI_Support/MSL/MSL_C/MSL_Common/Include -i libs/PowerPC_EABI_Support/MSL/MSL_C/PPC_EABI/Include
      -i libs/PowerPC_EABI_Support/MSL/MSL_C++/MSL_Common/Include -i libs/PowerPC_EABI_Support/Runtime/Inc)
if [ ! -x build/tools/wibo ] || [ ! -f build/compilers/GC/1.3.2/mwcceppc.exe ]; then
    ko "faltan wibo/compiladores: ejecuta antes 'python3 configure.py && ninja'"
else
    host=$("$OUT/gmem_host_test" dump 2>/dev/null)
    for v in G4NJDA SG4JDA; do
        o="$OUT/gmem_mwcc_$v.o"
        if ! "${MWCC[@]}" "-DVERSION_$v" -c tests/guest/gmem_mwcc.c -o "$o" >"$OUT/mwcc.log" 2>&1; then
            ko "$v: MWCC no compila"; cat "$OUT/mwcc.log"; continue
        fi
        [ "$(python3 tools/elf_sym.py "$o" gmem_sample)" = "$host" ] && ok "$v: layout idéntico a GCC" \
            || ko "$v: gmem_sample distinto de GCC"
        [ "$(python3 tools/elf_sym.py "$o" with_macros without_macros)" = "igual" ] && ok "$v: macros sin coste" \
            || ko "$v: las macros cambian el código"
    done
    if "${MWCC[@]}" -c tests/guest/ppcfp_mwcc.c -o "$OUT/ppcfp_mwcc.o" >"$OUT/mwcc.log" 2>&1 \
       && python3 tools/check_ppcfp_mwcc.py "$OUT/ppcfp_mwcc.o" >"$OUT/ppcfp.log"; then
        ok "ppcfp.h en MWCC: cada macro genera su instrucción de Gekko"
    else
        ko "ppcfp.h en MWCC"; cat "$OUT/mwcc.log" "$OUT/ppcfp.log"
    fi
fi

echo "[5] port: guestmem + dolload (UBSan) + ctest"
if cmake -S port -B build/port -DSCON4_UBSAN=ON >"$OUT/cmake.log" 2>&1 && cmake --build build/port >>"$OUT/cmake.log" 2>&1; then
    if ctest --test-dir build/port --output-on-failure >"$OUT/ctest.log" 2>&1; then
        ok "ctest ($(grep -c 'Passed' "$OUT/ctest.log") pruebas; volcados: $(ls dumps/*_entry_mem1.raw 2>/dev/null | wc -l))"
    else
        ko "ctest"; tail -20 "$OUT/ctest.log"
    fi
else
    ko "compilación del port"; tail -20 "$OUT/cmake.log"
fi

# RKO (27/09/26 12:40) — T5.26: globales del DOL con valor inicial leídas como escalar desnudo (el port lee big-endian)
echo "[6] globales escalares del DOL (gf32/gs32…)"
if python3 tools/check_dolscalars.py >"$OUT/dolscalars.log" 2>&1; then
    ok "sin escalares desnudos de datos inicializados"
else
    ko "escalares desnudos"; head -20 "$OUT/dolscalars.log"
fi

# RKO (30/09/26 21:48) — T5.44b: intérprete Gekko (tools/ppcdiff) y validación diferencial de humo
echo "[7] ppcdiff: intérprete + humo (fn_80030E48, SEQ_RegCMD1)"
if gcc -std=gnu11 -O2 -g -DTARGET_PC -Iinclude -Iport/include -Ibuild/port-linux-gcc/gen -ffp-contract=off -fwrapv \
       -fno-strict-aliasing -fPIC tools/ppcdiff/ppc_interp.c tools/ppcdiff/test_interp.c -no-pie \
       build/port-linux-gcc/gen/dolsyms.ld -Lbuild/port-linux-gcc -lscon4_os -Wl,--whole-archive -lscon4_gen \
       -Wl,--no-whole-archive -lscon4_guest -lm -o build/ppcdiff_test_interp >"$OUT/ppcdiff.log" 2>&1 &&
   build/ppcdiff_test_interp orig/G4NJDA/G4NJDA.iso >>"$OUT/ppcdiff.log" 2>&1; then
    ok "intérprete ($(grep -o '[0-9]* comprobaciones' "$OUT/ppcdiff.log" | tail -1))"
else
    ko "intérprete"; tail -20 "$OUT/ppcdiff.log"
fi
for f in fn_80030E48 SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi; do
    if python3 tools/ppcdiff.py $f --cases 300 >"$OUT/ppcdiff_$f.log" 2>&1 && grep -q "DISTINTOS 0 " "$OUT/ppcdiff_$f.log"; then
        ok "ppcdiff $f"
    else
        ko "ppcdiff $f"; tail -10 "$OUT/ppcdiff_$f.log"
    fi
done

# RKO (10/10/26 10:07) — T5.58: prototipos entre TU del port (tools/protoxtu.py): un llamador que declara a mano un tipo distinto
# del de la definición (puntero frente a dirección de consola, void frente a valor) solo se notaba en ejecución
echo "[8] prototipos entre TU (protoxtu --check)"
if python3 tools/protoxtu.py --check -j 3 >"$OUT/protoxtu.log" 2>&1; then
    ok "sin desajustes ALTA/MEDIA entre TU"
else
    ko "desajustes de prototipos entre TU"; head -30 "$OUT/protoxtu.log"
fi

# RKO (18/11/26 21:54) — T8.9 (orq): los tipos de MusyX del port (port/include/musyx/mx_tipos.h, generados) campo a campo frente a MWCC
echo "[9] cabeceras de MusyX: mx_tipos.h generado y frente a MWCC (tools/musyx/cabeceras.py)"
cp port/include/musyx/mx_tipos.h "$OUT/mx_tipos.antes.h"
if python3 tools/musyx/cabeceras.py sonda "$OUT/musyx_sonda" >"$OUT/musyx_sonda.log" 2>&1; then
    if cmp -s port/include/musyx/mx_tipos.h "$OUT/mx_tipos.antes.h"; then ok "$(tail -1 "$OUT/musyx_sonda.log")"
    else ko "mx_tipos.h no está al día (regenerar con cabeceras.py generar)"; cp "$OUT/mx_tipos.antes.h" port/include/musyx/mx_tipos.h; fi
else
    ko "sonda de MusyX"; tail -10 "$OUT/musyx_sonda.log"
fi

# RKO (24/11/26 20:49) — T8.27 (R): scalar_storage_order con el compilador: el gcc 14.2 y el gcc 10.3 del Steam Runtime 3 compilan MAL DISC_STRUCT
# (fn_800BC8A8, PSMTXConcat) sin avisos; tests/guest/sso_test.c a -O2 con gcc y con cada compilador de SSO_CC (los que se puedan ejecutar aquí)
echo "[10] scalar_storage_order del compilador (tests/guest/sso_test.c)"
# RKO (25/11/26 20:15) — T9.1 (B): un SSO_CC CRUZADO (otra -dumpmachine que el gcc del PC: el gcc de VitaSDK, p. ej.
# SSO_CC=~/vitasdk/bin/arm-vita-eabi-gcc) no se puede ejecutar aquí: se compila con las opciones de los 3 presets de la Vita
# (port/CMakePresets.json: vita -O2 Thumb, vita-o3 -O3 Thumb, vita-arm -O2 ARM) y tools/vita/sso_asm.py mira el asm con su objdump
# (SSO_OBJDUMP, o el de al lado: …-gcc → …-objdump): cargas big-endian con rev antes de usarse y la matriz guardada con rev. Solo ARM.
# La prueba que EJECUTA ese código es la autoprueba «sso» del banco (port/src/vita/banco_sso.c) en la Vita y en Vita3K.
# RKO (27/11/26 10:34) — T9.6 (B): O6 renombra los presets (vita -O3 Thumb, vita-o2 -O2 Thumb, vita-o3a -O3 ARM): + «-O3 -marm» (se quedan las
# de antes: -O2 ARM es la de T9.1)
maq=$(gcc -dumpmachine)
for cc in gcc ${SSO_CC:-}; do
    maq_cc=$("$cc" -dumpmachine 2>/dev/null)
    if [[ $maq_cc != "$maq" ]]; then
        if [[ $maq_cc != arm* ]]; then ko "$cc: compilador cruzado de «$maq_cc»: la prueba de asm solo sabe ARM"; continue; fi
        od=${SSO_OBJDUMP:-${cc%gcc*}objdump}
        for v in "-O2 -mthumb" "-O3 -mthumb" "-O2 -marm" "-O3 -marm"; do
            # shellcheck disable=SC2086 # $v son dos opciones
            if "$cc" -std=gnu11 $v -mcpu=cortex-a9 -mfpu=neon -mfloat-abi=hard -DTARGET_PC -Iinclude -Wall -Wextra -ffp-contract=off \
                -fwrapv -fno-strict-aliasing -c tests/guest/sso_test.c -o "$OUT/sso_cruzado.o" 2>"$OUT/sso.log" &&
                python3 -I tools/vita/sso_asm.py "$od" "$OUT/sso_cruzado.o" >>"$OUT/sso.log" 2>&1; then
                ok "$cc ($("$cc" -dumpfullversion 2>/dev/null), $v, cruzado: asm): DISC_STRUCT bien"
            else
                ko "$cc ($v, cruzado): scalar_storage_order mal o no reconocido en el asm (no sirve para el C del juego sin mirarlo)"; cat "$OUT/sso.log"
            fi
        done
        continue
    fi
    if "$cc" -std=gnu11 -O2 -DTARGET_PC -Iinclude -Wall -Wextra -ffp-contract=off -fwrapv -fno-strict-aliasing \
        tests/guest/sso_test.c -o "$OUT/sso_test" 2>"$OUT/sso.log" && "$OUT/sso_test" >>"$OUT/sso.log" 2>&1; then
        ok "$cc ($("$cc" -dumpfullversion 2>/dev/null)): DISC_STRUCT bien"
    else
        ko "$cc: compila mal scalar_storage_order (no sirve para el C del juego)"; cat "$OUT/sso.log"
    fi
done

# RKO (11/12/26 06:42) — T9.18b (B): la newlib de VitaSDK no conoce %zu/%zd/%zx (escribe «zu», descoloca los argumentos y un %s detrás
# puede leer basura: T8.25, T9.2). Prohibido en port/src/vita/: un literal de cadena (algo entre comillas en la línea) con %[opciones]z<tipo>.
# Los comentarios que lo nombran sin comillas no cuentan. En lo compartido con el PC se usa %lu con conversión (EO_LIN en entreno_opciones.cpp).
echo "[11] %z (size_t) en printf de port/src/vita/"
if hits=$(grep -rnE '"[^"]*%[-+ #0-9.*]*z[diouxXn]' port/src/vita --include='*.c' --include='*.cpp' --include='*.h' 2>/dev/null); [ -n "$hits" ]; then
    ko "%z en port/src/vita/ (usar %lu con (unsigned long)):"; printf '%s\n' "$hits"
else
    ok "ninguno"
fi

[ $fail = 0 ] && echo "check.sh: OK" || echo "check.sh: FALLOS"
exit $fail
