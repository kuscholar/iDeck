#!/bin/bash
# SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception
set -euo pipefail
lab=$(cd "$(dirname "$0")/.." && pwd)
src="$lab/../../vendor/LinuxRunner"
host="$LINUX_LAB_ARTIFACTS/host"
manifest="$LINUX_LAB_ARTIFACTS/steam_client_steamdeck_stable_linuxarm64"
[[ $(git -C "$src" rev-parse HEAD) == d1419782da2e299fe22f1ddb85c70ae3d1e276b1 ]]
[[ -z $(git -C "$src" status --porcelain --untracked-files=no) ]]
[[ $(shasum -a 256 "$manifest" | cut -d' ' -f1) == dd8c6495a4dd519932c3093f20455e1b77afbde7a3762005f2cc15b44c990d57 ]]
out="$1"
[[ "$out" == /Volumes/easystore/* && ! -e "$out" ]]
umask 077
mkdir "$out"
xcrun clang -fsanitize=address,undefined -DGUEST_ARM64=1 -DENGINE_ASBESTOS=1 -DISH_INTERNAL=1 \
    -DIDECK_LAB_STABLE_CHANNEL=1 -DIDECK_LAB_RETAINED_FRONTEND=1 -DIDECK_LAB_NATIVE_LOG=1 -DIDECK_LAB_COMPAT_TOOL=1 \
    -I "$src" -I "$host" -I "$lab/app" -Wall -Wextra -Werror -Wno-unused-parameter \
    "$lab/tools/stable-channel-control.c" "$lab/app/LabDeviceFS.c" \
    -L "$host" -lish -lish_emu -lfakefs -lsqlite3 -o "$out/control"
for mode in absent existing conflict changed missing-installed empty-installed missing-manifest manifest-link package-link stale noninit link dangling; do
    python3 - "$out" "$manifest" "$mode" <<'PY'
import pathlib, subprocess, sys
out, manifest, mode = sys.argv[1:]
root = pathlib.Path(out)
with (root / (mode + '.log')).open('xb') as log:
    subprocess.run([root / 'control', root / mode, manifest, mode],
                   stdout=log, stderr=log, timeout=20, check=True)
PY
    [[ $(cat "$out/$mode.log") == PASS ]]
    echo "$mode PASS"
done
