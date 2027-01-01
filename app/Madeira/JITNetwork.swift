// SPDX-License-Identifier: GPL-3.0-or-later
// Madeira Converter Exception: see LICENSE-EXCEPTION.md
//
// Getting this device's own network path ready for JIT (docs/JIT.md).
//
// Built-in StikJIT and StikDebug reach this device's lockdownd through
// LocalDevVPN's loopback, which works on Wi-Fi or with no network at all but
// not over cellular data. Enable JIT first checks the loopback directly
// (LoopbackProbe, milliseconds when it works). Only when that fails, and the
// Madeira JIT shortcut is turned on, does Madeira run the shortcut to turn
// Cellular Data off (when there is no Wi-Fi) and connect LocalDevVPN; once a
// game's JIT pool is mapped and the debugger has left, it runs it again to put
// both back. Log tags: [jit-loopback], [jit-shortcut].

import Darwin
import Foundation
import Network
import UIKit

/// Check the kernel route (an unsent UDP connect) before opening a TCP connection to
/// lockdownd. iDeck also accepts tunnels with a different source subnet when they
/// can reflect a TCP connection back to this app. An ordinary proxy can complete a
/// handshake on any port, so a successful connect alone would give false positives.
enum LoopbackProbe {
    static let address = "10.7.0.1"
    static let port: UInt16 = 62078

    struct Result {
        let reachable: Bool
        let milliseconds: Double
        let detail: String
    }

    struct Route: Equatable {
        let interface: String
        let address: String
        /// utun (packet tunnels such as LocalDevVPN), ipsec or ppp.
        var isVPN: Bool { ["utun", "ipsec", "ppp"].contains { interface.hasPrefix($0) } }
        /// LocalDevVPN and compatible tunnels traditionally use 10.7.0.0/16.
        var isLocalDevVPN: Bool { isVPN && address.hasPrefix("10.7.") }
    }

    private static func target() -> sockaddr_in? {
        var addr = sockaddr_in()
        addr.sin_len = UInt8(MemoryLayout<sockaddr_in>.size)
        addr.sin_family = sa_family_t(AF_INET)
        addr.sin_port = port.bigEndian
        return inet_pton(AF_INET, address, &addr.sin_addr) == 1 ? addr : nil
    }

    private static func connect(_ fd: Int32, _ addr: inout sockaddr_in) -> Int32 {
        withUnsafePointer(to: &addr) {
            $0.withMemoryRebound(to: sockaddr.self, capacity: 1) {
                Darwin.connect(fd, $0, socklen_t(MemoryLayout<sockaddr_in>.size))
            }
        }
    }

