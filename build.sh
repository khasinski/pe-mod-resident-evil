#!/bin/sh
# Builds build/resident-evil.pemod (a WebAssembly file). Needs zig.
set -e
cd "$(dirname "$0")"
mkdir -p build
{
    echo "#define ADDON_VERSION \"$(cat VERSION)\""
    echo "static const char k_notices[] = {"
    od -An -v -tu1 NOTICES.md | awk '{ for (i = 1; i <= NF; i++) printf "%s,", $i; if (NF) print "" }'
    echo "0};"
} > build/notices.h
zig cc -target wasm32-wasi -mexec-model=reactor -std=gnu11 -Oz -s -Wall -Wno-unknown-pragmas -DPE_IMPORT_WORLD=1 -Isdk/host -Isdk/import/core -Isdk/import/world -Ibuild \
    guest/addon.c sdk/import/*/*.c src/*/*.c src/*/world/*.c \
    -o build/resident-evil.pemod -Wl,--gc-sections -Wl,--max-memory=536870912
ls -l build/resident-evil.pemod
