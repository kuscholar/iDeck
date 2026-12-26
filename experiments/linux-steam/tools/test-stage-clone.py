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
start = source.index("    private static func verifyModule(")
publish = source.index("    private static func publishModule(", start)
end = source.index("\n    }", publish) + 6
fixture = out / "Probe.swift"
fixture.write_text("""import Foundation
import CryptoKit
enum Probe {
""" + source[start:end] + """
    static func run() throws {
        let fm = FileManager.default
        let root = URL(fileURLWithPath: fm.currentDirectoryPath, isDirectory: true)
        let input = root.appendingPathComponent("source")
        let output = root.appendingPathComponent("attempt")
        let bytes = try Data(contentsOf: input)
        func pin(_ b: Data) -> String {
            SHA256.hash(data: b).map { String(format: "%02x", $0) }.joined()
        }
        var steps: [Int] = []
        try verifyStagedModule(input, under: root, size: bytes.count, pin: pin(bytes)) { steps.append($0) }
        precondition(steps == [0, 1, 2, 3])
        let failed = root.appendingPathComponent("failed")
        for size in [1, 65535, 65536, 65537, 131072] {
            let part = bytes.prefix(size)
            try part.write(to: failed)
            try verifyStagedModule(failed, under: root, size: size, pin: pin(part))
            for wrong in [size - 1, size + 1] {
                do { try verifyStagedModule(failed, under: root, size: wrong, pin: pin(part)); fatalError("wrong size") }
                catch { precondition((error as NSError).code == Int(ESTALE)) }
            }
            do { try verifyStagedModule(failed, under: root, size: size, pin: pin(bytes)); fatalError("wrong digest") }
            catch { precondition((error as NSError).code == Int(ESTALE)) }
        }
        func reject(_ s: URL, _ t: URL, _ reference: Data) {
            do { try publishModule(from: s, to: t, under: root, size: reference.count, pin: pin(reference)) }
            catch { return }
            fatalError("Unexpected publication")
        }
        var result: [Int32] = []
        try publishModule(from: input, to: output, under: root, size: bytes.count, pin: pin(bytes)) { result.append($0) }
        precondition(result.count == 1)
        if let simulated = ProcessInfo.processInfo.environment["LAB_CLONE_ERROR"] {
            precondition(result == [Int32(simulated)!])
        }
        reject(input, output, bytes)
        let link = root.appendingPathComponent("link")
        try fm.createSymbolicLink(at: link, withDestinationURL: input)
        reject(link, root.appendingPathComponent("unexpected"), bytes)
        reject(input, link, bytes)
        do { try verifyStagedModule(link, under: root, size: bytes.count, pin: pin(bytes)); fatalError("link") }
        catch { precondition((error as NSError).code == Int(ELOOP)) }
        let alias = root.appendingPathComponent("alias")
        try fm.createSymbolicLink(at: alias, withDestinationURL: root)
        // The container alias can precede support. Aliases below support must fail.
        let support = root.appendingPathComponent("support")
        try fm.createDirectory(at: support, withIntermediateDirectories: false)
        let viaAlias = alias.appendingPathComponent("support")
        let fixture = viaAlias.appendingPathComponent("fixture")
        try bytes.write(to: fixture)
        do { try verifyModule(fixture.path, under: AT_FDCWD, size: bytes.count, pin: pin(bytes))
            fatalError("absolute alias") }
        catch { precondition((error as NSError).code == Int(ELOOP)) }
        try verifyStagedModule(fixture, under: viaAlias, size: bytes.count, pin: pin(bytes))
        let staged = viaAlias.appendingPathComponent("staged")
        // Keep publication's independent canonical-path requirement.
        do {
            try publishModule(from: fixture, to: staged, under: viaAlias, size: bytes.count, pin: pin(bytes))
            fatalError("noncanonical publication")
        } catch { precondition((error as NSError).code == Int(ESTALE)) }
        try publishModule(from: support.appendingPathComponent("fixture"),
                          to: support.appendingPathComponent("staged"),
                          under: support, size: bytes.count, pin: pin(bytes))
        try verifyStagedModule(staged, under: viaAlias, size: bytes.count, pin: pin(bytes))
        func refusePath(_ file: URL, under base: URL) {
            do { try verifyStagedModule(file, under: base, size: bytes.count, pin: pin(bytes)) }
            catch { return }
            fatalError("unexpected path")
        }
        refusePath(alias.appendingPathComponent("source"), under: root)
        refusePath(input, under: support)
        refusePath(support.appendingPathComponent("../source"), under: support)
        refusePath(alias.appendingPathComponent("source"), under: alias)
        reject(input, alias.appendingPathComponent("escaped"), bytes)
        reject(input, root.appendingPathComponent("mismatch"), Data(repeating: 0, count: bytes.count))
        reject(alias.appendingPathComponent("source"), root.appendingPathComponent("unexpected"), bytes)
        reject(input, root.appendingPathComponent("../escaped"), bytes)
        let sub = root.appendingPathComponent("folder")
        try fm.createDirectory(at: sub, withIntermediateDirectories: false)
        let nested = sub.appendingPathComponent("nested")
        try publishModule(from: input, to: nested, under: root, size: bytes.count, pin: pin(bytes))
        let published = try Data(contentsOf: nested)
        precondition(published == bytes)
        let dangling = sub.appendingPathComponent("dangling")
        try fm.createSymbolicLink(at: dangling, withDestinationURL: root.appendingPathComponent("unexpected"))
        reject(input, dangling, bytes)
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
import errno
import os
# Replace only the syscall in a synthetic fixture, using the actual Swift publisher.
mock = fixture.read_text().replace("clonefileat(src, input, dst, output, flags)",
    "simulate(flags)").replace("enum Probe {", """
func simulate(_ flags: UInt32) -> Int32 {
    errno = Int32(ProcessInfo.processInfo.environment["LAB_CLONE_ERROR"]!)!
    return -1
}
enum Probe {
""")
mock = mock.replace("        var result: [Int32] = []", """
        if ProcessInfo.processInfo.environment["LAB_REFUSE"] != nil {
            reject(input, output, bytes)
            precondition(!fm.fileExists(atPath: output.path))
            return
        }
        var result: [Int32] = []
""")
test = out / "Fallback.swift"
test.write_text(mock)
subprocess.run(["xcrun", "swiftc", "-module-cache-path", out / "modules",
                test, "-o", out / "fallback"], check=True, timeout=90)
for code in [errno.EPERM, errno.EINVAL, errno.ENOSYS, errno.EXDEV, errno.ENOTSUP,
             errno.EEXIST, errno.ENOSPC, errno.EIO, errno.ELOOP, errno.EACCES]:
    case = out / str(code)
    case.mkdir()
    (case / "source").write_bytes(data)
    env = dict(os.environ, LAB_CLONE_ERROR=str(code))
    refuse = code in [errno.EEXIST, errno.ENOSPC, errno.EIO, errno.ELOOP, errno.EACCES]
    if refuse:
        env["LAB_REFUSE"] = "1"
    subprocess.run([out / "fallback"], cwd=case, env=env, check=True, timeout=20)
    assert (case / "source").read_bytes() == data
    if not refuse:
        assert (case / "attempt").read_bytes() == data
        assert not (case / "unexpected").exists() and not (case / "escaped").exists()
print("Real publication, five exclusive fallbacks and five refusals checked")