    /// The interface and local address traffic to 10.7.0.1 would leave by; nil without a route.
    static func route() -> Route? {
        guard var addr = target() else { return nil }
        let fd = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP)
        guard fd >= 0 else { return nil }
        defer { close(fd) }
        guard connect(fd, &addr) == 0 else { return nil }
        var local = sockaddr_in()
        var len = socklen_t(MemoryLayout<sockaddr_in>.size)
        let got = withUnsafeMutablePointer(to: &local) {
            $0.withMemoryRebound(to: sockaddr.self, capacity: 1) { getsockname(fd, $0, &len) }
        }
        guard got == 0 else { return nil }
        var text = [CChar](repeating: 0, count: Int(INET_ADDRSTRLEN))
        var sin = local.sin_addr
        inet_ntop(AF_INET, &sin, &text, socklen_t(INET_ADDRSTRLEN))
        return Route(interface: interfaceName(holding: local.sin_addr.s_addr) ?? "?", address: String(cString: text))
    }

    private static func interfaceName(holding ip: in_addr_t) -> String? {
        var list: UnsafeMutablePointer<ifaddrs>?
        guard getifaddrs(&list) == 0, let first = list else { return nil }
        defer { freeifaddrs(list) }
        var cursor: UnsafeMutablePointer<ifaddrs>? = first
        while let entry = cursor {
            if let sa = entry.pointee.ifa_addr, sa.pointee.sa_family == sa_family_t(AF_INET),
               sa.withMemoryRebound(to: sockaddr_in.self, capacity: 1, { $0.pointee.sin_addr.s_addr }) == ip {
                return String(cString: entry.pointee.ifa_name)
            }
            cursor = entry.pointee.ifa_next
        }
        return nil
    }

    static func ready(_ fd: Int32, for events: Int16, until deadline: TimeInterval) -> Bool {
        let remaining = deadline - ProcessInfo.processInfo.systemUptime
        guard remaining > 0 else { return false }
        var pfd = pollfd(fd: fd, events: events, revents: 0)
        let milliseconds = Int32(min(Double(Int32.max), ceil(remaining * 1000)))
        // Darwin can report only POLLHUP on refusal. Let SO_ERROR or recv
        // supply the actual error instead of reporting a spurious timeout.
        return poll(&pfd, 1, milliseconds) > 0 && (pfd.revents & Int16(POLLNVAL)) == 0
    }

    /// Leaves the connected socket nonblocking. Both connections share one time budget.
    static func connectTCP(_ fd: Int32, to dest: sockaddr_in, until deadline: TimeInterval) -> String? {
        var addr = dest
        var one: Int32 = 1
        var len = socklen_t(MemoryLayout<Int32>.size)
        guard setsockopt(fd, SOL_SOCKET, SO_NOSIGPIPE, &one, len) == 0,
              fcntl(fd, F_SETFL, O_NONBLOCK) == 0 else { return String(cString: strerror(errno)) }
        if connect(fd, &addr) == 0 { return nil }
        guard errno == EINPROGRESS else { return String(cString: strerror(errno)) }
        guard ready(fd, for: Int16(POLLOUT), until: deadline) else { return "timed out" }
        var error: Int32 = 0
        guard getsockopt(fd, SOL_SOCKET, SO_ERROR, &error, &len) == 0 else { return String(cString: strerror(errno)) }
        return error == 0 ? nil : String(cString: strerror(error))
    }

    /// Blocks for at most `timeout`. Use `check(timeout:completion:)` from the main thread.
    /// `requireVPN` is false only for host tests, whose listeners are on lo0.
    /// In the native launcher, `verifyReflection` also exercises a known 10.7 tunnel.
    static func check(timeout: TimeInterval = 0.4, requireVPN: Bool = true, verifyReflection: Bool = false) -> Result {
        let start = ProcessInfo.processInfo.systemUptime
        let deadline = start + timeout
        func done(_ ok: Bool, _ detail: String) -> Result {
            Result(reachable: ok, milliseconds: (ProcessInfo.processInfo.systemUptime - start) * 1000, detail: detail)
        }
        guard let route = route() else { return done(false, "no route") }
        if requireVPN, !route.isVPN { return done(false, "routed via \(route.interface), not a VPN") }
        guard let addr = target() else { return done(false, "bad address") }
        #if IDECK_NATIVE_STEAM
        if verifyReflection || !route.isLocalDevVPN {
            guard LocalTunnel.reflect(from: route.address, to: addr, until: deadline) else {
                return done(false, "no TCP reflection via \(route.interface) \(route.address)")
            }
            guard Self.route() == route else { return done(false, "tunnel changed during check") }
        }
        #else
        if requireVPN, !route.isLocalDevVPN {
            return done(false, "routed via \(route.interface) \(route.address): another VPN, not LocalDevVPN")
        }
        #endif
        let fd = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP)
        guard fd >= 0 else { return done(false, "socket: \(String(cString: strerror(errno)))") }
        defer { close(fd) }
        if let error = connectTCP(fd, to: addr, until: deadline) {
            return done(false, "\(error) via \(route.interface)")
        }
        return done(true, "connected via \(route.interface) \(route.address)")
    }

    static func check(timeout: TimeInterval = 0.4, completion: @escaping @MainActor (Result) -> Void) {
        DispatchQueue.global(qos: .userInitiated).async {
            let result = check(timeout: timeout)
            DispatchQueue.main.async { MainActor.assumeIsolated { completion(result) } }
        }
    }

    /// Checks again until the loopback answers or `within` seconds pass: a VPN that
    /// was just connected needs a moment before it routes.
    static func waitUntilReachable(within: TimeInterval, completion: @escaping @MainActor (Result) -> Void) {
        DispatchQueue.global(qos: .userInitiated).async {
            let deadline = CFAbsoluteTimeGetCurrent() + within
            var result = check(timeout: 0.4)
            while !result.reachable, CFAbsoluteTimeGetCurrent() < deadline {
                Thread.sleep(forTimeInterval: 0.25)
                #if IDECK_NATIVE_STEAM
                // The WireGuard interface can appear after iDeck returns to the foreground.
                WireGuardTunnel.ensureRunning()
                #endif
                result = check(timeout: 0.4)
            }
            let final = result
            DispatchQueue.main.async { MainActor.assumeIsolated { completion(final) } }
        }
    }

    /// LocalDevVPN is connected: traffic to 10.7.0.1 leaves by its tunnel. Instant: no
    /// network traffic.
    static var vpnInterfaceUp: Bool { route()?.isLocalDevVPN ?? false }
}

