#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
# Madeira Converter Exception: see LICENSE-EXCEPTION.md
"""Run the iDeck setup policy and NativeLauncherState on macOS with local fakes.

No iOS SDK, device, controller, network, Steam files or pairing data required.
Pass --workdir DIR to put the disposable Swift build on another volume.
"""
import argparse
import os
from pathlib import Path
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[2]


def section(path, begin, end):
    source = (ROOT / path).read_text()
    start = source.index(begin)
    return source[start:source.index(end, start)]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--workdir', type=Path)
    args = parser.parse_args()
    if args.workdir:
        args.workdir.mkdir(parents=True, exist_ok=True)
    # Compile the shipping declarations unchanged, omitting SwiftUI views and
    # UIKit platform adapters. The fixture supplies the runtime and peripherals.
    policy = section('app/Madeira/SteamUIExperiment.swift',
                     'enum IDeckPrerequisite:', '\n@MainActor\nfinal class SteamUIEvidence')
    launcher = section('app/NativeSteam/Launcher.swift',
                       '@MainActor\nfinal class NativeLauncherState:', 'struct NativeDiagnostics:')
    fixture = Path(__file__).with_name('native-steam-launcher.swift').resolve()
    with tempfile.TemporaryDirectory(prefix='ideck-launcher-', dir=args.workdir) as work:
        tmp = Path(work).resolve()
        env = dict(os.environ, TMPDIR=str(tmp))
        source = tmp / 'LauncherState.swift'
        source.write_text('import Foundation\nimport Combine\n' + policy + '\n' + launcher)
        exe = tmp / 'check-launcher'
        sdk = subprocess.check_output(['xcrun', '--sdk', 'macosx', '--show-sdk-path'],
                                      text=True, env=env).strip()
        subprocess.run(['xcrun', '--sdk', 'macosx', 'swiftc', '-sdk', sdk,
                        '-parse-as-library', '-swift-version', '5', '-warnings-as-errors',
                        '-D', 'IDECK_NATIVE_STEAM', '-module-cache-path', str(tmp / 'modules'),
                        str(source), str(fixture), '-o', str(exe)], cwd=tmp, env=env, check=True)
        subprocess.run([str(exe)], cwd=tmp, env=env, check=True, timeout=30)


if __name__ == '__main__':
    main()
