#!/bin/bash
# SPDX-License-Identifier: GPL-3.0-or-later
# Madeira Converter Exception: see LICENSE-EXCEPTION.md
# Build the native Steam overlay using Kurt Himebauch and contributors'
# DroidDeck-iOS 0.3.22 app/mangohud/build.sh, including its compile flags
# and object order. See app/NativeSteam/PROVENANCE.md and Notices/.
set -euo pipefail
umask 077
[[ $# == 2 ]] || { echo "usage: $0 DroidDeck-iOS-source build-directory" >&2; exit 2; }
upstream=$(cd "$1" && pwd -P)
project=$(cd "$(dirname "$0")/.." && pwd -P)
out=$(python3 -B -c 'import os,sys; print(os.path.realpath(sys.argv[1]))' "$2")
[[ "$out/" != "$project/"* && "$out/" != "$upstream/"* && "$out" != / ]] ||
    { echo "Keep meter artifacts outside both repositories" >&2; exit 2; }
pin=59ea9b4ab5e0a7c77fd4dde6e756d020215ee4fb
mkdir -p "$out/build" "$out/downloads" "$out/tmp"
export TMPDIR="$out/tmp" CLANG_MODULE_CACHE_PATH="$out/modules"
cache="$out/downloads"
work=$(mktemp -d "$TMPDIR/meter.XXXXXXXX")
cd "$work"
offline=0
if [[ ! -e "$upstream/.git" && -f "$upstream/DROIDDECK.sha256" ]]; then
    python3 -B "$project/tools/verify-native-source.py" "$upstream" --stage meter --output "$work"
    offline=1
else
    [[ "$(git -C "$upstream" rev-parse HEAD)" == "$pin" ]] ||
        { echo "Expected DroidDeck-iOS $pin" >&2; exit 1; }
    # Use committed source, even if another experiment has local edits.
    git -C "$upstream" archive "$pin" app/mangohud | tar -xf -
fi

# Called in parallel by the upstream recipe. Check the full compressed
# archive every time, including for offline builds that reuse the cache.
get() {
    local name=${1##*/} archive url expected
    archive="$cache/$name.tar.gz"
    url="https://codeload.github.com/$2/tar.gz/$3"
    case "$name" in
        mangohud)    expected=0bce8b701948da24160992c4b5f110db933b1cd1cb03a11b38ac128c28a6eeda ;;
        imgui)       expected=0eb50fe9aeba1a51f96b5843c7f630a32ed2e9362d693c61b87e4fa870cf826d ;;
        implot)      expected=0aa3ff4fb97e553608e6758e77980eedf01745628fe6c025e647f941ae674127 ;;
        spdlog)      expected=1586508029a7d0670dfcb2d97575dcdc242d3868a259742b69f100801ab4e16b ;;
        vulkan)      expected=5bb77f5d7b460e255a9e51affc00d64354986b55cf577d8eab28529cad01fc80 ;;
        vulkan-util) expected=372eb525103ecb4e3a04d030b2a9778ebc67853bbdc82ce6747de3757d432ad9 ;;
        *) echo "Unknown meter dependency: $name" >&2; return 1 ;;
    esac
    if (( offline )); then
        # The companion contains source subsets, each pinned by the verified
        # manifest. They have different digests from the full upstream archives.
        archive="$work/meter/$name.tar.gz"
        printf '%s  %s\n' "$expected" "$url" > "$name.source"
        mkdir -p "$1"
        tar -xzf "$archive" -C "$1" --strip-components=1
        printf '%s\n' "$3" > "$1/.version"
        return
    fi
    if [[ ! -f "$archive" ]]; then
        curl --fail --silent --show-error --location --retry 2 --max-time 180 \
            --proto '=https' --output "$name.tar.gz" "$url"
        printf '%s  %s.tar.gz\n' "$expected" "$name" | shasum -a 256 -c -
        mv "$name.tar.gz" "$archive"
    fi
    printf '%s  %s.tar.gz\n' "$expected" "$name" > "$name.sha256"
    (cd "$cache" && shasum -a 256 -c "$work/$name.sha256")
    mkdir -p "$1"
    tar -xzf "$archive" -C "$1" --strip-components=1
    printf '%s\n' "$3" > "$1/.version"
    printf '%s  %s\n' "$expected" "$url" > "$name.source"
}
CC=(xcrun --sdk iphoneos clang)
source app/mangohud/build.sh
mango
[[ ${#MANGO[@]} == 20 ]]
printf '%s\n' "${MANGO[@]}" > build/mango/objects.txt
shasum -a 256 "${MANGO[@]}" > build/mango/objects.sha256
cat ./*.source > build/mango/sources.txt
if (( offline )); then
    (cd meter && shasum -a 256 ./*.tar.gz) > build/mango/selected-sources.sha256
else
    cat ./*.sha256 > SHA256SUMS
    mv SHA256SUMS "$cache/SHA256SUMS"
fi
# Publish only a fully built set. Preserve other units under guest/build.
if [[ -e "$out/build/mango" ]]; then
    [[ -f "$out/build/mango/objects.sha256" ]] ||
        { echo "Existing mango directory is not a meter build" >&2; exit 1; }
    mv "$out/build/mango" "$work/previous"
fi
mv build/mango "$out/build/mango"
echo "Native meter objects: $out/build/mango/objects.txt"