/// The signed bundled shortcut is the import source. Share it to Shortcuts,
/// replacing the older Madeira JIT workflow. Do not offer the historical
/// iCloud workflow: it returns a VPN content object instead of explicit text.
/// Editable source: tools/shortcuts/Madeira JIT.plist; sign with Apple's CLI.
/// iOS 27 and later: Store Content preserves the previous VPN in Shortcuts.
enum JITShortcutFile {
    static var url: URL? { Bundle.main.url(forResource: "Madeira JIT", withExtension: "shortcut") }
    static var supported: Bool {
        ProcessInfo.processInfo.isOperatingSystemAtLeast(OperatingSystemVersion(majorVersion: 27, minorVersion: 0, patchVersion: 0))
    }
}

/// The user's "Madeira JIT" shortcut (docs/JIT.md has its steps). Input "start",
/// with "cellular" when Madeira sees cellular data and no Wi-Fi: keep the VPN that is
/// connected (Get Current VPN into Store Content; iOS connects one VPN at a time, so
/// LocalDevVPN replaces it), turn Cellular Data off (only when asked), connect
/// LocalDevVPN, and output that VPN, which tells Madeira whether one was on. Input
/// "done", with "cellular" when "start" had it: turn Cellular Data back on; "vpn-off":
/// disconnect LocalDevVPN (no VPN was on); "vpn-restore": connect the kept VPN again.
/// Only Store Content keeps a VPN that Set VPN accepts: as text (a file, or a name
/// Madeira passed back) it is only a name, which Set VPN cannot convert ("couldn't
/// convert from Text to VPN"). Madeira runs "done" after any "start".
///
/// An app can only run a shortcut by opening the Shortcuts app, so each run leaves
/// Madeira for a moment and comes back through x-callback-url
/// (madeira://jit-network/...). Off unless Settings › JIT › Madeira JIT shortcut
/// turns it on (madeira.cfg env.MADEIRA_JIT_SHORTCUT = 1): without the shortcut the
/// Shortcuts app would only report that it is missing.
#if !IDECK_NATIVE_STEAM
@MainActor final class JITNetworkShortcut: ObservableObject {
    static let shared = JITNetworkShortcut()
    static let name = "Madeira JIT"

    /// Settings › JIT › Madeira JIT shortcut: when LocalDevVPN's loopback does not answer,
    /// Enable JIT runs the shortcut. Off unless it is 1.
    @Published var enabled = MadeiraConfig.flag("MADEIRA_JIT_SHORTCUT", fallback: false) {
        didSet {
            guard enabled != oldValue else { return }
            MadeiraConfig.set("env.MADEIRA_JIT_SHORTCUT", enabled ? "1" : nil)
            LogStore.shared.log("[jit-shortcut] setting on=\(enabled ? 1 : 0)")
        }
    }

    enum Outcome { case done(String), failed(String) }

    /// Cellular data is carrying traffic and there is no Wi-Fi: the case LocalDevVPN's
    /// loopback cannot work in. From the system's network path, kept current.
    var cellularOnly: Bool {
        let path = monitor.currentPath
        return path.status == .satisfied && path.usesInterfaceType(.cellular) && !path.usesInterfaceType(.wifi)
    }
    private let monitor = NWPathMonitor()

    private init() {
        monitor.start(queue: DispatchQueue(label: "madeira.jit-network.path"))
    }

    /// The "done" input owed since a "start" (see above); nil when none. Kept on disk, so
    /// a run that ends between them (Madeira closed or crashed) is put back at the next
    /// launch. Main thread.
    private static let pendingKey = "madeiraJITShortcutPendingDone"
    private var pending: String? {
        get { UserDefaults.standard.string(forKey: Self.pendingKey) }
        set { UserDefaults.standard.set(newValue, forKey: Self.pendingKey) }
    }
    private var waiting: ((Outcome) -> Void)?
    private var timeout: Timer?

    /// Runs "start". Pending from before it runs: even a "start" that fails part-way may
    /// have changed something.
    func start(completion: @escaping (Outcome) -> Void) {
        let cellular = cellularOnly
        let base = cellular ? "done cellular" : "done"
        // LocalDevVPN already connected (its tunnel just does not work over cellular
        // data): "done" leaves it. Until "start" reports the VPN, "done" leaves VPNs alone.
        let localDevVPNWasUp = LoopbackProbe.vpnInterfaceUp
        pending = base
        run(cellular ? "start cellular" : "start") { [weak self] outcome in
            if case .done(let output) = outcome, !localDevVPNWasUp {
                let vpnWasOn = !output.trimmingCharacters(in: .whitespacesAndNewlines).isEmpty
                self?.pending = base + (vpnWasOn ? " vpn-restore" : " vpn-off")
            }
            completion(outcome)
        }
    }

