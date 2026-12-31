#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Extract numeric diagnostics from one iDeck Native Steam shell log on stdin.

Reads the 0.3.22 log format emitted by DroidDeck-iOS app/App.m and app/Games.m.
No raw lines, device identifiers, game IDs, paths or account fields enter the report.
This measures rendering and process exit only. User-visible state needs separate evidence.
"""
import json
import re
import sys


def summarize(lines):
    runs = []
    session = None
    current = None
    for line in lines:
        line = line.rstrip("\r\n")
        if len(line) > 300:
            continue
        if re.fullmatch(r"iDeck native setup: signing=[01] layout=[01] installed=[01] paired=[01]", line):
            session = dict(jit_ready=False, steam_first_picture_seconds=None, games=[], unmatched_events=0)
            runs.append(session)
            current = None
        if session is None:
            continue
        if line == "iDeck setup: JIT ready":
            session["jit_ready"] = True
        if match := re.fullmatch(r"Steam's first picture was there after ([0-9]{1,5}\.[0-9]) s, with [0-9]+ MB of memory left", line):
            session["steam_first_picture_seconds"] = float(match[1])
        if re.fullmatch(r"game of app [0-9]{1,10} starts, [0-9]+ MB of memory left", line):
            if current is not None:
                session["unmatched_events"] += 1
            current = dict(first_picture_seconds=None, exit_code=None, elapsed_seconds=None)
            session["games"].append(current)
        if match := re.fullmatch(r"the game drew its first picture after ([0-9]{1,6}) s", line):
            if current is None or current["first_picture_seconds"] is not None:
                session["unmatched_events"] += 1
            else:
                current["first_picture_seconds"] = int(match[1])
        if match := re.fullmatch(r"game ended with (-?[0-9]{1,10}) after ([0-9]{1,6}) s, [0-9]+ MB of memory left", line):
            if current is None:
                session["unmatched_events"] += 1
            else:
                current.update(exit_code=int(match[1]), elapsed_seconds=int(match[2]))
                current = None
    return runs


if __name__ == "__main__":
    print(json.dumps(summarize(sys.stdin), indent=2))
