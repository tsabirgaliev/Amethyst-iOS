#!/bin/bash
# Build the tiny JNI helper that registers sdl3_hook.m's SDL3Bridge natives.
# Usage: ./build_sdl3_bridge_reg.sh [output-dylib]
set -euo pipefail
HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
OUT="${1:-$HERE/resources/Frameworks/lwjgl34/libSDL3BridgeReg.dylib}"
BOOTJDK="${BOOTJDK:-$(/usr/libexec/java_home -v 1.8)/bin}"
SDK="$(xcrun --sdk iphoneos --show-sdk-path)"
mkdir -p "$(dirname "$OUT")"
clang -arch arm64 -isysroot "$SDK" -miphoneos-version-min=14.0 \
  -I"$BOOTJDK/../include" -I"$BOOTJDK/../include/darwin" \
  -dynamiclib -o "$OUT" "$HERE/sdl3_bridge_reg.c"
echo "built $OUT"
