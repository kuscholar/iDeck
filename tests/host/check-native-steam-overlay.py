#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
# Madeira Converter Exception: see LICENSE-EXCEPTION.md
"""Compile the native overlay's actual docking math on macOS. No UI or device."""
import argparse
from pathlib import Path
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[2]
SOURCE = (ROOT / 'app/NativeSteam/Overlay.swift').read_text()
DOCK = SOURCE[SOURCE.index('private struct OverlayDock {'):SOURCE.index('@MainActor\nprivate final class FloatingMenu')]
TEST = """
func check(_ area: CGRect) {
    let radius = OverlayDock.diameter / 2
    for left in [true, false] {
        for value: CGFloat in [-5, 0, 0.5, 1, 5, .nan] {
            let dock = OverlayDock(area: area, left: left, fraction: value)
            let point = dock.parked { _ in false }
            precondition(point.x == (left ? area.minX + radius : area.maxX - radius))
            precondition(point.y >= area.minY + radius && point.y <= area.maxY - radius)
            let inward = dock.parked { abs($0.x - point.x) < 60 }
            precondition(abs(inward.x - point.x) >= 60 && inward.y == point.y)
            precondition((inward.x < area.midX) == left)
            precondition(dock.parked { _ in true } == point)
            for height: CGFloat in [104, 236, 290, 1000] {
                let frame = dock.panelFrame(at: inward, height: height)
                precondition(area.contains(frame) && frame.height == min(height, area.height))
            }
            let opposite = dock.dropping(at: CGPoint(x: left ? area.maxX : area.minX, y: area.midY))
            precondition(opposite.left != left && opposite.fraction == 0.5)
            let rotated = OverlayDock(area: CGRect(x: 8, y: 65, width: 410, height: 800),
                                      left: opposite.left, fraction: opposite.fraction)
            precondition(rotated.parked { _ in false }.y == rotated.area.midY)
        }
    }
}
check(CGRect(x: 67, y: 8, width: 822, height: 405))
check(CGRect(x: 20, y: 12, width: 528, height: 258))
check(CGRect(x: 8, y: 60, width: 304, height: 480))
print("PASS dock side, clamping, restored position, occupied controls and short panels")
"""

if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--workdir', type=Path)
    args = parser.parse_args()
    if args.workdir:
        args.workdir.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(prefix='ideck-overlay-', dir=args.workdir) as work:
        tmp = Path(work)
        swift = tmp / 'main.swift'
        swift.write_text('import Foundation\nimport CoreGraphics\n' + DOCK + TEST)
        exe = tmp / 'test'
        subprocess.run(['xcrun', '--sdk', 'macosx', 'swiftc', '-module-cache-path', str(tmp / 'modules'),
                        str(swift), '-o', str(exe)], check=True)
        subprocess.run([str(exe)], check=True, timeout=10)
