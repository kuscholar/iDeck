#!/bin/bash
# SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception
# Host loopback only. Cross-compile both ends without deploying a game proxy.
set -euo pipefail
: "${LLVM_MINGW:?Point LLVM_MINGW to the llvm-mingw toolchain}"
cd "$(dirname "$0")/.."
out=${1:?Provide a new private absolute output directory}
[[ "$out" = /* ]]
mkdir -m 700 "$out"
flags=(-Iguest -DIDECK_COMPAT_STEAM_SDK_PROBE=1 -DIDECK_COMPAT_PLAY_QUERY=1 -Wall -Wextra -Werror)
xcrun clang "${flags[@]}" -fsanitize=address,undefined -fno-sanitize-recover=all \
    -Ddlopen=control_dlopen -Ddlclose=control_dlclose -Ddlsym=control_dlsym \
    guest/steam-launch-sdk-observer.c tests/play-query-control.c tests/owned-x64-query.c -o "$out/check"
"$out/check" | tee "$out/results.txt"
xcrun clang -target aarch64-linux-gnu -ffreestanding "${flags[@]}" -O2 \
    -c guest/steam-launch-sdk-observer.c -o "$out/linux-query.o"
"$LLVM_MINGW/bin/x86_64-w64-mingw32-clang" -Iguest -O2 -Wall -Werror -ffreestanding \
    -c tests/owned-x64-query.c -o "$out/windows-query.o"
file "$out/linux-query.o" "$out/windows-query.o"
python3 tools/test-play-sdk-lifetime.py "$out/lifetime"
