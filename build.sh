#!/bin/sh
# Builds resident-evil.wasm. Needs zig.
set -e
cd "$(dirname "$0")"
mkdir -p build
zig cc -target wasm32-wasi -mexec-model=reactor -std=gnu11 -Oz -s -Wall -Wno-unknown-pragmas -DPE_IMPORT_WORLD=0 -Isdk \
    guest/addon.c sdk/*.c src/pe_src_re1/*.c src/pe_src_re2/*.c src/pe_src_re3/*.c src/pe_src_dc1/*.c \
    -o build/resident-evil.wasm -Wl,--gc-sections -Wl,--max-memory=536870912
ls -l build/resident-evil.wasm
