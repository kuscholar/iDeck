// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Straw Dynamics. See Notices/Slashplayed-MIT.txt.
// https://github.com/paulstraw/slashplayed/blob/8f77a0a4304f55bff8fffdbb97cdada1edcfc63f/apps/client/spwg.swift
// Upstream comments below describe slashplayed. See WireGuardTunnel.swift for iDeck integration.
// spwg: the device's end of a WireGuard loopback, for the official WireGuard app (issue #171). Built into the
// launcher (build-launcher.sh; spwireguard.swift holds its keys and config) and the JIT helper
// (build-helper.sh), with Foundation and CryptoKit only: no Rust, since the helper links idevice's std and the
// launcher spapple's.
//
// A WireGuard tunnel alone never loops back: the app's tunnel sends what's routed into it (10.7.0.1) to its
// peer, encrypted. So the peer is this, a WireGuard endpoint of our own on 127.0.0.1 (SideStore's em_proxy
// idea, written anew: em_proxy is AGPL). It decrypts each packet, swaps its IPv4 source and destination,
// and sends it back through the tunnel, so the device's own RemotePairing service sees a connection from
// 10.7.0.1 to the tunnel's address and answers it, as through LocalDevVPN (which swaps in its own packet
// tunnel, LocalDevVPN's TunnelProv). The swap needs no checksum change: IPv4's header checksum and TCP's and
// UDP's pseudo-header sums add the two addresses, in either order.
//
// It works only while a process runs it, and the launcher can't be the one throughout: the helper services
// the launcher's prepare stop with the launcher stopped, its threads with it, and the stop's memory writes go
// through this tunnel. So the helper runs its own for each request, and the launcher runs one only while no
// request is out (spwireguard.swift's sp_wg_pause), for its own connects (spvpn.m's wait). One UDP port, one
// at a time: each waits for the other's to close it.
//
// Each run is new to the WireGuard app, so it starts a handshake itself (as WireGuard's initiator) to the
// tunnel's ListenPort, which the config sets (spwireguard.swift), and the app's next packet goes through on
// the new session instead of waiting out WireGuard's 15 s retry. It answers the app's handshakes too
// (responder), and takes the app's address from any packet it can authenticate.
//
// The protocol is WireGuard's (Noise_IKpsk2_25519_ChaChaPoly_BLAKE2s, no preshared key, wireguard.com/papers/
// wireguard.pdf section 5): the handshake, transport data, and keepalives. Not the cookie reply: a loopback
// peer is never under load. No replay window either: what comes in is only this device's own traffic to
// itself, and TCP drops a repeated segment anyway. Keys are never logged, nor anything derived from them.
import CryptoKit
import Foundation

// ---- BLAKE2s (RFC 7693), WireGuard's hash: CryptoKit has none.

struct Blake2s {
    private static let iv: [UInt32] = [0x6A09_E667, 0xBB67_AE85, 0x3C6E_F372, 0xA54F_F53A,
                                       0x510E_527F, 0x9B05_688C, 0x1F83_D9AB, 0x5BE0_CD19]
    private static let sigma: [[Int]] = [
        [0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15], [14, 10, 4, 8, 9, 15, 13, 6, 1, 12, 0, 2, 11, 7, 5, 3],
        [11, 8, 12, 0, 5, 2, 15, 13, 10, 14, 3, 6, 7, 1, 9, 4], [7, 9, 3, 1, 13, 12, 11, 14, 2, 6, 5, 10, 4, 0, 15, 8],
        [9, 0, 5, 7, 2, 4, 10, 15, 14, 1, 11, 12, 6, 8, 3, 13], [2, 12, 6, 10, 0, 11, 8, 3, 4, 13, 7, 5, 15, 14, 1, 9],
        [12, 5, 1, 15, 14, 13, 4, 10, 0, 7, 6, 3, 9, 2, 8, 11], [13, 11, 7, 14, 12, 1, 3, 9, 5, 0, 15, 4, 8, 6, 2, 10],
        [6, 15, 14, 9, 11, 3, 0, 8, 12, 2, 13, 7, 1, 4, 10, 5], [10, 2, 8, 4, 7, 6, 1, 5, 15, 11, 9, 14, 3, 12, 13, 0],
    ]
    private var h: [UInt32]
    private var t: UInt64 = 0
    private var buf: [UInt8] = []
    private let outlen: Int

