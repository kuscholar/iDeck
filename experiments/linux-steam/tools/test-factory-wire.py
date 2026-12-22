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
out = parser.parse_args().output.absolute()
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
subprocess.run(["xcrun", "clang", "-I", out, "-I", guest, "-I", lab / "app", "-I", tests,
                "-Wall", "-Wextra", "-Werror", "-Wno-unused-function",
                "-fsanitize=address,undefined", "-fno-sanitize-recover=all",
                *flags, out / "host.c", "-o", out / "probe"], check=True, timeout=60)
results = {}
for mode, rc, steps in [(0,0,6),(53,73,2),(54,70,4),(55,72,5),(56,71,6),
                        (57,73,3),(58,71,6),(59,73,2),(61,73,2),(62,73,3)]:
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
        error = bool(mode and i==steps)
        expected = (21+i if i<4 else 20 if mode==58 else 19) if error else 8675309 if i==5 else 2949320
        if struct.unpack("<QQII", rep) != (1,i,base|(0x455149 if error else 0x525149),expected):
            raise RuntimeError((mode, "reply", i, struct.unpack("<QQII",rep)))
    results[mode] = dict(rc=rc, frames={f.name:hashlib.sha256(f.read_bytes()).hexdigest() for f in frames})
(out / "results.json").write_text(json.dumps(results, indent=2))
print(len(results), "joined Linux, Wine table and PE controls passed")
subprocess.run(["xcrun", "clang", "-I", guest, "-Wall", "-Wextra", "-Werror",
                "-fsanitize=address,undefined", "-fno-sanitize-recover=all",
                *flags, tests / "factory-inputs-control.c", "-o", out / "inputs"], check=True, timeout=60)
subprocess.run([out / "inputs"], check=True, timeout=10)
