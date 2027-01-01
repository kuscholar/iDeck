#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Exercise iDeck's profile and handoff on macOS with isolated, disposable storage."""
import argparse
import os
import shutil
import re
from pathlib import Path
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[2]
NATIVE = ROOT / "app/NativeSteam"
fixture = r'''
import Foundation
import CryptoKit

enum LoopbackProbe {
    struct Route { let isVPN: Bool; let address: String }
    static var selected: Route?
    static func route() -> Route? { selected }
}

let fm = FileManager.default
let root = URL(fileURLWithPath: fm.currentDirectoryPath)
let stale = root.appendingPathComponent("iDeck-WireGuard/stale")
try fm.createDirectory(at: stale, withIntermediateDirectories: true)
precondition(!WireGuardTunnel.isConfigured && handoffTunnel() == nil)
let file = try WireGuardTunnel.profileURL()
let second = try WireGuardTunnel.profileURL()
let config = try Data(contentsOf: file)
let reexport = try Data(contentsOf: second)
precondition(config == reexport && file != second)
precondition(file.lastPathComponent == "iDeck.conf" && WireGuardTunnel.isConfigured)
precondition(!fm.fileExists(atPath: stale.path))
for url in [file, second, root.appendingPathComponent("LocalTunnel/keys.plist")] {
    let attrs = try fm.attributesOfItem(atPath: url.path)
    precondition((attrs[.posixPermissions] as? NSNumber)?.intValue == 0o600)
}
let lines = String(decoding: config, as: UTF8.self).split(separator: "\n").map(String.init)
precondition(lines.count == 8 && lines[0] == "[Interface]" && lines[4] == "[Peer]")
precondition(lines[2] == "Address = 10.7.0.10/32" && lines[6] == "AllowedIPs = 10.7.0.1/32")
precondition(lines[1].hasPrefix("PrivateKey = ") && lines[5].hasPrefix("PublicKey = "))
for route in [LoopbackProbe.Route(isVPN: false, address: "10.7.0.10"),
              LoopbackProbe.Route(isVPN: true, address: "172.19.0.1"),
              LoopbackProbe.Route(isVPN: true, address: "10.7.1.1")] {
    LoopbackProbe.selected = route
    precondition(handoffTunnel() == nil)
}
LoopbackProbe.selected = .init(isVPN: true, address: "10.7.0.10")
let request = handoffTunnel()!
precondition(handoffTunnel() == nil)
let port = request["port"] as! Int
let listen = request["peerPort"] as! Int
precondition(port != listen && lines[3] == "ListenPort = \(listen)")
precondition(lines[7] == "Endpoint = 127.0.0.1:\(port)")
let local = try Curve25519.KeyAgreement.PrivateKey(rawRepresentation: request["key"] as! Data)
let secret = Data(base64Encoded: String(lines[1].dropFirst("PrivateKey = ".count)))!
let remote = try Curve25519.KeyAgreement.PrivateKey(rawRepresentation: secret)
precondition(lines[5] == "PublicKey = \(local.publicKey.rawRepresentation.base64EncodedString())")
precondition(remote.publicKey.rawRepresentation == request["peer"] as? Data)
precondition(local.rawRepresentation != secret)
print("PASS private export, stale export cleanup, stable keys, local-only route and helper handoff")
'''

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument("--interop", action="store_true",
                    help="also exercise the peer against wireguard-go (requires Go 1.23.1 or newer)")
args = parser.parse_args()
with tempfile.TemporaryDirectory(prefix="ideck-wg-") as work:
    tmp = Path(work).resolve()
    source = (NATIVE / "WireGuardTunnel.swift").read_text()
    for pattern in [r"FileManager\.default\.urls\(for: \.applicationSupportDirectory,\s+in: \.userDomainMask\)\[0\]",
                    r"FileManager\.default\.temporaryDirectory"]:
        source, count = re.subn(pattern, "URL(fileURLWithPath: FileManager.default.currentDirectoryPath)", source)
        if count != 1:
            raise RuntimeError("Cannot isolate the WireGuard profile store")
    (tmp / "WireGuardTunnel.swift").write_text(source)
    (tmp / "main.swift").write_text(fixture)
    env = dict(os.environ, TMPDIR=str(tmp))
    subprocess.run(["xcrun", "--sdk", "macosx", "swiftc", "-swift-version", "5",
                    "-module-cache-path", str(tmp / "modules"), "main.swift",
                    "WireGuardTunnel.swift", str(NATIVE / "spwg.swift"), "-o", "check"],
                   cwd=tmp, env=env, check=True)
    subprocess.run([str(tmp / "check")], cwd=tmp, env=env, check=True, timeout=10)

    if args.interop:
        # Include both halves so the test can exercise ownership transitions
        # while using a single profile. iOS builds the halves separately.
        package = ROOT / "tests/host/wireguard-interop"
        for name in ("main.swift", "go.mod", "go.sum", "verify.go"):
            shutil.copyfile(package / name, tmp / name)
        for directive in ("#if IDECK_TUNNEL_HELPER", "#else", "#endif"):
            if source.count(directive) != 1:
                raise RuntimeError("Check host and helper build conditions")
            source = source.replace(directive, "")
        (tmp / "Joined.swift").write_text(source)
        subprocess.run(["xcrun", "--sdk", "macosx", "swiftc", "-swift-version", "5",
                        "-O", "-module-cache-path", str(tmp / "modules"), "main.swift",
                        "Joined.swift", str(NATIVE / "spwg.swift"), "-o", "peer"],
                       cwd=tmp, env=env, check=True)
        # Go intentionally ignores a module located directly in TMPDIR.
        (tmp / "work").mkdir()
        env.update(GOWORK="off", TMPDIR=str(tmp / "work"))
        subprocess.run(["go", "build", "-mod=readonly", "-o", "interop", "verify.go"],
                       cwd=tmp, env=env, check=True)
        subprocess.run([str(tmp / "interop")], cwd=tmp, env=env, check=True, timeout=45)
