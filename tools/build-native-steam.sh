#!/bin/bash
# SPDX-License-Identifier: GPL-3.0-or-later
# iDeck native target. No downloads, provisioning, installs or source checkout changes.
set -euo pipefail
umask 077
[[ $# == 2 ]] || { echo "usage: $0 DroidDeck-iOS-source build-directory" >&2; exit 2; }
upstream=$(cd "$1" && pwd -P)
mkdir -p "$2"
out=$(cd "$2" && pwd -P)
cd "$(dirname "$0")/.."
[[ "$out/" != "$PWD/"* && "$out/" != "$upstream/"* && "$out" != / ]] || exit 2
pin=59ea9b4ab5e0a7c77fd4dde6e756d020215ee4fb
mkdir -p "$out/tmp" "$out/build"
export TMPDIR="$out/tmp" CLANG_MODULE_CACHE_PATH="$out/modules"
export CARGO_TARGET_DIR="$out/objects" IPHONEOS_DEPLOYMENT_TARGET=16.0
# Both input formats build from a disposable tree. Never edit the pinned sources.
work=$(mktemp -d "$TMPDIR/native-source.XXXXXXXX")
if [[ ! -e "$upstream/.git" && -f "$upstream/DROIDDECK.sha256" ]]; then
    python3 -B tools/verify-native-source.py "$upstream" --stage host --output "$work"
    export CARGO_HOME="$work/cargo-home"
else
    [[ "$(git -C "$upstream" rev-parse HEAD)" == "$pin" ]]
    [[ -z $(git -C "$upstream" status --porcelain -- app unlock) ]] ||
        { echo "Use a clean upstream checkout" >&2; exit 1; }
    git -C "$upstream" archive "$pin" app/shell.m app/OwnGames.m unlock | tar -xf - -C "$work"
fi
upstream="$work"
export CARGO_TARGET_AARCH64_APPLE_IOS_RUSTFLAGS="${CARGO_TARGET_AARCH64_APPLE_IOS_RUSTFLAGS:-} --remap-path-prefix=$work=/iDeck"
src=app/NativeSteam
obj="$out/build"
# Apply the iDeck display name to the Rust host and user-facing errors before
# building the shared pairing library. No saved pairing records are touched.
patch="$PWD/$src/Host.patch"
helper_patch="$PWD/$src/HelperTunnel.patch"
(
    cd "$work"
    echo '748eb8eff02ac351ba4a301ddce2d49f443704d70b67ff9b3f28d00782ba7a21  app/shell.m' | shasum -a 256 -c -
    git apply --no-index --whitespace=error "$patch" "$helper_patch"
)
# Do not load development overrides from Documents/.
python3 -B - "$upstream/app/shell.m" "$obj/shell.m" <<'PY'
import pathlib, sys
src, dst = map(pathlib.Path, sys.argv[1:])
text = src.read_text(encoding="utf-8")
text = text[text.index('#import'):]
text = text[:text.index('    NSString *dev = ')] + text[text.index('    run_folder = '):]
text = text[:text.index('        NSString *from = [dev ')] + '        NSString *from = ' + text[text.index('[NSBundle.mainBundle.bundlePath stringByAppendingPathComponent:f]'):]
text = text.replace('note("DroidDeck %s on ', 'note("iDeck %s on ')
text = text.replace('    fprintf(notes,', '    if (!notes) return;\n    fprintf(notes,')
dst.write_text("""// SPDX-License-Identifier: GPL-3.0-only
// Derived from DroidDeck-iOS app/shell.m by Kurt Himebauch and contributors.
// https://github.com/Droid-Deck/DroidDeck-iOS/tree/59ea9b4ab5e0a7c77fd4dde6e756d020215ee4fb
// iDeck 2026-12-30: bundle resources only, identify iDeck, tolerate unavailable log.
""" + text)
PY
target=arm64-apple-ios27.0
cc=(xcrun --sdk iphoneos clang -target "$target" -O2 -Wall -Iapp/Madeira -I"$upstream")
for unit in "$src"/{Scene,Runtime,Unlock,PairingAnnouncement,ValveUpdate,ControlsBridge}.m "$obj/shell.m" "$upstream/app/OwnGames.m"; do
    name=$(basename "$unit" .m)
    "${cc[@]}" -fobjc-arc -c "$unit" -o "$obj/$name.o"
done
"${cc[@]}" -c app/Madeira/rsd_local_port.c -o "$obj/rsd_local_port.o"
swift=(xcrun --sdk iphoneos swiftc -target "$target" -module-cache-path "$out/modules" -swift-version 5)
"${swift[@]}" -module-name IDeckNative -parse-as-library -O -whole-module-optimization \
    -D IDECK_NATIVE_STEAM -import-objc-header "$src/Runtime.h" -emit-object \
    app/Madeira/{SteamUIExperiment,JITNetwork}.swift "$src"/{Launcher,Overlay,LocalTunnel,WireGuardTunnel,spwg}.swift \
    -o "$obj/Launcher.o"
cargo build --offline --locked --release --target aarch64-apple-ios --manifest-path "$upstream/unlock/Cargo.toml"
# Compile the companion with the same locked pairing library as its host.
# The helper source and extension entry point come from DroidDeck-iOS 59ea9b4.
helper_target=arm64-apple-ios16.0
xcrun --sdk iphoneos clang -target "$helper_target" -fobjc-arc -O1 -g0 -Wall \
    -fmacro-prefix-map="$upstream"=/iDeck -fapplication-extension \
    -c "$upstream/unlock/helper.m" -o "$obj/helper.o"
xcrun --sdk iphoneos swiftc -target "$helper_target" -module-cache-path "$out/modules" \
    -swift-version 5 -application-extension -parse-as-library -O -whole-module-optimization \
    -module-name IDeckLocalPeer -D IDECK_TUNNEL_HELPER "$src"/{WireGuardTunnel,spwg}.swift \
    "$obj/helper.o" "$out/objects/aarch64-apple-ios/release/libunlock.a" \
    -framework Foundation -framework Security -framework SystemConfiguration \
    -Xlinker -e -Xlinker _NSExtensionMain -Xlinker -dead_strip -Xlinker -S -Xlinker -x \
    -emit-executable -o "$obj/Unlock"
frameworks=()
for fw in UIKit Foundation CoreFoundation CoreGraphics CoreText QuartzCore Metal IOSurface GameController CoreHaptics AVFAudio AudioToolbox UniformTypeIdentifiers Security SystemConfiguration; do
    frameworks+=(-framework "$fw")
done
"${swift[@]}" -emit-executable -Xlinker -export_dynamic -Xlinker -dead_strip -Xlinker -S -Xlinker -x \
    "$obj"/{Scene,Runtime,Unlock,PairingAnnouncement,ValveUpdate,ControlsBridge,shell,OwnGames,rsd_local_port,Launcher}.o \
    "$out/objects/aarch64-apple-ios/release/libunlock.a" "${frameworks[@]}" -lz -o "$obj/iDeck"
echo "Native host linked at $obj/iDeck"
