#!/bin/bash
# Builds Windows-compatible raylib static library using MinGW-w64 cross-compiler
# Required: sudo apt install mingw-w64
#
# Usage:
#   ./setup-windows-libs.sh           # Build with GLFW backend (default)
#   ./setup-windows-libs.sh -w        # Build with native Win32 backend
#   ./setup-windows-libs.sh --glfw    # Build with GLFW backend (explicit)

set -e

SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
RAYLIB_SRC_DIR="/tmp/raylib-src"
RAYLIB_REPO="https://github.com/raysan5/raylib.git"
MINGW_CC="x86_64-w64-mingw32-gcc"
MINGW_AR="x86_64-w64-mingw32-ar"

# Backend selection: glfw (default) or win32
BACKEND="glfw"
if [ "$1" == "-w" ] || [ "$1" == "--win32" ]; then
    BACKEND="win32"
elif [ "$1" == "--glfw" ]; then
    BACKEND="glfw"
fi

if ! command -v $MINGW_CC &> /dev/null; then
    echo "Error: MinGW-w64 compiler not found"
    echo "Install with: sudo apt install mingw-w64"
    exit 1
fi

echo "=== Building raylib for Windows (MinGW-w64) ==="

if [ ! -d "$RAYLIB_SRC_DIR" ]; then
    echo "Downloading raylib source..."
    git clone --depth 1 "$RAYLIB_REPO" "$RAYLIB_SRC_DIR"
else
    echo "Updating raylib source..."
    cd "$RAYLIB_SRC_DIR" && git pull
fi

cd "$RAYLIB_SRC_DIR/src"

echo "Building static library (backend: $BACKEND)..."
make clean 2>/dev/null || true

if [ "$BACKEND" == "win32" ]; then
    make PLATFORM=PLATFORM_DESKTOP_WIN32 \
         OS=Windows_NT \
         CC=$MINGW_CC \
         AR=$MINGW_AR \
         RAYLIB_LIBTYPE=STATIC \
         RAYLIB_BUILD_MODE=RELEASE \
         -j$(nproc)
else
    make PLATFORM=PLATFORM_DESKTOP \
         OS=Windows_NT \
         CC=$MINGW_CC \
         AR=$MINGW_AR \
         RAYLIB_LIBTYPE=STATIC \
         RAYLIB_BUILD_MODE=RELEASE \
         -j$(nproc)
fi

cp libraylib.a "$SCRIPT_DIR/libs/raylib/libraylib-mingw.a"

echo "Done! Library saved to libs/raylib/libraylib-mingw.a"
echo "Size: $(du -h "$SCRIPT_DIR/libs/raylib/libraylib-mingw.a" | cut -f1)"
