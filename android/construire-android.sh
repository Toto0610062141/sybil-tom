#!/bin/sh
# construire-android.sh TOMC SYSROOT
# SYSROOT = paquets arm64 musl-dev et libgcc-13-dev déballés.
# Produit : android/sybil-tom-arm64 (statique musl, réseau embarqué) et
# sybil-linux-x64 (réseau embarqué). Le compagnon arret.c (canal d'arrêt
# UCI) est lié aux deux binaires.
set -e
T=$1; R=$2; D=$(cd "$(dirname "$0")/.." && pwd); L=$R/usr/lib/aarch64-linux-musl; S=$(mktemp -d)
(cd "$D" && "$T" build main.tom -o "$S/hote" --emit-c "$S/m.c" --link "$D/arret.c")
clang --target=aarch64-linux-musl -nostdinc -isystem "$R/usr/include/aarch64-linux-musl" -isystem "$(clang -print-resource-dir)/include" \
  -std=c11 -O3 -march=armv8-a -w -DAVEC_NNUE_TXT -Wa,-I"$D" "$S/m.c" "$D/android/embarque.c" "$D/arret.c" \
  -static -nostdlib -fuse-ld=lld -Wl,--wrap=fopen -Wl,-z,max-page-size=16384 -Wl,-s \
  "$L/crt1.o" "$L/crti.o" -Wl,--start-group "$L/libc.a" "$R/usr/lib/gcc/aarch64-linux-gnu/13/libgcc.a" -Wl,--end-group "$L/crtn.o" -o "$D/android/sybil-tom-arm64"
clang -std=c11 -O3 -march=x86-64-v3 -w -DAVEC_NNUE_TXT -Wa,-I"$D" "$S/m.c" "$D/android/embarque.c" "$D/arret.c" -Wl,--wrap=fopen -Wl,-s -lm -o "$D/sybil-linux-x64"
rm -rf "$S"
