#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception
"""Host-only SDK shutdown and descriptor ownership faults, one process per case."""
import argparse
import hashlib
import json
from pathlib import Path
import subprocess

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument("output", type=Path)
out = parser.parse_args().output.resolve()
assert str(out).startswith("/Volumes/easystore/")
out.mkdir(mode=0o700)
root = Path(__file__).resolve().parents[1]
guest, app = root / "guest", root / "app"
fixture = root / "tests/play-retirement.c"
wrapper = guest / "compatibility.c"
observer = guest / "steam-launch-sdk-observer.c"
source = wrapper.read_text()
start = source.index("static long call(")
end = source.index("\n}\n", start) + 3
host = out / "wrapper.c"
host.write_text(source[:start] + "extern long call(long,long,long,long,long);\n" + source[end:])
(out / "fs").mkdir()
(out / "kernel").mkdir()
(out / "fs/dev.h").write_text("""
#include <sys/types.h>
struct fd { void *data; };
struct dev_ops {
    int (*open)(int,int,struct fd *);
    struct {
        ssize_t (*read)(struct fd *, void *, size_t);
        ssize_t (*write)(struct fd *, const void *, size_t);
        int (*close)(struct fd *);
    } fd;
};
static struct dev_ops *char_devs[256];
""")
(out / "kernel/errno.h").write_text("""
#define _EINVAL (-22)
#define _EBUSY (-16)
#define _ENOMEM (-12)
#define _EAGAIN (-11)
#define _ENODEV (-19)
""")
flags = ["xcrun", "clang", "-Wall", "-Wextra", "-Werror", "-fsanitize=address,undefined",
         "-fno-sanitize-recover=all", "-I", out, "-I", guest, "-I", app]
flags += ["-DIDECK_" + name + "=1" for name in (
    "COMPAT_STEAM_SDK_PROBE", "COMPAT_AIR_PLAY_QUERY", "COMPAT_PLAY_QUERY",
    "COMPAT_ORDERED_SDK_CLOSE", "LAB_GAME_FILE_POLICY", "LAB_CAPTURE_LAUNCH",
    "LAB_NATIVE_LOG", "LAB_AIR_PLAY_QUERY", "LAB_PLAY_RETIREMENT")]
subprocess.run(flags + ["-Dmain=control_main", "-c", host, "-o", out / "wrapper.o"], check=True)
subprocess.run(flags + ["-Ddlopen=control_dlopen", "-Ddlsym=control_dlsym",
                        "-Ddlclose=control_dlclose", "-c", observer, "-o", out / "sdk.o"], check=True)
binary = out / "control"
subprocess.run(flags + [fixture, app / "LaunchProtocol.c", out / "wrapper.o",
                        out / "sdk.o", "-o", binary], check=True)
cases = {}
for i in range(16):
    result = subprocess.check_output([binary, str(i)], timeout=5, text=True).strip()
    assert result == f"{i} {125 if i == 0 else 126} {125 if i == 0 else 126 if i == 1 else -1}"
    cases[i] = result
paths = [wrapper, observer, fixture, Path(__file__).resolve(), guest / "SteamPlaySDK.h",
         guest / "PlayQuery.h"] + [app / name for name in (
             "LabBridge.c", "AirPlayQuery.h", "AirPlayQuery.inc", "LaunchProtocol.c",
             "LaunchProtocol.h", "GameFilePolicy.h", "NativeKernelLog.h")]
# Include the real scope cleanup attributes with failure-injecting pipe
# and module releases. No Linux client, credential or network is used.
pipe_fixture = root / "tests/pipe-retirement.c"
pipe_test = out / "pipe-retirement"
pipe_flags = flags + ["-DIDECK_LAB_" + feature + "=1" for feature in (
    "GLOBAL_PIPE", "LOADED_FACTORY", "CLIENT_VIEWS", "PLAY_ROUNDS")]
pipe_wrapper = out / "pipe-wrapper.o"
subprocess.run(pipe_flags + ["-Dmain=control_main", "-Ddlopen=local_open",
                             "-Ddlclose=local_close", "-Ddlsym=local_lookup",
                             "-c", host, "-o", pipe_wrapper], check=True)
subprocess.run(pipe_flags + [pipe_fixture, pipe_wrapper, "-o", pipe_test], check=True)
abort_cases = [subprocess.check_output([pipe_test, str(i)], text=True, timeout=5).strip()
               for i in range(4)]
assert abort_cases == ["0 1", "1 0", "2 0", "3 0"], abort_cases
pipe_cases = subprocess.check_output([pipe_test], text=True, timeout=10).splitlines()
assert pipe_cases == [f"{i} {int(i in (0, 1, 3, 8, 11))}" for i in range(12)]
paths.extend([pipe_fixture, root / "tests/pipe-control.c"])
paths.extend(guest / name for name in ("PlayRounds.inc", "PlayPipe.h", "PlayPipe.inc", "PlayClientViews.h",
                                      "PlayClientViews.inc", "LoadedClientFactory.inc",
                                      "PlayFactoryCalls.inc"))
print(len(pipe_cases), "pipe retirement checks")
print(len(abort_cases), "early EOF release records checked")
evidence = {"pipe_cases": pipe_cases, "early_eof": abort_cases,"scope": "Host descriptor only, controlled SDK, no title or user execution",
            "cases": cases, "inputs_sha256": {
                str(path.relative_to(root)): hashlib.sha256(path.read_bytes()).hexdigest()
                for path in paths}}
(out / "evidence.json").write_text(json.dumps(evidence, indent=2) + "\n")
print(len(cases), "retirement checks")