    init(outlen: Int = 32, key: [UInt8] = []) {
        self.outlen = outlen
        h = Self.iv
        h[0] ^= 0x0101_0000 ^ UInt32(key.count << 8) ^ UInt32(outlen)
        // A key is the first block, padded with zeros.
        if !key.isEmpty { buf = key + [UInt8](repeating: 0, count: 64 - key.count) }
    }

    mutating func update(_ data: [UInt8]) {
        for byte in data {
            // A full block waits for the next byte: the last block is compressed differently (finish).
            if buf.count == 64 {
                t += 64
                compress(buf, last: false)
                buf.removeAll(keepingCapacity: true)
            }
            buf.append(byte)
        }
    }

    mutating func finish() -> [UInt8] {
        t += UInt64(buf.count)
        compress(buf + [UInt8](repeating: 0, count: 64 - buf.count), last: true)
        var out: [UInt8] = []
        for word in h { for i in 0..<4 { out.append(UInt8(truncatingIfNeeded: word >> (8 * i))) } }
        return Array(out.prefix(outlen))
    }

    private mutating func compress(_ block: [UInt8], last: Bool) {
        var m = [UInt32](repeating: 0, count: 16)
        for i in 0..<16 {
            m[i] = UInt32(block[4 * i]) | UInt32(block[4 * i + 1]) << 8 | UInt32(block[4 * i + 2]) << 16 | UInt32(block[4 * i + 3]) << 24
        }
        var v = h + Self.iv
        v[12] ^= UInt32(truncatingIfNeeded: t)
        v[13] ^= UInt32(truncatingIfNeeded: t >> 32)
        if last { v[14] = ~v[14] }
        func rotr(_ x: UInt32, _ n: UInt32) -> UInt32 { x >> n | x << (32 - n) }
        func g(_ a: Int, _ b: Int, _ c: Int, _ d: Int, _ x: UInt32, _ y: UInt32) {
            v[a] = v[a] &+ v[b] &+ x; v[d] = rotr(v[d] ^ v[a], 16)
            v[c] = v[c] &+ v[d]; v[b] = rotr(v[b] ^ v[c], 12)
            v[a] = v[a] &+ v[b] &+ y; v[d] = rotr(v[d] ^ v[a], 8)
            v[c] = v[c] &+ v[d]; v[b] = rotr(v[b] ^ v[c], 7)
        }
        for s in Self.sigma {
            g(0, 4, 8, 12, m[s[0]], m[s[1]]); g(1, 5, 9, 13, m[s[2]], m[s[3]])
            g(2, 6, 10, 14, m[s[4]], m[s[5]]); g(3, 7, 11, 15, m[s[6]], m[s[7]])
            g(0, 5, 10, 15, m[s[8]], m[s[9]]); g(1, 6, 11, 12, m[s[10]], m[s[11]])
            g(2, 7, 8, 13, m[s[12]], m[s[13]]); g(3, 4, 9, 14, m[s[14]], m[s[15]])
        }
        for i in 0..<8 { h[i] ^= v[i] ^ v[i + 8] }
    }

    static func hash(_ parts: [UInt8]...) -> [UInt8] {
        var b = Blake2s()
        for p in parts { b.update(p) }
        return b.finish()
    }
}

// ---- WireGuard's primitives (the paper's section 5.4)

enum WG {
    static let construction = Array("Noise_IKpsk2_25519_ChaChaPoly_BLAKE2s".utf8)
    static let identifier = Array("WireGuard v1 zx2c4 Jason@zx2c4.com".utf8)
    static let labelMac1 = Array("mac1----".utf8)

    static func hmac(_ key: [UInt8], _ data: [UInt8]) -> [UInt8] {
        let k = key + [UInt8](repeating: 0, count: 64 - key.count)
        return Blake2s.hash(k.map { $0 ^ 0x5C }, Blake2s.hash(k.map { $0 ^ 0x36 }, data))
    }

    // KDF_n: n 32-byte outputs, chained HMACs of the extract.
    static func kdf(_ n: Int, _ key: [UInt8], _ input: [UInt8]) -> [[UInt8]] {
        let prk = hmac(key, input)
        var out: [[UInt8]] = []
        var prev: [UInt8] = []
        for i in 1...n {
            prev = hmac(prk, prev + [UInt8(i)])
            out.append(prev)
        }
        return out
    }

