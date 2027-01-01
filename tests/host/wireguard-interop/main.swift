// SPDX-License-Identifier: GPL-3.0-or-later
// Exercise the launcher and helper entry points in one disposable process.
import Foundation

enum LoopbackProbe {
    struct Route {
        let isVPN = true
        let address = "10.7.0.10"
    }
    static func route() -> Route? { Route() }
}

func report(_ value: String) {
    print(value)
    fflush(stdout)
}

let file = try WireGuardTunnel.profileURL()
defer { try? FileManager.default.removeItem(at: file) }
report(file.path)
while let command = readLine() {
    switch command {
    case "start":
        WireGuardTunnel.ensureRunning()
        report("host")
    case "handoff":
        guard let config = handoffTunnel(), beginPeer(config) else {
            report("unavailable")
            exit(2)
        }
        report("helper")
    case "resume":
        endPeer()
        resumeTunnel()
        report("resumed")
    default:
        exit(3)
    }
}
