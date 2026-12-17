#!/bin/bash

# Build raylib from source to match the local compiler/glibc
# This replaces the prebuilt libraylib.a with one compiled on this system,
# avoiding the __isoc23_* symbol mismatch.

set -e

SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
LIBS_DIR="$SCRIPT_DIR/libs/raylib"
TMP_DIR="/tmp/raylib-build-$$"
RAYLIB_TAG="${1:-master}"  # Optional: pass a tag/branch as argument (e.g. 5.5)

echo "=== Building raylib from source (tag/branch: $RAYLIB_TAG) ==="

# Check dependencies
echo "Checking dependencies..."
for pkg in build-essential git cmake libx11-dev libxrandr-dev libxinerama-dev libxcursor-dev libxi-dev; do
    if ! dpkg -s "$pkg" &>/dev/null; then
        echo "ERROR: $pkg is not installed. Run:"
        echo "  sudo apt install build-essential git cmake libx11-dev libxrandr-dev libxinerama-dev libxcursor-dev libxi-dev"
        exit 1
    fi
done
echo "All dependencies found."

# Clone
echo "Cloning raylib..."
git clone --depth 1 --branch "$RAYLIB_TAG" https://github.com/raysan5/raylib.git "$TMP_DIR"

# Build
echo "Building..."
cd "$TMP_DIR/src"
make PLATFORM=PLATFORM_DESKTOP \
     GRAPHICS=GRAPHICS_API_OPENGL_33 \
     CC=gcc \
     -j"$(nproc)"

# Back up existing
echo "Backing up old libraylib.a..."
mv "$LIBS_DIR/libraylib.a" "$LIBS_DIR/libraylib.a.bak" 2>/dev/null || true

# Copy outputs
echo "Installing..."
cp "$TMP_DIR/src/libraylib.a" "$LIBS_DIR/libraylib.a"
cp "$TMP_DIR/src/raylib.h" "$LIBS_DIR/raylib.h"
cp "$TMP_DIR/src/raymath.h" "$LIBS_DIR/raymath.h"
cp "$TMP_DIR/src/rlgl.h" "$LIBS_DIR/rlgl.h"

# Verify no __isoc23 references
if nm "$LIBS_DIR/libraylib.a" 2>/dev/null | grep -q __isoc23; then
    echo "WARNING: __isoc23 symbols still present - your GCC/glibc may be too new"
else
    echo "OK: No __isoc23 symbols found"
fi

# Cleanup
rm -rf "$TMP_DIR"

echo ""
echo "=== Done ==="
echo "libraylib.a rebuilt with $(gcc --version | head -1)"
echo ""
echo "You can now remove the compat shim:"
echo "  rm src/glibc_compat.c"
echo "  # Then remove 'src/glibc_compat.c' from SOURCES in config.sh"
echo "  # And change LANGUAGES back to CXX in CMakeLists.txt.in"
