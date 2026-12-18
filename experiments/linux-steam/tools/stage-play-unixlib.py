#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception
"""Stage the opt-in Lab Unix table into a new private source directory.

No edits to input files or normal Wine builds. The exact ABI of the
owned executable is selected by its PE export name. Do not rename it
at link time. Its bytes are checked again when staged as client.exe.
"""
import argparse
import hashlib
from pathlib import Path
import subprocess

lab = Path(__file__).resolve().parents[1]


def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def stage(out, virtual, initial):
    if digest(virtual) != "8f58806a4f753b7fab24e697f1b1a95cbc24edd13228587404ec652d03d7312b":
        raise ValueError("Review the private Wine selection branch before changing its pin")
    if digest(initial / "WineInitialJoin.c") != "991242aa1c00e327a9a1fb63c57d6983ed6091b05cc1adfdedad055e16e21fc9":
        raise ValueError("Expected the private Build 183 owner implementation")
    if digest(initial / "WineInitialJoin.h") != "088e3de860226d66c125a19e08e3d5cdf8260e661fd5e2be991cb469b7894108":
        raise ValueError("Unexpected Wine owner ABI")
    out.mkdir(mode=0o700)
    src = virtual.read_text()
    anchor = '        if (match && strstr(match, "winemetal")) {'
    if src.count(anchor) != 1:
        raise ValueError("Ambiguous Wine selection chain")
    selector = (lab / "app/WineRoundSelector.inc").read_text()
    (out / "virtual_ios.c").write_text(src.replace(anchor, selector + anchor))
    owner = (initial / "WineInitialJoin.c").read_text()
    (out / "WineInitialJoin.c").write_text(
        owner + '\n#define IDECK_LAB_WINE_ROUND_TABLE 1\n#include "WinePlayTable.inc"\n')
    (out / "WineInitialJoin.h").write_bytes((initial / "WineInitialJoin.h").read_bytes())
    for name in ("WinePlayTable.inc", "AirPlayQuery.h"):
        (out / name).write_bytes((lab / "app" / name).read_bytes())


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("output", type=Path)
    parser.add_argument("--virtual", type=Path, required=True)
    parser.add_argument("--initial", type=Path, required=True)
    parser.add_argument("--test", action="store_true")
    args = parser.parse_args()
    out = args.output.resolve()
    stage(out, args.virtual, args.initial)
    if args.test:
        exe = out / "check-owner"
        subprocess.run(["xcrun", "clang", "-I", out, "-DIDECK_LAB_WINE_ROUND_TABLE=1",
                        "-Wall", "-Wextra", "-Werror", "-fsanitize=address,undefined",
                        "-fno-sanitize-recover=all", out / "WineInitialJoin.c",
                        lab / "tests/test-round-table.c", "-o", exe], check=True, timeout=60)
        test_dir = out / "aaaaaaaa-bbbb-cccc-dddd-000000000001"
        test_dir.mkdir(mode=0o700)
        for mismatch in ("0", "1"):
            subprocess.run([exe, test_dir, mismatch], check=True, timeout=12)


if __name__ == "__main__":
    main()