    static func mac(_ key: [UInt8], _ data: [UInt8]) -> [UInt8] {
        var b = Blake2s(outlen: 16, key: key)
        b.update(data)
        return b.finish()
    }

    // ChaCha20-Poly1305 with WireGuard's nonce: 32 zero bits, then the 64-bit counter, little-endian.
    private static func nonce(_ counter: UInt64) -> ChaChaPoly.Nonce {
        var n = [UInt8](repeating: 0, count: 12)
        for i in 0..<8 { n[4 + i] = UInt8(truncatingIfNeeded: counter >> (8 * i)) }
        return try! ChaChaPoly.Nonce(data: n)
    }

    static func seal(_ key: [UInt8], _ counter: UInt64, _ plain: [UInt8], _ ad: [UInt8]) -> [UInt8] {
        let box = try! ChaChaPoly.seal(plain, using: SymmetricKey(data: key), nonce: nonce(counter), authenticating: ad)
        return Array(box.ciphertext) + Array(box.tag)
    }

    static func open(_ key: [UInt8], _ counter: UInt64, _ sealed: ArraySlice<UInt8>, _ ad: [UInt8]) -> [UInt8]? {
        guard sealed.count >= 16,
              let box = try? ChaChaPoly.SealedBox(nonce: nonce(counter), ciphertext: sealed.dropLast(16), tag: sealed.suffix(16)),
              let plain = try? ChaChaPoly.open(box, using: SymmetricKey(data: key), authenticating: ad) else { return nil }
        return Array(plain)
    }

    static func dh(_ priv: Curve25519.KeyAgreement.PrivateKey, _ pub: [UInt8]) -> [UInt8]? {
        guard let p = try? Curve25519.KeyAgreement.PublicKey(rawRepresentation: pub),
              let s = try? priv.sharedSecretFromKeyAgreement(with: p) else { return nil }
        return s.withUnsafeBytes { Array($0) }
    }

    // TAI64N: the handshake's timestamp, which the responder needs to grow from one initiation to the next.
    static func tai64n() -> [UInt8] {
        var tv = timeval()
        gettimeofday(&tv, nil)
        let s = UInt64(0x4000_0000_0000_000A) + UInt64(tv.tv_sec), ns = UInt32(tv.tv_usec) * 1000
        return (0..<8).map { UInt8(truncatingIfNeeded: s >> (56 - 8 * $0)) } + (0..<4).map { UInt8(truncatingIfNeeded: ns >> (24 - 8 * $0)) }
    }

    static func le32(_ v: UInt32) -> [UInt8] { (0..<4).map { UInt8(truncatingIfNeeded: v >> (8 * $0)) } }
    static func le32(_ b: [UInt8], _ at: Int) -> UInt32 { (0..<4).reduce(0) { $0 | UInt32(b[at + $1]) << (8 * $1) } }
    static func le64(_ b: [UInt8], _ at: Int) -> UInt64 { (0..<8).reduce(0) { $0 | UInt64(b[at + $1]) << (8 * $1) } }
}

// ---- the reflector

final class SPWGReflector {
    // The protocol's timers (the paper's section 6.1) that matter here.
    static let rekeyAfter = 120.0, rejectAfter = 180.0, rekeyTimeout = 5.0

    private struct Session {
        let send: [UInt8], recv: [UInt8]
        let local: UInt32, remote: UInt32
        let born: Double
        let initiator: Bool
        var counter: UInt64 = 0
    }

    private struct Initiation {
        let local: UInt32
        let ephemeral: Curve25519.KeyAgreement.PrivateKey
        let c: [UInt8], h: [UInt8]
        let sent: Double
    }

    private let priv: Curve25519.KeyAgreement.PrivateKey
    private let pub: [UInt8], peer: [UInt8]
    private let port: UInt16
    private var to: sockaddr_in
    private var fd: Int32 = -1
    private var wake: [Int32] = [-1, -1]
    private var sessions: [Session] = []  // the newest first, at most two: the app may still send on the older
    private var pending: Initiation?
    private var lastTimestamp = [UInt8](repeating: 0, count: 12)
    private var lastTry = -Double.infinity
    private let lock = NSLock()
    private var lines: [String] = []
    private var running = false, handshakes = 0, reflected = 0
    private let done = DispatchSemaphore(value: 0)
    private let ready = DispatchSemaphore(value: 0)
    private let say: ((String) -> Void)?

