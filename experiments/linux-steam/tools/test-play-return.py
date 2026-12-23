#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception
"""Execute the diagnostic's actual finish and bounded input return on the host."""
from pathlib import Path
import argparse
import hashlib
import json
import subprocess

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument("output", type=Path)
out = parser.parse_args().output.resolve()
assert str(out).startswith("/Volumes/easystore/")
out.mkdir(mode=0o700)
source = Path(__file__).resolve().parents[1] / "tests/LabTitleClient.swift"
text = source.read_text()
body = text[text.index("    @MainActor private var finished = false"):]
fixture = out / "Return.swift"
fixture.write_text("""
import Foundation
@MainActor private var owner: Owner!
@MainActor private func ideck_air_finish() -> UInt32 { owner.finishFixture() }
@MainActor private func ideck_title_storage_refusals() -> Int { 0 }
@MainActor private func IDECKLabResumeSteamInput(_ v: Int, _ t: Int) -> Bool { owner.resume(v,t) }
@MainActor private final class Owner {
    var current: UInt32 = 7
    var holdsInput = true
    var wave: UInt32 = 7
    var live: Bool { current == wave }
    static func liveWave() -> UInt32 { 7 }
    let viewer = 9, token = 4, binding = 0, tokenString = "fixture"
    let root: URL
    init(_ root: URL) { self.root = root }
    var outcomes: [Int32] = []
    var resumed = 0, finishedCount = 0, polls = 0
    func finishFixture() -> UInt32 { finishedCount += 1; return 3 }
    func ideck_air_retirement() -> Int32 {
        polls += 1
        return outcomes.isEmpty ? 0 : outcomes.removeFirst()
    }
    func resume(_ v: Int, _ t: Int) -> Bool {
        precondition(v == viewer && t == token && live && holdsInput)
        resumed += 1
        return true
    }
    func exercise(_ safe: Bool) {
        finish("diagnostic", safeToResume: safe)
        finish("duplicate")
    }
""" + body + """
@main private struct Runner {
    @MainActor static func main() async throws {
        let base = URL(fileURLWithPath:CommandLine.arguments[1])
        for (index, sequence) in [[0,0,125],[0,126],[-1],[1],[125],[125],[0,125],[0,126],[]].enumerated() {
            let root = base.appendingPathComponent(String(index))
            try FileManager.default.createDirectory(at:root,withIntermediateDirectories:false)
            let user = Owner(root)
            owner = user
            user.outcomes = sequence.map { Int32($0) }
            user.holdsInput = index != 5
            user.exercise(index != 4)
            let receipt = root.appendingPathComponent("readback.json")
            if index == 6 || index == 7 {
                while user.polls == 0 { await Task.yield() }
                if index == 6 { user.current += 1 } else { user.holdsInput = false }
            }
            for _ in 0..<650 {
                if FileManager.default.fileExists(atPath: receipt.path) { break }
                try await Task.sleep(nanoseconds:10_000_000)
            }
            let data = try Data(contentsOf: receipt)
            let record = try JSONSerialization.jsonObject(with:data) as! [String:Any]
            let allow = index < 2
            precondition(user.finishedCount == 1 && user.resumed == (allow ? 1 : 0))
            precondition(record["input_resumed"] as? Bool == allow)
            precondition(record["gameplay_qualified"] as? Bool == false)
            precondition(record["result"] as? String == "diagnostic")
            if index < 4 { precondition(record["play_retirement"] as? Int == sequence.last) }
            if index == 8 { precondition(user.polls <= 101 && user.polls > 0) }
            print(index,user.resumed)
        }
    }
}
""")
binary = out / "control"
subprocess.run(["xcrun", "swiftc", "-module-cache-path", out / "cache", "-parse-as-library",
                "-D", "IDECK_LAB_PLAY_RETIREMENT", fixture, "-o", binary], check=True)
cases = subprocess.check_output([binary, out], text=True, timeout=15).splitlines()
assert cases == [f"{i} {int(i < 2)}" for i in range(9)]
evidence = {"scope": "Host finish and input scheduling only", "cases": cases,
            "sha256": {f.name: hashlib.sha256(f.read_bytes()).hexdigest()
                       for f in (source, fixture, Path(__file__))}}
(out / "evidence.json").write_text(json.dumps(evidence, indent=2) + "\n")
print(len(cases), "return checks")
