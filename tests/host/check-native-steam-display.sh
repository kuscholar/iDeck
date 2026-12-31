#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-or-later
set -eu
cd "$(dirname "$0")/../.."
tmp=$(mktemp -d "${TMPDIR:-/tmp}/ideck-display.XXXXXXXX")
trap 'rm -f "$tmp/check"; rmdir "$tmp"' EXIT
"${CC:-clang}" -std=c11 -Wall -Wextra -Werror -pedantic \
    -fsanitize=address,undefined -fno-sanitize-recover=all -Iapp/NativeSteam \
    tests/host/native-steam-display.c -lm -o "$tmp/check"
"$tmp/check"
