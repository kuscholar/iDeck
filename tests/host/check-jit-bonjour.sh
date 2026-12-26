#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-or-later
# Madeira Converter Exception: see LICENSE-EXCEPTION.md
set -eu
cd "$(dirname "$0")/../.."
tmp=$(mktemp -d "${TMPDIR:-/tmp}/ideck-discovery.XXXXXXXX")
trap 'rm -f "$tmp/callback" "$tmp/local" "$tmp/result.json" "$tmp/messages"; rmdir "$tmp" 2>/dev/null || true' EXIT
set -- -Iapp/Madeira -Wall -Wextra -Werror -fsanitize=address,undefined -fno-sanitize-recover=all
xcrun swiftc app/Madeira/JITBuiltInMessages.swift tests/host/jit-discovery-messages.swift -o "$tmp/messages"
"$tmp/messages"
xcrun clang "$@" tests/host/rsd_callback_host.c -o "$tmp/callback"
"$tmp/callback"
xcrun clang "$@" '-DIDECK_RSD_SERVICE_TYPE="_ideck-rsd-test._tcp"' tests/host/rsd_local_port_host.c app/Madeira/rsd_local_port.c -o "$tmp/local"
"$tmp/local" "$tmp/result.json"