    // "key": this end's private key and "peer": the WireGuard app's public key (32 bytes each), "port": this
    // end's UDP port on 127.0.0.1, "peerPort": the tunnel's ListenPort. Nil for anything else. Lines go to `say`
    // as they happen (from the reflector's thread), or, without it, are kept for stop().
    init?(_ config: [String: Any], say: ((String) -> Void)? = nil) {
        guard let key = config["key"] as? Data, key.count == 32, let peer = config["peer"] as? Data, peer.count == 32,
              let port = config["port"] as? Int, let peerPort = config["peerPort"] as? Int,
              let priv = try? Curve25519.KeyAgreement.PrivateKey(rawRepresentation: key) else { return nil }
        self.priv = priv
        pub = Array(priv.publicKey.rawRepresentation)
        self.peer = Array(peer)
        self.port = UInt16(truncatingIfNeeded: port)
        to = Self.loopback(UInt16(truncatingIfNeeded: peerPort))
        self.say = say
    }

    private static func loopback(_ port: UInt16) -> sockaddr_in {
        var a = sockaddr_in()
        a.sin_len = UInt8(MemoryLayout<sockaddr_in>.size)
        a.sin_family = sa_family_t(AF_INET)
        a.sin_port = port.bigEndian
        a.sin_addr.s_addr = inet_addr("127.0.0.1")
        return a
    }

    private func note(_ s: String) {
        if let say { say("wireguard: " + s); return }
        lock.lock(); lines.append("wireguard: " + s); lock.unlock()
    }

    // Binds (waiting up to `bindWait` s while the port is another reflector's) and runs on a thread of its own
    // until stop(). NO when the port never came free.
    @discardableResult
    func start(bindWait: Double) -> Bool {
        fd = socket(AF_INET, SOCK_DGRAM, 0)
        guard fd >= 0, pipe(&wake) == 0 else { note("socket: errno \(errno)"); return false }
        var one: Int32 = 1
        setsockopt(fd, SOL_SOCKET, SO_NOSIGPIPE, &one, socklen_t(MemoryLayout<Int32>.size))
        var me = Self.loopback(port)
        let t = now()
        while withUnsafePointer(to: &me, { $0.withMemoryRebound(to: sockaddr.self, capacity: 1) {
            bind(fd, $0, socklen_t(MemoryLayout<sockaddr_in>.size)) } }) != 0 {
            guard errno == EADDRINUSE, now() - t < bindWait else {
                note("127.0.0.1:\(port): errno \(errno) (\(String(cString: strerror(errno)))) after \(String(format: "%.1f", now() - t)) s")
                close(fd); close(wake[0]); close(wake[1])
                fd = -1
                return false
            }
            usleep(20_000)
        }
        running = true
        let thread = Thread { [self] in run(); done.signal() }
        thread.name = "spwg"
        thread.start()
        return true
    }

    // Waits up to `seconds` for the first handshake: YES once there's a session.
    func waitReady(_ seconds: Double) -> Bool { ready.wait(timeout: .now() + seconds) == .success }

    // Stops the thread and closes the port, so the next reflector can bind it. The lines kept, if any.
    @discardableResult
    func stop() -> [String] {
        if running {
            running = false
            _ = write(wake[1], "x", 1)
            done.wait()
        }
        lock.lock(); defer { lock.unlock() }
        return lines
    }

    // Whether the WireGuard app has answered: a handshake went through.
    var connected: Bool { lock.lock(); defer { lock.unlock() }; return handshakes > 0 }

    private func now() -> Double { Double(DispatchTime.now().uptimeNanoseconds) / 1e9 }