    /// Runs "done" when "start" ran since the last "done", then calls `completion`.
    func restoreIfNeeded(completion: @escaping () -> Void) {
        guard let input = pending else { completion(); return }
        pending = nil
        run(input) { _ in completion() }
    }

    /// At launch: a run that ended between "start" and "done" left the device without
    /// cellular data or its VPN; put them back.
    func restoreLeftover() {
        guard pending != nil, enabled else { return }
        LogStore.shared.log("[jit-shortcut] an earlier run ended before done: restoring now")
        restoreIfNeeded {}
    }

    /// From the launch thread, right after the debugger detached: runs "done" if
    /// needed and blocks until Madeira is back (or `timeout` passes). Nothing draws
    /// yet at that point, so the moment in the background is safe.
    nonisolated static func restoreBlocking(timeout: TimeInterval = 30) {
        let finished = DispatchSemaphore(value: 0)
        DispatchQueue.main.async {
            MainActor.assumeIsolated { shared.restoreIfNeeded { finished.signal() } }
        }
        if finished.wait(timeout: .now() + timeout) == .timedOut {
            LogStore.shared.log("[jit-shortcut] done did not return within \(Int(timeout)) s; continuing", level: .error)
        }
    }

    private func run(_ input: String, completion: @escaping (Outcome) -> Void) {
        finish(.failed("superseded"))
        guard let callbackScheme = SteamUIExperiment.callbackScheme else {
            completion(.failed("This installation has no valid callback URL scheme. Reinstall a complete iDeck build, or connect LocalDevVPN manually and disable the JIT shortcut."))
            return
        }
        var c = URLComponents()
        c.scheme = "shortcuts"
        c.host = "x-callback-url"
        c.path = "/run-shortcut"
        c.queryItems = [
            URLQueryItem(name: "name", value: Self.name),
            URLQueryItem(name: "input", value: "text"),
            URLQueryItem(name: "text", value: input),
            URLQueryItem(name: "x-success", value: "\(callbackScheme)://jit-network/success"),
            URLQueryItem(name: "x-error", value: "\(callbackScheme)://jit-network/error"),
            URLQueryItem(name: "x-cancel", value: "\(callbackScheme)://jit-network/cancel")
        ]
        guard let url = c.url else { completion(.failed("bad shortcut URL")); return }
        LogStore.shared.log("[jit-shortcut] run input=\(input)")
        waiting = completion
        timeout = Timer.scheduledTimer(withTimeInterval: 60, repeats: false) { [weak self] _ in
            MainActor.assumeIsolated { self?.finish(.failed("the shortcut did not return within 60 s")) }
        }
        UIApplication.shared.open(url) { [weak self] opened in
            if !opened { MainActor.assumeIsolated { self?.finish(.failed("Shortcuts could not be opened")) } }
        }
    }

    /// madeira://jit-network/{success|error|cancel}, from Shortcuts' x-callback-url.
    @discardableResult
    func handle(_ url: URL) -> Bool {
        guard let scheme = SteamUIExperiment.callbackScheme, url.scheme?.caseInsensitiveCompare(scheme) == .orderedSame, url.host == "jit-network" else { return false }
        let query = URLComponents(url: url, resolvingAgainstBaseURL: false)?.queryItems ?? []
        let value = { (name: String) in query.first { $0.name == name }?.value ?? "" }
        switch url.path {
        case "/success": finish(.done(value("result")))
        case "/error":   finish(.failed(value("errorMessage").isEmpty ? "the shortcut failed" : value("errorMessage")))
        default:         finish(.failed("the shortcut was cancelled"))
        }
        return true
    }

    private func finish(_ outcome: Outcome) {
        timeout?.invalidate()
        timeout = nil
        guard let waiting else { return }
        self.waiting = nil
        switch outcome {
        case .done(let result): LogStore.shared.log("[jit-shortcut] returned output=\(result.isEmpty ? "none" : "a VPN name")")
        case .failed(let why):  LogStore.shared.log("[jit-shortcut] failed: \(why)", level: .error)
        }
        waiting(outcome)
    }
}
#endif
