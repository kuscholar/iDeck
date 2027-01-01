#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-or-later
set -eu
cd "$(dirname "$0")/../.."
tmp=$(mktemp -d "${TMPDIR:-/tmp}/ideck-wireguard.XXXXXXXX")
trap 'rm -f "$tmp/check"; rmdir "$tmp"' EXIT
xcrun --sdk macosx swiftc -swift-version 5 -parse-as-library \
    app/NativeSteam/spwg.swift tests/host/wireguard.swift -o "$tmp/check"
"$tmp/check"