    private func run() {
        initiate()
        var buf = [UInt8](repeating: 0, count: 65536)
        var fds = [pollfd(fd: fd, events: Int16(POLLIN), revents: 0), pollfd(fd: wake[0], events: Int16(POLLIN), revents: 0)]
        while running {
            if poll(&fds, 2, 250) > 0 {
                if fds[1].revents != 0 { break }
                var from = sockaddr_in()
                var len = socklen_t(MemoryLayout<sockaddr_in>.size)
                let n = withUnsafeMutablePointer(to: &from) {
                    $0.withMemoryRebound(to: sockaddr.self, capacity: 1) { recvfrom(fd, &buf, buf.count, 0, $0, &len) }
                }
                if n > 0 { receive(Array(buf[0..<n]), from) }
            }
            tick()
        }
        close(fd); close(wake[0]); close(wake[1])
        fd = -1
        note("\(handshakes) handshakes, \(reflected) packets reflected")
    }

    private func send(_ packet: [UInt8]) {
        _ = withUnsafePointer(to: &to) {
            $0.withMemoryRebound(to: sockaddr.self, capacity: 1) {
                sendto(fd, packet, packet.count, 0, $0, socklen_t(MemoryLayout<sockaddr_in>.size))
            }
        }
    }

    // A new handshake when there's no session and none on the way (again every rekeyTimeout while the app
    // doesn't answer: it may be off, or paused with no network), or when the session we started is old.
    private func tick() {
        let t = now()
        sessions.removeAll { t - $0.born > Self.rejectAfter }
        if let p = pending, t - p.sent < Self.rekeyTimeout { return }
        if let s = sessions.first, !s.initiator || t - s.born < Self.rekeyAfter { return }
        if t - lastTry >= Self.rekeyTimeout { initiate() }
    }

    // ---- the handshake, as initiator: message 1 out, message 2 in

    private func initiate() {
        lastTry = now()
        let e = Curve25519.KeyAgreement.PrivateKey()
        let epub = Array(e.publicKey.rawRepresentation)
        let local = UInt32.random(in: 1...UInt32.max)
        var c = Blake2s.hash(WG.construction)
        var h = Blake2s.hash(c, WG.identifier)
        h = Blake2s.hash(h, peer)
        c = WG.kdf(1, c, epub)[0]
        h = Blake2s.hash(h, epub)
        guard let es = WG.dh(e, peer), let ss = WG.dh(priv, peer) else { note("the WireGuard app's public key is no good"); return }
        var k = WG.kdf(2, c, es)
        c = k[0]
        let stat = WG.seal(k[1], 0, pub, h)
        h = Blake2s.hash(h, stat)
        k = WG.kdf(2, c, ss)
        c = k[0]
        let ts = WG.seal(k[1], 0, WG.tai64n(), h)
        h = Blake2s.hash(h, ts)
        var msg: [UInt8] = [1, 0, 0, 0] + WG.le32(local) + epub + stat + ts
        msg += WG.mac(Blake2s.hash(WG.labelMac1, peer), msg) + [UInt8](repeating: 0, count: 16)
        pending = Initiation(local: local, ephemeral: e, c: c, h: h, sent: lastTry)
        send(msg)
    }

    private func response(_ m: [UInt8], _ from: sockaddr_in) {
        guard m.count == 92, let p = pending, WG.le32(m, 8) == p.local,
              WG.mac(Blake2s.hash(WG.labelMac1, pub), Array(m[0..<60])) == Array(m[60..<76]) else { return }
        let epub = Array(m[12..<44])
        var c = WG.kdf(1, p.c, epub)[0]
        var h = Blake2s.hash(p.h, epub)
        guard let ee = WG.dh(p.ephemeral, epub), let se = WG.dh(priv, epub) else { return }
        c = WG.kdf(1, c, ee)[0]
        c = WG.kdf(1, c, se)[0]
        let k = WG.kdf(3, c, [UInt8](repeating: 0, count: 32))
        h = Blake2s.hash(h, k[1])
        guard WG.open(k[2], 0, m[44..<60], h) != nil else { return }
        let t = WG.kdf(2, k[0], [])
        pending = nil
        to = from
        established(Session(send: t[0], recv: t[1], local: p.local, remote: WG.le32(m, 4), born: now(), initiator: true))
        // A keepalive confirms the session to the app, which sends on it only after something came in on it.
        transport(&sessions[0], [])
    }

    // ---- the handshake, as responder: message 1 in, message 2 out

