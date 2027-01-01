// SPDX-License-Identifier: GPL-3.0-or-later
// Madeira Converter Exception: see LICENSE-EXCEPTION.md

import Darwin
import Foundation

enum LocalTunnel {
    /// A standalone local file for Clash Mi and Clash Meta. The host app may
    /// override TUN routes, so explicitly send any other traffic directly.
    /// Thanks to DroidDeck for the Clash Mi direct-proxy import workaround
    /// (DroidDeck-iOS 59ea9b4, app/loopback.yaml) and iLoader X for documenting
    /// both clients (https://iamgasgass.github.io/iLoaderX/loopback.html).
    static func clashProfileURL() throws -> URL {
        let profile = """
        # iDeck local loopback for Clash Mi and Clash Meta
        mode: rule
        allow-lan: false
        proxies:
          - name: iDeck Direct
            type: direct
        tun:
          enable: true
          stack: gvisor
          auto-route: true
          route-address: [\(LoopbackProbe.address)/32]
          loopback-address: [\(LoopbackProbe.address)]
        rules:
          - MATCH,DIRECT

        """
        let url = FileManager.default.temporaryDirectory.appendingPathComponent("iDeck.yaml")
        try profile.write(to: url, atomically: true, encoding: .utf8)
        return url
    }

    private static func localAddress(_ fd: Int32) -> sockaddr_in? {
        var addr = sockaddr_in()
        var len = socklen_t(MemoryLayout<sockaddr_in>.size)
        let result = withUnsafeMutablePointer(to: &addr) {
            $0.withMemoryRebound(to: sockaddr.self, capacity: 1) { getsockname(fd, $0, &len) }
        }
        return result == 0 ? addr : nil
    }

    /// Mihomo swaps the source and destination IPs, preserving both TCP ports.
    /// See github.com/MetaCubeX/sing-tun v0.4.30, stack_gvisor_tcp.go.
    /// Listen only on the selected tunnel address, on a short-lived random port.
    /// No application data is sent until our own listener sees the expected peer.
    static func reflect(from source: String, to destination: sockaddr_in, until deadline: TimeInterval) -> Bool {
        var local = destination
        local.sin_port = 0
        guard inet_pton(AF_INET, source, &local.sin_addr) == 1,
              local.sin_addr.s_addr != INADDR_ANY else { return false }
        func bindLocal(_ fd: Int32) -> Bool {
            withUnsafePointer(to: &local) {
                $0.withMemoryRebound(to: sockaddr.self, capacity: 1) {
                    Darwin.bind(fd, $0, socklen_t(MemoryLayout<sockaddr_in>.size)) == 0
                }
            }
        }
        let listener = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP)
        guard listener >= 0 else { return false }
        defer { close(listener) }
        guard fcntl(listener, F_SETFL, O_NONBLOCK) == 0, bindLocal(listener),
              let bound = localAddress(listener), bound.sin_port != destination.sin_port,
              listen(listener, 1) == 0 else { return false }

        let client = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP)
        guard client >= 0 else { return false }
        defer { close(client) }
        var target = destination
        target.sin_port = bound.sin_port
        guard bindLocal(client),
              LoopbackProbe.connectTCP(client, to: target, until: deadline) == nil,
              let sender = localAddress(client),
              LoopbackProbe.ready(listener, for: Int16(POLLIN), until: deadline) else { return false }

        var peer = sockaddr_in()
        var len = socklen_t(MemoryLayout<sockaddr_in>.size)
        let incoming = withUnsafeMutablePointer(to: &peer) {
            $0.withMemoryRebound(to: sockaddr.self, capacity: 1) { accept(listener, $0, &len) }
        }
        guard incoming >= 0 else { return false }
        defer { close(incoming) }
        guard peer.sin_addr.s_addr == target.sin_addr.s_addr,
              peer.sin_port == sender.sin_port,
              fcntl(incoming, F_SETFL, O_NONBLOCK) == 0 else { return false }

        let challenge = withUnsafeBytes(of: UUID().uuid) { Array($0) }
        guard send(client, challenge, challenge.count, 0) == challenge.count else { return false }
        var reply = [UInt8](repeating: 0, count: challenge.count)
        var offset = 0
        while offset < challenge.count {
            guard LoopbackProbe.ready(incoming, for: Int16(POLLIN), until: deadline) else { return false }
            let count = reply.withUnsafeMutableBytes {
                recv(incoming, $0.baseAddress!.advanced(by: offset), $0.count - offset, 0)
            }
            guard count > 0 else { return false }
            offset += count
        }
        return reply == challenge
    }
}
