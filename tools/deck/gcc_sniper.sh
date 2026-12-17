#!/usr/bin/env bash
# RKO (24/11/26 20:20) — T8.27 (B): compila GCC 16.2.0 (C y C++) DENTRO del contenedor del Steam Runtime 3 «sniper» para la build portable.
# Por qué: el gcc 14.2 del SDK de sniper (y su gcc 10) compilan MAL scalar_storage_order («DISC_STRUCT», gmem.h), que el C del juego
# usa en todas partes: en src/game/code_800bba48.c fn_800BC8A8 la prueba de U32AT(foe, 0x138) & 0x02000000 / & 2 sale sin bswap y con
# las constantes cruzadas (gcc 10: PSMTXConcat de port/src/os/mtx.c guarda los bytes al revés) y el lockstep se separa (modo_historia
# f8373). Con la misma versión mayor que EtrOS (gcc 16) el código sale como en el PC. El compilador solo vive en SAL/gcc16 (no se
# empaqueta); enlaza con las GMP/MPFR/MPC/ISL del SDK y su libstdc++.a/libgcc.a van en estático en scon4-core (excepción de GCC).
# No se llama a mano: dentro_sniper.sh lo lanza si falta SAL/gcc16/bin/gcc (fuente: SAL/fuentes/gcc-16.2.0, del tarball de GNU con su
# firma comprobada por construir.sh). Sin bootstrap (un solo paso con el gcc 14 del SDK), sin multilib, sin sanitizers ni NLS.
set -euo pipefail
: "${SAL:?}"
F=$SAL/fuentes/gcc-16.2.0 O=$SAL/gcc16-build P=$SAL/gcc16
[[ -x $P/bin/gcc ]] && { echo "gcc_sniper.sh: ya está ($($P/bin/gcc --version | head -1))"; exit 0; }
mkdir -p "$O"
cd "$O"
if [[ ! -f Makefile ]]; then
    CC=gcc-14 CXX=g++-14 "$F/configure" --prefix="$P" --disable-bootstrap --enable-languages=c,c++ --disable-multilib --disable-nls \
        --disable-libsanitizer --disable-libgomp --disable-libitm --disable-libvtv --disable-libssp --disable-libquadmath \
        --enable-checking=release --with-system-zlib --with-pkgversion="scon4 T8.27 sniper" > "$SAL/gcc16-configurar.log" 2>&1
fi
make -j"${JOBS:-6}" > "$SAL/gcc16-compilar.log" 2>&1 || { tail -30 "$SAL/gcc16-compilar.log"; exit 1; }
make install > "$SAL/gcc16-instalar.log" 2>&1
echo "gcc_sniper.sh: $($P/bin/gcc --version | head -1)"