    private func initiation(_ m: [UInt8], _ from: sockaddr_in) {
        guard m.count == 148, WG.mac(Blake2s.hash(WG.labelMac1, pub), Array(m[0..<116])) == Array(m[116..<132]) else { return }
        let epub = Array(m[8..<40])
        var c = Blake2s.hash(WG.construction)
        var h = Blake2s.hash(Blake2s.hash(c, WG.identifier), pub)
        c = WG.kdf(1, c, epub)[0]
        h = Blake2s.hash(h, epub)
        guard let es = WG.dh(priv, epub) else { return }
        var k = WG.kdf(2, c, es)
        c = k[0]
        guard let spub = WG.open(k[1], 0, m[40..<88], h), spub == peer, let ss = WG.dh(priv, spub) else { return }
        h = Blake2s.hash(h, Array(m[40..<88]))
        k = WG.kdf(2, c, ss)
        c = k[0]
        // A replayed initiation's timestamp isn't newer than the last one's (big-endian, so bytewise).
        guard let ts = WG.open(k[1], 0, m[88..<116], h), ts.lexicographicallyPrecedes(lastTimestamp) == false,
              ts != lastTimestamp else { return }
        lastTimestamp = ts
        h = Blake2s.hash(h, Array(m[88..<116]))
        let e = Curve25519.KeyAgreement.PrivateKey()
        let repub = Array(e.publicKey.rawRepresentation)
        c = WG.kdf(1, c, repub)[0]
        h = Blake2s.hash(h, repub)
        guard let ee = WG.dh(e, epub), let se = WG.dh(e, peer) else { return }
        c = WG.kdf(1, c, ee)[0]
        c = WG.kdf(1, c, se)[0]
        k = WG.kdf(3, c, [UInt8](repeating: 0, count: 32))
        h = Blake2s.hash(h, k[1])
        let empty = WG.seal(k[2], 0, [], h)
        let local = UInt32.random(in: 1...UInt32.max), remote = WG.le32(m, 4)
        var msg: [UInt8] = [2, 0, 0, 0] + WG.le32(local) + WG.le32(remote) + repub + empty
        msg += WG.mac(Blake2s.hash(WG.labelMac1, peer), msg) + [UInt8](repeating: 0, count: 16)
        to = from
        send(msg)
        let t = WG.kdf(2, k[0], [])
        pending = nil
        established(Session(send: t[1], recv: t[0], local: local, remote: remote, born: now(), initiator: false))
    }

    private func established(_ s: Session) {
        sessions.insert(s, at: 0)
        if sessions.count > 2 { sessions.removeLast() }
        lock.lock(); handshakes += 1; let first = handshakes == 1; lock.unlock()
        if first {
            note("handshake with the WireGuard app (\(s.initiator ? "ours" : "its")), from 127.0.0.1:\(UInt16(bigEndian: to.sin_port))")
            ready.signal()
        }
    }

    // ---- transport data

    private func transport(_ s: inout Session, _ plain: [UInt8]) {
        let msg = [4, 0, 0, 0] + WG.le32(s.remote) + (0..<8).map { UInt8(truncatingIfNeeded: s.counter >> (8 * $0)) }
            + WG.seal(s.send, s.counter, plain, [])
        s.counter += 1
        send(msg)
    }

    private func receive(_ m: [UInt8], _ from: sockaddr_in) {
        guard m.count >= 4, m[1] == 0, m[2] == 0, m[3] == 0 else { return }
        switch m[0] {
        case 1:
            initiation(m, from)
        case 2:
            response(m, from)
        case 4 where m.count >= 32:
            let index = WG.le32(m, 4)
            guard let i = sessions.firstIndex(where: { $0.local == index }),
                  var plain = WG.open(sessions[i].recv, WG.le64(m, 8), m[16...], []) else {
                // A session this run doesn't have (an earlier run's): a handshake, so the app moves to a new one,
                // to where this came from (a tunnel without the config's ListenPort is found this way).
                if pending == nil && now() - lastTry > 1 { to = from; initiate() }
                return
            }
            to = from
            // A keepalive, or a packet that isn't IPv4 (the tunnel routes only 10.7.0.1): nothing to send back.
            guard plain.count >= 20, plain[0] >> 4 == 4 else { return }
            for j in 0..<4 { plain.swapAt(12 + j, 16 + j) }
            transport(&sessions[i], plain)
            reflected += 1
        default:
            return
        }
    }
}
