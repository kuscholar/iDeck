#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-or-later
set -eu
cd "$(dirname "$0")/../.."
tmp=$(mktemp -d "${TMPDIR:-/tmp}/ideck-pairing.XXXXXXXX")
trap 'rm -f "$tmp/check"; rmdir "$tmp"' EXIT
xcrun --sdk macosx clang -fobjc-arc -Wall -Wextra -Werror -framework Foundation \
    -Iapp/NativeSteam app/NativeSteam/PairingAnnouncement.m \
    tests/host/native-steam-pairing.m -o "$tmp/check"
"$tmp/check"
