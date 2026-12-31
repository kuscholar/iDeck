#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Verify or stage the source-only companion for DroidDeck-iOS 59ea9b4."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import subprocess
import sys

# Pins the path list AND hashes. A replacement list cannot authorize new inputs.
MANIFEST = "DROIDDECK.sha256"
EXPECTED = "33e9211c539200e22b5ff7d85ec6bd5a06b6579778f4b91ab59e5d127d8f8a6a"


def sha256(data):
    return hashlib.sha256(data).hexdigest()


def verify(root):
    listing = root / MANIFEST
    if listing.is_symlink() or not listing.is_file():
        raise ValueError(f"Missing regular {MANIFEST}")
    data = listing.read_bytes()
    if sha256(data) != EXPECTED:
        raise ValueError("Unknown source manifest. Use the matching iDeck source companion.")
    expected = {}
    directories = set()
    for row in data.decode("utf-8").splitlines():
        digest, name = row.split("  ", 1)
        expected[name] = digest
        directories.update(str(path) for path in Path(name).parents if path != Path("."))
    # Reject extra files and directories, including links and Cargo overrides.
    actual = {}
    for path in root.rglob("*"):
        name = path.relative_to(root).as_posix()
        if path.is_symlink():
            raise ValueError(f"Unexpected symlink in source tree: {name}")
        if path.is_dir() and name in directories:
            continue
        if path.is_file() and name == MANIFEST:
            continue
        if not path.is_file() or name not in expected:
            raise ValueError(f"Unexpected source entry: {name}")
        content = path.read_bytes()
        if sha256(content) != expected[name]:
            raise ValueError(f"Source digest mismatch: {name}")
        actual[name] = content
    if actual.keys() != expected.keys():
        raise ValueError(f"Missing source files: {', '.join(sorted(expected.keys() - actual.keys()))}")
    return actual


def stage(files, kind, destination):
    # Copy the verified bytes into the build's fresh temporary directory.
    # The packaged source and Cargo lockfile stay unchanged.
    if destination.is_symlink() or not destination.is_dir() or any(destination.iterdir()):
        raise ValueError("Stage into a new, empty directory")
    prefixes = {
        "meter": ("app/mangohud/", "meter/"),
        "presentation": ("app/", "wine/Pads.h"),
        "host": ("app/", "unlock/", "wine/Pads.h"),
    }
    for name, content in files.items():
        if name.startswith(prefixes[kind]):
            path = destination / name
            path.parent.mkdir(parents=True, exist_ok=True)
            with path.open("xb") as output:
                output.write(content)
    if kind == "host":
        # This exact archive was authenticated in memory above. It contains
        # only regular files under vendor/, with Cargo directory checksums.
        subprocess.run(["tar", "-xzf", "-", "-C", str(destination)],
                       input=files["rust-vendor.tar.gz"], check=True)
        home = destination / "cargo-home"
        home.mkdir()
        vendor = json.dumps(str(destination.resolve() / "vendor"), ensure_ascii=False)
        (home / "config.toml").write_text(
            '[net]\noffline = true\n[source.crates-io]\nreplace-with = "native-offline"\n'
            f'[source.native-offline]\ndirectory = {vendor}\n', encoding="utf-8")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("source", type=Path)
    parser.add_argument("--stage", choices=("meter", "presentation", "host"))
    parser.add_argument("--output", type=Path)
    args = parser.parse_args()
    if bool(args.stage) != bool(args.output):
        parser.error("--stage and --output must be used together")
    os.umask(0o077)
    try:
        files = verify(args.source)
        if args.stage:
            stage(files, args.stage, args.output)
    except (OSError, ValueError, subprocess.CalledProcessError) as exc:
        sys.exit(f"Offline source verification failed: {exc}")
    print(f"Verified {len(files)} pinned offline inputs for DroidDeck-iOS 59ea9b4")


if __name__ == "__main__":
    main()
