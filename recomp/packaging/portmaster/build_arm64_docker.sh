#!/usr/bin/env bash
# Cross-compile BusterGear (with full AOT from local disc) for aarch64 Linux handhelds
# (TrimUI Smart Pro / SpruceOS / Anbernic RG34XX / PortMaster, glibc 2.31) using an x86_64
# Debian Bullseye Docker container with multiarch arm64 toolchain (native x86_64 speed).
#
# Usage:
#   sudo recomp/packaging/portmaster/build_arm64_docker.sh [JOBS]
set -euo pipefail

HERE="$(cd "$(dirname "$0")" && pwd)"
ROOT="$(cd "$HERE/../../.." && pwd)"
JOBS="${1:-2}"
DISC_REL="baserom/japan/Hyper Duel (Japan).cue"
IMAGE="bustergear-arm64-bullseye:latest"
OUT_DIR="$ROOT/dist/portmaster-arm64"
BUILD_DIR="recomp/build-portmaster-arm64"

if [ ! -f "$ROOT/$DISC_REL" ]; then
  echo "ERROR: Disc not found at $ROOT/$DISC_REL" >&2
  exit 1
fi

if ! docker image inspect "$IMAGE" >/dev/null 2>&1; then
  echo "[1/3] Building cached Docker image $IMAGE..."
  docker build -t "$IMAGE" - <<'DOCKERFILE'
FROM debian:bullseye
RUN printf 'deb http://archive.debian.org/debian bullseye main\ndeb http://archive.debian.org/debian bullseye-updates main\ndeb http://archive.debian.org/debian-security bullseye-security main\n' > /etc/apt/sources.list \
    && rm -f /etc/apt/sources.list.d/* \
    && dpkg --add-architecture arm64 \
    && apt-get -o Acquire::Check-Valid-Until=false update \
    && apt-get install -y --no-install-recommends \
       crossbuild-essential-arm64 \
       libsdl2-dev:arm64 \
       ninja-build \
       python3 \
       python3-pip \
       zip \
       file \
       ca-certificates \
    && pip3 install --no-cache-dir "cmake>=3.20,<4" \
    && rm -rf /var/lib/apt/lists/*
DOCKERFILE
fi

HOST_UID="${SUDO_UID:-$(id -u)}"
HOST_GID="${SUDO_GID:-$(id -g)}"
echo "[2/3] Cross-compiling aarch64 AOT binary (jobs=$JOBS, peak RAM ~$(($JOBS * 4)) GB)..."
docker run --rm \
  -u "$HOST_UID:$HOST_GID" \
  -v "$ROOT:/w" \
  -w /w \
  "$IMAGE" \
  bash -euc "
    mkdir -p $BUILD_DIR
    cat > $BUILD_DIR/toolchain-arm64.cmake <<'EOF'
set(CMAKE_SYSTEM_NAME Linux)
set(CMAKE_SYSTEM_PROCESSOR aarch64)
set(CMAKE_C_COMPILER aarch64-linux-gnu-gcc)
set(CMAKE_CXX_COMPILER aarch64-linux-gnu-g++)
set(CMAKE_C_FLAGS_INIT \"-mcpu=cortex-a53 -mtune=cortex-a53\")
set(CMAKE_CXX_FLAGS_INIT \"-mcpu=cortex-a53 -mtune=cortex-a53\")
set(CMAKE_FIND_ROOT_PATH /usr/aarch64-linux-gnu /usr/lib/aarch64-linux-gnu)
set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_PACKAGE ONLY)
set(SDL2_DIR /usr/lib/aarch64-linux-gnu/cmake/SDL2)
EOF
    cmake -S recomp -B $BUILD_DIR -G Ninja \
      -DCMAKE_TOOLCHAIN_FILE=/w/$BUILD_DIR/toolchain-arm64.cmake \
      -DCMAKE_BUILD_TYPE=Release \
      -DFH_SDL2=ON \
      -DFH_PACKAGE=ON \
      -DFH_STATIC_CXX=ON \
      -DFH_DISC=\"/w/$DISC_REL\"
    cmake --build $BUILD_DIR --target bustergear -j$JOBS
    file $BUILD_DIR/bustergear
    aarch64-linux-gnu-objdump -T $BUILD_DIR/bustergear | grep -o 'GLIBC_[0-9.]*' | sort -Vu | tail -n 1
    aarch64-linux-gnu-strip -o $BUILD_DIR/bustergear.aarch64 $BUILD_DIR/bustergear
  "

echo "[3/3] Staging PortMaster bundle in $OUT_DIR..."
rm -rf "$OUT_DIR"
mkdir -p "$OUT_DIR/bustergear/disc" "$OUT_DIR/bustergear/bios"
cp "$HERE/BusterGear.sh" "$OUT_DIR/"
chmod +x "$OUT_DIR/BusterGear.sh"
install -m755 "$ROOT/$BUILD_DIR/bustergear.aarch64" "$OUT_DIR/bustergear/bustergear.aarch64"
cp -r "$ROOT/recomp/assets" "$OUT_DIR/bustergear/"
cp "$HERE/../README.txt" "$OUT_DIR/bustergear/README.txt"
cp "$HERE/port.json" "$OUT_DIR/bustergear/port.json"
cp "$HERE/../bustergear.png" "$OUT_DIR/bustergear/screenshot.png"
printf 'Keep this file to store settings, save states and disc/ in this folder.\n' > "$OUT_DIR/bustergear/portable.txt"
chown -R "$HOST_UID:$HOST_GID" "$ROOT/dist" 2>/dev/null || true

echo ""
echo "DONE! Ready to deploy:"
echo "  Binary: $OUT_DIR/bustergear/bustergear.aarch64"
echo "  Bundle: $OUT_DIR/{BusterGear.sh,bustergear/}"
echo "  Disc:   $ROOT/baserom/japan/ (copy into bustergear/disc/ on console)"
