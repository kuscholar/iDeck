#!/bin/bash
# Stage pinned sources for the ARM64EC PE build without editing a checkout.
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
src=$(cd "${DXMT_SOURCE:-$root/dxmt}" && pwd)
tools=$(cd "${DXMT_TOOLCHAINS:-$root/toolchains}" && pwd)
out=${1:?supply a new staging directory}
pin=128b297c6e9a00014408dc68b4c2c2373b5813de
test "$(git -C "$root" rev-parse HEAD:dxmt)" = "$pin"
test -x "$tools/llvm-mingw-20260421-ucrt-macos-universal/bin/arm64ec-w64-mingw32-clang"
mkdir "$out"
out=$(cd "$out" && pwd)
mkdir -p "$out/dxmt" "$out/madeira-d3d12/src/pe"
git -C "$src" archive "$pin" | tar -xf - -C "$out/dxmt"
for path in external/nvapi include/native/directx; do
    rev=$(git -C "$src" rev-parse "$pin:$path")
    mkdir -p "$out/dxmt/$path"
    git -C "$src/$path" archive "$rev" | tar -xf - -C "$out/dxmt/$path"
done
cp "$root/madeira-d3d12/src/pe/madeira_graphics_entry.h" "$out/madeira-d3d12/src/pe/"
ln -s "$tools" "$out/dxmt/toolchains"
cd "$out/dxmt"
git apply --no-index --check "$root/build/dxmt-ios/texture-upload.patch"
git apply --no-index "$root/build/dxmt-ios/texture-upload.patch"
grep -q 'mark_latest_failed' src/dxmt/dxmt_resource_initializer.cpp
