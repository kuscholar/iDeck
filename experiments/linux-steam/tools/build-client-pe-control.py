#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception
"""Offline x64 link control for the upstream Wine client interface.

Supply private lsteamclient sources from ValveSoftware/Proton revision
e78e12322b45bb31e95420a98d41e9aa13c2c07f, llvm-mingw bin, and the existing
Madeira Wine build and source roots. Keep the output outside Git. No
installation, registration, loading, Unix implementation or title launch.
"""
import argparse
import hashlib
import os
from pathlib import Path
import re
import subprocess

PIN = "6048e94faf24cd77c6c8a09b7698b1178c4a2c7a7957f430f80144500a033124"


def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def inputs(root):
    units = re.findall(r"^\s*([A-Za-z0-9_]+\.c)\s", (root / "Makefile.in").read_text(), re.M)
    files = units + ["Makefile.in", "LICENSE", "lsteamclient.spec"]
    files += [p.name for p in root.glob("*.h")]
    manifest = "".join(f"{name} {digest(root / name)}\n" for name in sorted(files))
    if hashlib.sha256(manifest.encode()).hexdigest() != PIN:
        raise ValueError("Check the upstream C sources, headers, license and export specification")
    return [root / name for name in units]


def build(out, upstream, tools, wine_build, wine_source):
    units = inputs(upstream)
    out.mkdir(mode=0o700)
    cc = tools / "x86_64-w64-mingw32-clang"
    winebuild = wine_build / "tools/winebuild/winebuild"
    env = dict(os.environ, PATH=str(tools) + os.pathsep + os.environ["PATH"])

    def run(*cmd):
        return subprocess.run(cmd, cwd=out, env=env, check=True, timeout=80,
                              stdout=subprocess.PIPE).stdout

    flags = ["-Os", "-std=gnu11", "-D__WINESRC__", "-D__WINE_PE_BUILD",
             "-D_WIN32_WINNT=0x0A00", "-I", upstream, "-I", wine_build / "include",
             "-I", wine_source / "include", "-Werror=implicit-function-declaration",
             "-fno-ident", "-fno-stack-protector", "-fms-extensions",
             "-ffunction-sections", "-fdata-sections"]
    crt = wine_source / "libs/winecrt0"
    objects = []
    for src in units + [crt / n for n in ("unix_lib.c", "debug.c", "stub.c")]:
        extra = ["-DSTEAM_API_EXPORTS", "-Dprivate=public", "-Dprotected=public"] if src in units else []
        obj = out / (src.stem + ".o")
        run(cc, *flags, *extra, "-c", src, "-o", obj)
        objects.append(obj)

    # Use Wine's spec handling. Unimplemented ordinals must still raise the
    # normal Wine exception. Export presence alone cannot certify support.
    spec = out / "lsteamclient.spec.o"
    run(winebuild, "--dll", "-b", "x86_64-w64-mingw32", "--cc-cmd=" + str(cc),
        "-E", upstream / "lsteamclient.spec", "-o", spec)
    dll = out / "lsteamclient.dll"
    run(cc, "-shared", "-Wl,--no-insert-timestamp,--gc-sections,-s", *objects, spec,
        "-lws2_32", "-luser32", "-lntdll", "-o", dll)
    info = run(tools / "llvm-readobj", "--coff-exports", dll).decode()
    exports = {name: int(number) for number, name in re.findall(
        r"Ordinal: (\d+)\s+Name: (\S+)\s+RVA: 0x[1-9A-Fa-f]", info)}
    required = {"CreateInterface": 6, "Steam_BGetCallback": 8, "Steam_FreeLastCallback": 15,
                "Steam_GetAPICallResult": 30, "steamclient_init_registry": 74}
    if "Format: COFF-x86-64" not in info or len(exports) != 74 or not required.items() <= exports.items():
        raise ValueError("Review the PE machine and named exports")
    print("Offline PE link only", len(units), "units", dll.stat().st_size, "bytes", digest(dll))


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    for arg in ("out", "upstream", "tools", "wine_build", "wine_source"):
        parser.add_argument(arg, type=Path)
    args = parser.parse_args()
    build(**{key: value.resolve() for key, value in vars(args).items()})
