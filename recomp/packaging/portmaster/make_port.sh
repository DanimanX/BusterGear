#!/usr/bin/env bash
# PortMaster port of the packaged build for aarch64 Linux handhelds (SDL2 from the firmware).
#   packaging/portmaster/make_port.sh OUT_DIR
set -euo pipefail
HERE="$(cd "$(dirname "$0")" && pwd)"
SRC="$(cd "$HERE/../.." && pwd)"
OUT="$(mkdir -p "${1:-dist}" && cd "${1:-dist}" && pwd)"
VERSION="$(sed -n 's/^project(BusterGearRecomp VERSION \([0-9.]*\).*/\1/p' "$SRC/CMakeLists.txt")"
ARCH="$(uname -m)"
B="$SRC/build-portmaster"

cmake -S "$SRC" -B "$B" -G Ninja -DCMAKE_BUILD_TYPE=Release -DFH_SDL2=ON -DFH_PACKAGE=ON -DFH_STATIC_CXX=ON
cmake --build "$B" --target bustergear

P="$B/port"
rm -rf "$P"
mkdir -p "$P/bustergear/disc" "$P/bustergear/bios"
cp "$HERE/BusterGear.sh" "$P/"
chmod +x "$P/BusterGear.sh"
install -m755 "$B/bustergear" "$P/bustergear/bustergear.$ARCH"
strip "$P/bustergear/bustergear.$ARCH" || true
cp -r "$SRC/assets" "$P/bustergear/"
cp "$HERE/../README.txt" "$P/bustergear/README.txt"
cp "$HERE/port.json" "$P/bustergear/port.json"
cp "$HERE/../bustergear.png" "$P/bustergear/screenshot.png"
printf 'Keep this file to store settings, save states and disc/ in this folder.\n' > "$P/bustergear/portable.txt"
printf 'Put your Hyper Duel (Japan, T-1809G) .cue/.bin here.\n' > "$P/bustergear/disc/PUT_YOUR_DISC_HERE.txt"
printf 'Optional: your own Saturn BIOS dump (saturn_bios.bin).\n' > "$P/bustergear/bios/PUT_YOUR_BIOS_HERE.txt"
rm -f "$OUT/BusterGear-$VERSION-portmaster.zip"
(cd "$P" && if command -v zip >/dev/null; then zip -qr "$OUT/BusterGear-$VERSION-portmaster.zip" BusterGear.sh bustergear;
            else python3 -c "import shutil; shutil.make_archive('$OUT/BusterGear-$VERSION-portmaster', 'zip', '.')"; fi)
echo "$OUT/BusterGear-$VERSION-portmaster.zip"
