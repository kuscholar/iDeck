#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Relink the native Wine runtime on macOS using iDeck's extracted link kit.

Based on wine/link.sh and wine/state.py by Kurt Himebauch and the
DroidDeck-iOS contributors (59ea9b4). See app/NativeSteam/PROVENANCE.md.
The new library must be used with the state file from the same link map.
"""
import argparse
import hashlib
from pathlib import Path
import subprocess
import sys

FRAMEWORKS = """UIKit Foundation CoreFoundation CoreGraphics QuartzCore Metal
IOSurface GameController CoreText AVFoundation AudioToolbox CoreMedia CoreVideo
VideoToolbox MetalFX Security SystemConfiguration CoreHaptics OpenGLES CoreMotion
Network ImageIO IOKit""".split()
FORCE = "-Wl,-force_load"


def input_list(kit):
    inputs = (kit / "inputs.txt").read_text().splitlines()
    force = False
    seen = set()
    for item in inputs:
        if item == FORCE and not force:
            force = True
            continue
        name = Path(item)
        if (not item or item[0] in "-@/" or ".." in name.parts or name in seen
                or name.suffix not in ((".a",) if force else (".a", ".o"))
                or not (kit / name).is_file() or not (kit / name).resolve().is_relative_to(kit)):
            raise ValueError(f"Invalid link input {item!r}")
        seen.add(name)
        force = False
    if force or not seen or not (kit / "state.py").is_file():
        raise ValueError("Incomplete link kit")
    return inputs


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("kit", type=Path)
    p.add_argument("output", type=Path, help="new directory outside the link kit")
    args = p.parse_args()
    kit, out = args.kit.resolve(), args.output.resolve()
    if out.is_relative_to(kit) or "," in str(out):
        p.error("Use a separate output path without commas")
    files = input_list(kit)
    out.mkdir(parents=True, exist_ok=False)
    binary = out / "libwindows.dylib"
    state = out / "windows.state"
    link_map = out / "windows.map"
    frameworks = [item for fw in FRAMEWORKS for item in ("-framework", fw)]
    subprocess.run([
        "xcrun", "--sdk", "iphoneos", "clang", "-arch", "arm64",
        "-miphoneos-version-min=18.0", "-dynamiclib", "-install_name", "@rpath/libwindows.dylib",
        "-Wl,-adhoc_codesign", "-Wl,-dead_strip", *files, "-liconv", "-lz", "-lsqlite3",
        "-lresolv", "-lc++", *frameworks, "-Wl,-map," + str(link_map), "-o", binary,
    ], cwd=kit, check=True)
    subprocess.run([sys.executable, "-B", kit / "state.py", link_map, state], check=True)
    subprocess.run(["codesign", "--verify", "--strict", binary], check=True)
    exports = set(subprocess.check_output(
        ["xcrun", "nm", "-gUj", binary], text=True).splitlines())
    required = {"_windows_start", "_windows_stop", "_windows_can_start", "_windows_prepare",
                "_gamescope_set", "_gamescope_finish", "_gamescope_output"}
    if required - exports:
        raise ValueError(f"Missing runtime exports {sorted(required - exports)}")
    lines = state.read_text().splitlines()
    code = sum(line.startswith("code ") for line in lines)
    if not 0 < code <= 16 or code == len(lines):
        raise ValueError("Invalid runtime state ranges")
    checksums = "".join(hashlib.sha256(f.read_bytes()).hexdigest() + "  " + f.name + "\n"
                        for f in (binary, state))
    (out / "SHA256SUMS").write_text(checksums)
    print(checksums, end="")


if __name__ == "__main__":
    main()
