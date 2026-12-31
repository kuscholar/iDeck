#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-or-later
# Madeira Converter Exception: see LICENSE-EXCEPTION.md
set -eu
cd "$(dirname "$0")/../.."
tmp=$(mktemp -d "${TMPDIR:-/tmp}/ideck-lifecycle.XXXXXXXX")
trap 'rm -f "$tmp/check"; rmdir "$tmp"' EXIT
"${CC:-clang}" -std=c11 -Wall -Wextra -Werror -pedantic \
    -fsanitize=address,undefined -fno-sanitize-recover=all \
    -Iapp/NativeSteam tests/host/native-steam-lifecycle.c -o "$tmp/check"
"$tmp/check"
