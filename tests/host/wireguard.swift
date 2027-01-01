// SPDX-License-Identifier: GPL-3.0-or-later
// Exercise the vendored SPWGReflector on macOS without device or tunnel credentials.
import CryptoKit
import Darwin
import Foundation

private typealias Key = Curve25519.KeyAgreement.PrivateKey

private func ephemeralPort(_ fd: Int32) -> Int {
    precondition(fd >= 0, "UDP socket failed")
    var address = sockaddr_in()
    address.sin_len = UInt8(MemoryLayout<sockaddr_in>.size)
    address.sin_family = sa_family_t(AF_INET)
    address.sin_addr.s_addr = inet_addr("127.0.0.1")
    var size = socklen_t(address.sin_len)
    withUnsafeMutablePointer(to: &address) { pointer in
        pointer.withMemoryRebound(to: sockaddr.self, capacity: 1) {
            precondition(bind(fd, $0, size) == 0, "Loopback bind failed")
            precondition(getsockname(fd, $0, &size) == 0, "Cannot read port")
        }
    }
    return Int(UInt16(bigEndian: address.sin_port))
}

private func ports() -> (Int, Int) {
    // Keep both reservations open until the kernel has assigned distinct ports.
    let a = socket(AF_INET, SOCK_DGRAM, 0)
    let b = socket(AF_INET, SOCK_DGRAM, 0)
    defer { close(a); close(b) }
    return (ephemeralPort(a), ephemeralPort(b))
}

@main
private struct ReflectorTest {
    static func main() {
        let (left, right) = ports()
        let a = Key(), b = Key()

        func check(matching: Bool) {
            let first = SPWGReflector(["port": left, "peerPort": right, "key": a.rawRepresentation,
                                       "peer": (matching ? b : Key()).publicKey.rawRepresentation])!
            let second = SPWGReflector(["port": right, "peerPort": left, "key": b.rawRepresentation,
                                        "peer": a.publicKey.rawRepresentation])!
            precondition(first.start(bindWait: 0), "Cannot bind first port")
            defer { first.stop() }
            precondition(second.start(bindWait: 0), "Cannot bind second port")
            defer { second.stop() }
            let timeout = matching ? 7.0 : 0.5
            precondition(first.waitReady(timeout) == matching, "Unexpected first readiness")
            precondition(second.waitReady(timeout) == matching, "Unexpected second readiness")
            precondition(first.connected == matching && second.connected == matching)
        }

        check(matching: true)
        check(matching: true) // New instances must immediately reuse both stopped ports.
        check(matching: false)
        print("WireGuard loopback readiness, port reuse and wrong-peer checks passed")
    }
}
