#!/bin/bash
# Raylium build script
set -e

BUILD_DIR="build"
BIN_DIR="bin"

echo "=== Raylium Build ==="

# Check CUDA
if command -v nvcc &>/dev/null; then
    echo "[✓] CUDA: $(nvcc --version | grep release | awk '{print $5}')"
else
    echo "[!] CUDA not found"
fi

mkdir -p "$BUILD_DIR" "$BIN_DIR"
cd "$BUILD_DIR"
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j$(nproc)

echo ""
echo "Build complete! Run: ./bin/raylium --scene cornell_box"
