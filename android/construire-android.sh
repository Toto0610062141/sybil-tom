#!/bin/sh
# construire-android.sh TOMC SYSROOT ; SYSROOT = paquets arm64 musl-dev et libgcc-13-dev déballés.
set -e
T=$1; R=$2; D=$(cd "$(dirname "$0")/.." && pwd); L=$R/usr/lib/aarch64-linux-musl; S=$(mktemp -d)
faire() { # dossier source sortie options
  (cd "$D/$1" && "$T" build "$2" -o "$S/hote" --emit-c "$S/m.c")
  clang --target=aarch64-linux-musl -nostdinc -isystem "$R/usr/include/aarch64-linux-musl" -isystem "$(clang -print-resource-dir)/include" \
    -std=c11 -O3 -march=armv8-a -w $4 -Wa,-I"$D/$1" "$S/m.c" "$D/android/embarque.c" \
    -static -nostdlib -fuse-ld=lld -Wl,--wrap=fopen -Wl,-z,max-page-size=16384 -Wl,-s \
    "$L/crt1.o" "$L/crti.o" -Wl,--start-group "$L/libc.a" "$R/usr/lib/gcc/aarch64-linux-gnu/13/libgcc.a" -Wl,--end-group "$L/crtn.o" -o "$D/android/$3"
  # même chose pour PC Linux 64 bits
  clang -std=c11 -O3 -march=x86-64-v3 -w $4 -Wa,-I"$D/$1" "$S/m.c" "$D/android/embarque.c" -Wl,--wrap=fopen -Wl,-s -lm -o "$D/$1/$5"
}
faire sybil main.tom sybil-tom-arm64 -DAVEC_NNUE_TXT sybil-linux-x64
faire moteur-complet moteur-complet.tom moteur-complet-arm64 "" moteur-linux-x64
rm -rf "$S"
