#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Ensure session evidence never copies user input into a diagnostic export."""
from pathlib import Path
import runpy

report = runpy.run_path(str(Path(__file__).resolve().parents[2] / "tools/native-steam-report.py"))["summarize"]
start = "iDeck native setup: signing=1 layout=1 installed=0 paired=1"
launch = "game of app 123 starts, 4200 MB of memory left"
picture = "the game drew its first picture after 7 s"
exit_ok = "game ended with 0 after 32 s, 4100 MB of memory left"
data = [start, "iDeck setup: JIT ready", "Steam's first picture was there after 5.0 s, with 5471 MB of memory left",
        "install script of app 123 starts, 4100 MB of memory left",
        "install script ended with 0 after 3 s, 4100 MB of memory left",
        "personal@example.invalid", launch + " sensitive", launch, picture, exit_ok,
        launch, exit_ok.replace("with 0", "with -1"), launch, start, exit_ok, picture, launch]
a, b = report(data)
assert a == dict(jit_ready=True, steam_first_picture_seconds=5.0, unmatched_events=0, games=[
    dict(first_picture_seconds=7, exit_code=0, elapsed_seconds=32),
    dict(first_picture_seconds=None, exit_code=-1, elapsed_seconds=32),
    dict(first_picture_seconds=None, exit_code=None, elapsed_seconds=None)])
assert b == dict(jit_ready=False, steam_first_picture_seconds=None, unmatched_events=2,
                 games=[dict(first_picture_seconds=None, exit_code=None, elapsed_seconds=None)])
assert not report([launch, picture, exit_ok])
print("PASS allowlisted fields, installer exclusion, incomplete and cross-session events")
