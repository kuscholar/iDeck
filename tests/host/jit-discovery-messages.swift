// SPDX-License-Identifier: GPL-3.0-or-later
// Madeira Converter Exception: see LICENSE-EXCEPTION.md
import Foundation

@main
enum DiscoveryMessages {
    static func main() throws {
        let encoder = JSONEncoder()
        let decoder = JSONDecoder()
        let check = MadeiraJITRequest.prepare(pairingData: Data())
        let enable = MadeiraJITRequest.enable(targetPID: 1, pairingData: Data(), scriptBase64: "")
        for (original, port) in [(check, UInt16(53801)), (enable, UInt16(61611))] {
            var sent = original
            sent.discoveredPort = port
            let received = try decoder.decode(MadeiraJITRequest.self, from: encoder.encode(sent))
            precondition(received.operation == original.operation && received.discoveredPort == port)
            precondition(original.discoveredPort == nil)
        }
        let reset = try decoder.decode(MadeiraJITRequest.self, from: encoder.encode(MadeiraJITRequest.resetDDI))
        precondition(reset.operation == .resetDDI && reset.discoveredPort == nil)
        let old = try decoder.decode(MadeiraJITRequest.self, from: Data(#"{"operation":"prepare"}"#.utf8))
        precondition(old.discoveredPort == nil)
        print("PASS prepare and enable round trips, reset, and legacy requests")
    }
}
