#!/bin/bash
# SPDX-License-Identifier: GPL-3.0-only
# Adapted from DroidDeck-iOS build.sh, Kurt Himebauch and contributors.
# https://github.com/Droid-Deck/DroidDeck-iOS/tree/59ea9b4ab5e0a7c77fd4dde6e756d020215ee4fb
# 2026-12-30 iDeck changes: isolated source staging, HUD and window sizing.
set -euo pipefail
umask 077
[[ $# == 2 ]] || { echo "usage: $0 DroidDeck-iOS-source guest-build-directory" >&2; exit 2; }
root=$(cd "$(dirname "$0")/.." && pwd -P)
upstream=$(cd "$1" && pwd -P)
out=$(cd "$2" && pwd -P)
pin=59ea9b4ab5e0a7c77fd4dde6e756d020215ee4fb
[[ "$out/" != "$root/"* && "$out/" != "$upstream/"* && "$out" != / ]]
cd "$out"
export TMPDIR="$out/tmp" CLANG_MODULE_CACHE_PATH="$out/modules"
meter=()
while IFS= read -r object; do
    [[ $object =~ ^build/mango/[a-zA-Z0-9_.-]+\.o$ ]] || exit 1
    meter+=("$out/$object")
done < build/mango/objects.txt
[[ ${#meter[@]} == 20 ]]
shasum -a 256 -c build/mango/objects.sha256 >/dev/null
work=$(mktemp -d "$TMPDIR/presentation.XXXXXXXX")
cd "$work"
if [[ ! -e "$upstream/.git" && -f "$upstream/DROIDDECK.sha256" ]]; then
    python3 -B "$root/tools/verify-native-source.py" "$upstream" --stage presentation --output "$work"
else
    [[ "$(git -C "$upstream" rev-parse HEAD)" == "$pin" ]]
    git -C "$upstream" archive "$pin" app wine/Pads.h | tar -xf -
fi
src="$root/app/NativeSteam"
# Apply only to the staged copy, preserving the verified inputs.
git apply --no-index --whitespace=error "$src/Presentation.patch"
cc=(xcrun --sdk iphoneos clang --target=arm64-apple-ios16.0 -fobjc-arc -O1 -g0 -Wall
    -Wno-incompatible-library-redeclaration -Wno-arc-performSelector-leaks -Wno-unused-command-line-argument
    -Iapp -Iapp/cef -I"$src")
app=()
for f in App CefHost MetalFix ValveLoad Leaks Games Proton Controls Gamescope; do
    "${cc[@]}" -c "app/$f.m" -o "$f.o"
    app+=("$f.o")
done
fw=()
for f in UIKit Foundation CoreFoundation CoreGraphics CoreText QuartzCore Metal IOSurface GameController CoreHaptics AVFAudio AudioToolbox UniformTypeIdentifiers; do
    fw+=(-framework "$f")
done
"${cc[@]}" -dynamiclib -undefined dynamic_lookup -Wl,-adhoc_codesign -Wl,-rpath,@loader_path \
    -Wl,-rpath,@loader_path/links -install_name @rpath/app.dylib "${fw[@]}" "${app[@]}" "${meter[@]}" \
    -lc++ -lz -o app.dylib
mv app.dylib "$out/build/app.dylib"
echo "iDeck presentation layer linked at $out/build/app.dylib"
