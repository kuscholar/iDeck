#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception
"""Opt-in host fixture only. Use a new private output directory."""
import argparse
import hashlib
import json
from pathlib import Path
import struct
import subprocess

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument("output", type=Path)
parser.add_argument("--paired", type=Path, help="Private header directory from test-paired.py")
parser.add_argument("--entry", type=Path, help="Private PE sites from pe_entry.py")
args = parser.parse_args()
out = args.output.absolute()
out.mkdir(mode=0o700)
lab = Path(__file__).resolve().parents[1]
tools, tests, guest = lab / "tools", lab / "tests", lab / "guest"
windows = (tools / "test-play-rounds.py").read_text().split("(d/'windows.h').write_text(r'''")[1].split("'''")[0]
(out / "windows.h").write_text(windows + "\n#define GetCurrentThreadId() 7\n")
pe = (guest / "windows-play-rounds.c").read_text()
(out / "factory-entry.inc").write_text(pe[pe.index("/* Exercise the real Linux SDK"):])
sdk = (tests / "pipe-control.c").read_text().split("int main(void)")[0]
air = (tests / "air-query-close.c").read_text().split("#if IDECK_LAB_PLAY_ROUNDS")[0]
(out / "host.c").write_text(sdk + """
#undef CASE
#undef dlopen
#undef dlclose
""" + air + '\n#include "factory-wire-control.c"\n')
flags = ["-DIDECK_LAB_" + k + "=1" for k in
         ("LOADED_FACTORY", "WINE_ROUND_TABLE", "GLOBAL_PIPE", "PLAY_ROUNDS",
          "CLIENT_VIEWS", "FACTORY_CALLS")]
compile_flags = ["-Wall", "-Wextra", "-Werror", "-Wno-unused-function",
                 "-fsanitize=address,undefined", "-fno-sanitize-recover=all"]
includes = ["-I", out, "-I", guest, "-I", lab / "app", "-I", tests]
if args.entry:
    if not args.paired:
        parser.error("--entry requires --paired")
    flags.append("-DIDECK_LAB_PE_ENTRY=1")
    includes.extend(["-I", args.entry])
modes = [(0,0,6),(53,73,2),(54,70,4),(55,72,5),(56,71,6),
         (57,73,3),(58,71,6),(59,73,2),(61,73,2),(62,73,3)]
if args.paired:
    with (out / "host.c").open("a") as f:
        f.write("\nvoid change_owner(void) { switched=true; }\n")
    flags.extend(["-DIDECK_LAB_CLIENT017=1", "-DIDECK_LAB_PAIRED_METHODS=1"])
    errors = [24,26,26,27,27,27,28,28,29,29,30,30,30] + [29]*11
    modes.extend((101+i,72,5) for i in range(len(errors)))
    subprocess.run(["xcrun", "clang", *includes, *compile_flags, *flags,
                    "-c", out / "host.c", "-o", out / "owner.o"], check=True, timeout=60)
    subprocess.run(["xcrun", "clang++", "-std=c++17", "-I", args.paired, *compile_flags,
                    tests / "paired-control.cpp", guest / "PlayPaired.cpp", out / "owner.o",
                    "-o", out / "probe"], check=True, timeout=60)
else:
    subprocess.run(["xcrun", "clang", *includes, *compile_flags, *flags,
                    out / "host.c", "-o", out / "probe"], check=True, timeout=60)
if args.entry:
    modes.extend([(130,73,0), (131,73,0), (132,73,0), (133,73,0), (134,73,1), (135,74,6)])
results = {}
for mode, rc, steps in modes:
    folder = out / str(mode) / "12345678-1234-1234-1234-123456789abc"
    folder.mkdir(mode=0o700, parents=True)
    p = subprocess.run([out / "probe", str(mode)], cwd=folder, timeout=15, capture_output=True)
    if p.returncode != rc or p.stderr:
        raise RuntimeError((mode, p.returncode, p.stderr[:360]))
    frames = list(folder.glob("*.bin"))
    if len(frames) != steps * 2:
        raise RuntimeError((mode, len(frames)))
    ops = ["init", "view", "query", "stats", "result", "close"]
    for i, name in enumerate(ops[:steps], 1):
        req = (folder / ("x64-"+name+".bin")).read_bytes()
        rep = (folder / ("linux-"+("reply" if i==3 else name)+".bin")).read_bytes()
        base = (0x47+i)<<24
        if struct.unpack("<QQII", req) != (1,i,base|0x515149,2949320):
            raise RuntimeError((mode, "request", i))
        error = bool(mode and mode not in (134,135) and i==steps)
        expected = (21+i if i<4 else 20 if mode==58 else 19) if error else 8675309 if i==5 else 2949320
        if args.paired and error and mode == 55:
            expected = 24
        if args.paired and error and mode >= 101:
            expected = errors[mode - 101]
        if struct.unpack("<QQII", rep) != (1,i,base|(0x455149 if error else 0x525149),expected):
            raise RuntimeError((mode, "reply", i, struct.unpack("<QQII",rep)))
    results[mode] = dict(rc=rc, frames={f.name:hashlib.sha256(f.read_bytes()).hexdigest() for f in frames})
(out / "results.json").write_text(json.dumps(results, indent=2))
print(len(results), "joined Linux, Wine table and PE controls passed")
subprocess.run(["xcrun", "clang", "-I", guest, "-Wall", "-Wextra", "-Werror",
                "-fsanitize=address,undefined", "-fno-sanitize-recover=all",
                *flags, tests / "factory-inputs-control.c", "-o", out / "inputs"], check=True, timeout=60)
subprocess.run([out / "inputs"], check=True, timeout=10)
