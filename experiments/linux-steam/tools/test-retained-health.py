#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception
"""Exercise the native health serializer with controlled retained-owner states."""

import argparse
import errno
import hashlib
import json
from pathlib import Path
import subprocess

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument("output", type=Path)
output = parser.parse_args().output.resolve()
assert str(output).startswith("/Volumes/easystore/") and not output.exists()
output.mkdir(mode=0o700)
app = Path(__file__).resolve().parents[1] / "app"

fixture = output / "control.c"
fixture.write_text(r'''
#include "NativeKernelLog.h"
#include "RetainedFrontend.h"
#include <assert.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#if IDECK_LAB_RETAINED_FRONTEND
static unsigned snapshot_case;
int ideck_retained_frontend_snapshot(struct ideck_frontend_result *result) {
    const struct ideck_frontend_result states[] = {
        {.phase = IDECK_FRONTEND_UNUSED},
        {.wave = 1, .phase = IDECK_FRONTEND_PREPARING},
        {.wave = 2, .phase = IDECK_FRONTEND_RUNNING},
        {.wave = 2, .phase = IDECK_FRONTEND_DRAINING},
        {.wave = 1, .phase = IDECK_FRONTEND_DORMANT, .reaped = 12, .guest_status = 42 << 8},
        {.wave = 2, .phase = IDECK_FRONTEND_DORMANT, .reaped = 9, .guest_status = 0},
        {.wave = 2, .phase = IDECK_FRONTEND_POISONED, .error = -EIO, .guest_status = -1},
    };
    if (snapshot_case >= sizeof states / sizeof *states) return -ENOTSUP;
    *result = states[snapshot_case];
    return 0;
}
#endif

int main(int argc, char **argv) {
    assert(argc == 3);
    unsigned selected = (unsigned)strtoul(argv[2], NULL, 10);
#if IDECK_LAB_RETAINED_FRONTEND
    snapshot_case = selected;
#endif
    assert(!ideck_native_log_start(argv[1]));
    if (selected == 2) {
        char line[1024];
        memset(line, 'x', sizeof line - 1);
        line[sizeof line - 1] = 0;
        for (unsigned i = 0; i < 5000; i++) ideck_native_log_line(line);
    }
    int live = selected == 2 ? 155 : 0;
    assert(!ideck_native_health(141, selected >= 2 ? "guest-exited" : "idle", live, 0));
    puts(ideck_native_health_name());
    return 0;
}
''')

cases = [
    ("unused", 0, 0, 0, 0, 0, None),
    ("preparing", 0, 1, 1, 0, 0, None),
    ("retained-running-after-initial-exit", 0, 2, 2, 0, 0, None),
    ("draining", 0, 2, 3, 0, 0, None),
    ("updater-returned", 0, 1, 4, 0, 12, 42 << 8),
    ("normal-return", 0, 2, 4, 0, 9, 0),
    ("poisoned", 0, 2, 5, -5, 0, None),
    ("snapshot-unavailable", -errno.ENOTSUP, 0, -1, 0, 0, None),
]
for mode in (0, 1):
    binary = output / f"retained-health-{mode}"
    compile_command = [
        "xcrun", "clang", "-Wall", "-Wextra", "-Werror",
        "-fsanitize=address,undefined", "-fno-sanitize-recover=all",
        f"-DIDECK_LAB_RETAINED_FRONTEND={mode}",
        "-I", str(app), str(fixture), str(app / "NativeKernelLog.c"), "-o", str(binary),
    ]
    subprocess.run(compile_command, check=True)
    for index, (name, status, wave, phase, error, reaped, wait_status) in enumerate(cases):
        private = output / f"{mode}-{name}"
        private.mkdir(mode=0o700)
        run = subprocess.run([str(binary), str(private), str(index)],
                             capture_output=True, text=True, check=True, timeout=30)
        receipt = json.loads((private / run.stdout.strip()).read_text())
        assert receipt["phase"] == (8 if index >= 2 else 0)
        assert receipt["initial_call_returned"] == (index >= 2)
        if mode:
            assert receipt["retained_frontend"] == dict(
                query_status=status, wave=wave, phase=phase, error=error,
                reaped=reaped, guest_wait_status=wait_status
            )
        else:
            assert "retained_frontend" not in receipt
        if index == 2:
            assert receipt["append_log_capped"] and receipt["tracked_guest_entries"] == 155
        print(f"{mode} {name}: PASS")

receipt = {
    "scope": "Host real health writer with retained lifecycle snapshot fixtures; no guest or device proof",
    "passes": 2 * len(cases),
    "source": hashlib.sha256((app / "NativeKernelLog.c").read_bytes()).hexdigest(),
    "fixture": hashlib.sha256(fixture.read_bytes()).hexdigest(),
}
(output / "evidence.json").write_text(json.dumps(receipt, indent=2) + "\n")
