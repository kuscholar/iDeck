// SPDX-License-Identifier: GPL-3.0-or-later
// iDeck integration of slashplayed's local peer and extension handoff design.
// https://github.com/paulstraw/slashplayed/blob/8f77a0a4304f55bff8fffdbb97cdada1edcfc63f/apps/client/spwireguard.swift
// Copyright (c) 2026 Straw Dynamics (MIT), see Notices/Slashplayed-MIT.txt.
import CryptoKit
import Foundation

#if IDECK_TUNNEL_HELPER
// The extension services one request and exits. It must release the socket
// *before* sending the terminal status back to the launcher.
private var activePeer: SPWGReflector?

@_cdecl("ideck_peer_begin")
public func beginPeer(_ request: NSDictionary) -> Bool {
    guard let config = request as? [String: Any], let peer = SPWGReflector(config),
          peer.start(bindWait: 1) else { return false }
    activePeer = peer
    return peer.waitReady(3)
}

@_cdecl("ideck_peer_end")
public func endPeer() {
    activePeer?.stop()
    activePeer = nil
}
#else
enum WireGuardTunnel {
    private static let queue = DispatchQueue(label: "iDeck.loopback")
    private static let port = 51940
    private static let listenPort = 51941
    private static var peer: SPWGReflector?
    private static var inHelper = false
    private static let storage = FileManager.default.urls(for: .applicationSupportDirectory,
                                                          in: .userDomainMask)[0]
        .appendingPathComponent("LocalTunnel", isDirectory: true)
    private static let keys = storage.appendingPathComponent("keys.plist")
    private static let exports = FileManager.default.temporaryDirectory
        .appendingPathComponent("iDeck-WireGuard", isDirectory: true)
    private static let clearOldExport: Void = {
        try? FileManager.default.removeItem(at: exports)
    }()

    private struct Keys: Codable {
        let local: Data
        let tunnel: Data
        typealias Key = Curve25519.KeyAgreement.PrivateKey

        func request() throws -> [String: Any] {
            let remote = try Key(rawRepresentation: tunnel)
            return ["key": local, "peer": remote.publicKey.rawRepresentation,
                    "port": port, "peerPort": listenPort]
        }

        func profile() throws -> Data {
            let localPublic = try Key(rawRepresentation: local).publicKey
            let remote = try Key(rawRepresentation: tunnel)
            return Data("""
            [Interface]
            PrivateKey = \(remote.rawRepresentation.base64EncodedString())
            Address = 10.7.0.10/32
            ListenPort = \(listenPort)

            [Peer]
            PublicKey = \(localPublic.rawRepresentation.base64EncodedString())
            AllowedIPs = 10.7.0.1/32
            Endpoint = 127.0.0.1:\(port)

            """.utf8)
        }
    }

    static var isConfigured: Bool {
        FileManager.default.fileExists(atPath: keys.path)
    }

    private static func read() throws -> Keys {
        try PropertyListDecoder().decode(Keys.self, from: Data(contentsOf: keys))
    }

    private static func save(_ data: Data, at file: URL) throws {
        try data.write(to: file, options: [.atomic, .completeFileProtection])
        try FileManager.default.setAttributes([.posixPermissions: 0o600], ofItemAtPath: file.path)
    }

    // The export includes only the WireGuard side's private key. Neither key
    // belongs in Documents, backups, diagnostics or the public Clash profile.
    static func profileURL() throws -> URL {
        try queue.sync {
            _ = clearOldExport
            let fm = FileManager.default
            let attributes: [FileAttributeKey: Any] = [.posixPermissions: 0o700]
            if !isConfigured {
                var folder = storage
                try fm.createDirectory(at: folder, withIntermediateDirectories: true, attributes: attributes)
                var flags = URLResourceValues()
                flags.isExcludedFromBackup = true
                try folder.setResourceValues(flags)
                let pair = Keys(local: Keys.Key().rawRepresentation, tunnel: Keys.Key().rawRepresentation)
                try save(PropertyListEncoder().encode(pair), at: keys)
            }
            let dir = exports.appendingPathComponent(UUID().uuidString, isDirectory: true)
            try fm.createDirectory(at: dir, withIntermediateDirectories: true, attributes: attributes)
            let file = dir.appendingPathComponent("iDeck.conf")
            do {
                try save(read().profile(), at: file)
                return file
            } catch {
                try? fm.removeItem(at: dir)
                throw error
            }
        }
    }

    // A saved profile does not mean WireGuard is the selected VPN.
    private static var routed: Bool {
        guard isConfigured, let route = LoopbackProbe.route() else { return false }
        return route.isVPN && route.address == "10.7.0.10"
    }

    static func ensureRunning() {
        queue.async {
            _ = clearOldExport
            guard !inHelper else { return }
            guard routed else {
                peer?.stop()
                peer = nil
                return
            }
            guard peer == nil, let config = try? read().request(),
                  let next = SPWGReflector(config), next.start(bindWait: 0) else { return }
            peer = next
        }
    }

    fileprivate static func handoff() -> NSDictionary? {
        queue.sync {
            guard !inHelper, routed, let config = try? read().request() else { return nil }
            inHelper = true
            peer?.stop()
            peer = nil
            return config as NSDictionary
        }
    }

    fileprivate static func resume() {
        queue.async {
            inHelper = false
            ensureRunning()
        }
    }
}

@_cdecl("ideck_tunnel_handoff")
public func handoffTunnel() -> NSDictionary? { WireGuardTunnel.handoff() }

@_cdecl("ideck_tunnel_resume")
public func resumeTunnel() { WireGuardTunnel.resume() }
#endif
