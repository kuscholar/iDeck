#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception
"""Test publication on an APFS host using synthetic bytes only."""
import argparse
import hashlib
from pathlib import Path
import subprocess

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument("output", type=Path)
out = parser.parse_args().output.resolve()
out.mkdir(mode=0o700)
path = Path(__file__).resolve().parents[1] / "tests/LabTitleClient.swift"
source = path.read_text()
start = source.index("    private static func publishModule(")
end = source.index("\n    }", start) + 6
fixture = out / "Probe.swift"
fixture.write_text("""import Foundation
enum Probe {
""" + source[start:end] + """
    static func run() throws {
        let fm = FileManager.default
        let root = URL(fileURLWithPath: fm.currentDirectoryPath, isDirectory: true)
        let input = root.appendingPathComponent("source")
        let output = root.appendingPathComponent("attempt")
        let bytes = try Data(contentsOf: input)
        func reject(_ s: URL, _ t: URL, _ reference: Data) {
            do { try publishModule(from: s, to: t, validated: reference) }
            catch { return }
            fatalError("Unexpected publication")
        }
        try publishModule(from: input, to: output, validated: bytes)
        reject(input, output, bytes)
        let link = root.appendingPathComponent("link")
        try fm.createSymbolicLink(at: link, withDestinationURL: input)
        reject(link, root.appendingPathComponent("unexpected"), bytes)
        reject(input, link, bytes)
        let alias = root.appendingPathComponent("alias")
        try fm.createSymbolicLink(at: alias, withDestinationURL: root)
        reject(input, alias.appendingPathComponent("escaped"), bytes)
        reject(input, root.appendingPathComponent("mismatch"), Data([0]))
    }
}
try Probe.run()
""")
tool = out / "probe"
subprocess.run(["xcrun", "swiftc", "-module-cache-path", out / "modules",
                fixture, "-o", tool], check=True, timeout=90)
original, attempt = out / "source", out / "attempt"
data = hashlib.shake_256(b"lab module test").digest(26_547_864)
original.write_bytes(data)
subprocess.run([tool], cwd=out, check=True, timeout=20)
assert not (out / "unexpected").exists() and not (out / "escaped").exists()
assert (out / "link").is_symlink()
assert original.read_bytes() == attempt.read_bytes() == data
assert original.stat().st_ino != attempt.stat().st_ino
with attempt.open("r+b") as f:
    f.write(b"isolated")
assert original.read_bytes() == data and attempt.read_bytes() == b"isolated" + data[8:]
print("Independent writes, collisions, symlinks and changed bytes checked")
