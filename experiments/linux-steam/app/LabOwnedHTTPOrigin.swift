// SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception

import Foundation
import Network

// A single diagnostic response from this app's loopback interface. The
// listener is conditioned on the same explicit owned control as the mailbox.
final class LabOwnedHTTPOrigin {
    private let listener: NWListener
    private let queue = DispatchQueue(label: "iDeck.owned-http-origin")
    private let route: String
    private let lifetime: DispatchTimeInterval
    private var connection: NWConnection?
    private var received = Data()
    private var endpointPublished = false
    private var stopped = false
    private let limit = 4096

    init(nonce: String, port: NWEndpoint.Port = .any, lifetime: DispatchTimeInterval) throws {
        guard nonce.utf8.count == 24, nonce.utf8.allSatisfy({
            (48...57).contains($0) || (97...102).contains($0)
        }) else { throw POSIXError(.EINVAL) }
        let parameters = NWParameters.tcp
        parameters.requiredLocalEndpoint = .hostPort(host: .ipv4(.loopback), port: port)
        self.listener = try NWListener(using: parameters)
        self.route = "/ideck-lab-callback-" + nonce
        self.lifetime = lifetime
    }

    // Call once. Both callbacks are delivered on the private serial queue.
    func start(ready: @escaping (URL) -> Void, finished: @escaping (Bool) -> Void) {
        listener.stateUpdateHandler = { [weak self] state in
            guard let self, !self.stopped else { return }
            switch state {
            case .ready:
                guard !self.endpointPublished else { return }
                guard let port = self.listener.port, port != .any,
                      let url = URL(string: "http://127.0.0.1:\(port.rawValue)\(self.route)") else {
                    self.finish(false, finished)
                    return
                }
                self.endpointPublished = true
                ready(url)
            case .failed, .cancelled:
                self.finish(false, finished)
            default:
                break
            }
        }
        listener.newConnectionHandler = { [weak self] incoming in
            guard let self, !self.stopped, self.connection == nil else {
                incoming.cancel()
                return
            }
            guard case .hostPort(host: .ipv4(.loopback), port: _) = incoming.endpoint else {
                incoming.cancel()
                return
            }
            self.connection = incoming
            incoming.start(queue: self.queue)
            self.receive(incoming, finished)
        }
        queue.asyncAfter(deadline: .now() + lifetime) { [weak self] in
            self?.finish(false, finished)
        }
        listener.start(queue: queue)
    }

    // NWListener delivers cancellation on the same queue as its connections.
    func cancel() { listener.cancel() }

    private func receive(_ incoming: NWConnection, _ finished: @escaping (Bool) -> Void) {
        incoming.receive(minimumIncompleteLength: 1, maximumLength: limit - received.count) {
            [weak self] bytes, _, complete, error in
            guard let self, !self.stopped else { return }
            if let bytes { self.received.append(bytes) }
            if error != nil || self.received.isEmpty {
                self.finish(false, finished)
            } else if let end = self.received.range(of: Data([13, 10, 13, 10])) {
                let valid = end.upperBound == self.received.endIndex &&
                    self.accepts(self.received[..<end.lowerBound])
                let body = valid ? "iDeck-owned HTTP result\n" : ""
                let status = valid ? "200 OK" : "400 Bad Request"
                let response = "HTTP/1.1 \(status)\r\nContent-Length: \(body.utf8.count)\r\nConnection: close\r\n\r\n\(body)"
                incoming.send(content: Data(response.utf8), completion: .contentProcessed { error in
                    self.finish(valid && error == nil, finished)
                })
            } else if complete || self.received.count >= self.limit {
                self.finish(false, finished)
            } else {
                self.receive(incoming, finished)
            }
        }
    }

    private func accepts(_ head: Data) -> Bool {
        guard let text = String(data: head, encoding: .ascii), let port = listener.port else { return false }
        let lines = text.components(separatedBy: "\r\n")
        guard let request = lines.first, request == "GET \(route) HTTP/1.1" ||
              request == "GET \(route) HTTP/1.0" else { return false }
        var hostSeen = false
        for line in lines.dropFirst() {
            let parts = line.split(separator: ":", maxSplits: 1, omittingEmptySubsequences: false)
            guard parts.count == 2, !parts[0].isEmpty, parts[0].utf8.allSatisfy({
                (65...90).contains($0) || (97...122).contains($0) || (48...57).contains($0) || $0 == 45
            }), parts[1].utf8.allSatisfy({ $0 == 9 || (32...126).contains($0) }) else { return false }
            let value = parts[1].trimmingCharacters(in: .whitespaces)
            switch parts[0].lowercased() {
            case "authorization", "proxy-authorization", "cookie", "transfer-encoding", "expect":
                return false
            case "host":
                guard !hostSeen, value == "127.0.0.1:\(port.rawValue)" else { return false }
                hostSeen = true
            case "content-length":
                guard value == "0" else { return false }
            default:
                break
            }
        }
        return hostSeen
    }

    private func finish(_ success: Bool, _ finished: (Bool) -> Void) {
        guard !stopped else { return }
        stopped = true
        received.removeAll(keepingCapacity: false)
        listener.cancel()
        connection?.cancel()
        connection = nil
        finished(success)
    }
}
