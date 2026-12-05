// SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception

import Foundation

extension LabWindowsExitFixture {
    struct JoinedTerminal: Equatable {
        let generation: UInt64
        let parentExitCode: UInt32
        let child: ChildTerminal
        let serverJoinState: UInt32
        let serverJoinError: Int32
        let serverMainOutcome: UInt32

        var serverJoinedNormally: Bool {
            serverJoinState == IDECK_WINE_SERVER_JOINED.rawValue && serverJoinError == 0 &&
                serverMainOutcome == IDECK_WINE_SERVER_MAIN_RETURNED_ZERO.rawValue
        }
    }

    // The launch owner passes the sequence and generation bound when starting
    // its owned PE. Both observations must belong to this fixture's report UUID.
    func readJoinedTerminal(sequence: UInt64, generation: UInt64) throws -> JoinedTerminal? {
        guard sequence != 0, generation != 0 else { throw POSIXError(.EINVAL) }
        var snapshot = ideck_wine_initial_snapshot()
        let result = ideck_lab_wine_initial_snapshot(&snapshot)
        guard result == 0 else { throw POSIXError(POSIXErrorCode(rawValue: result) ?? .EIO) }
        let token = withUnsafeBytes(of: snapshot.report.report_token) {
            String(bytes: $0.prefix(while: { $0 != 0 }), encoding: .ascii)
        }
        guard snapshot.generation == generation, snapshot.report.capture_sequence == sequence,
              token == reportID.uuidString.lowercased() else { throw POSIXError(.ESTALE) }

        guard snapshot.create_error == 0, snapshot.observer_error == 0,
              snapshot.initial_created == 1 else { throw POSIXError(.EIO) }
        if snapshot.phase == IDECK_WINE_INITIAL_ACTIVE.rawValue { return nil }
        guard snapshot.phase == IDECK_WINE_INITIAL_JOINED.rawValue,
              snapshot.initial_joined == 1 else { throw POSIXError(.EIO) }
        guard snapshot.body_result_source == IDECK_WINE_BODY_LONGJMP.rawValue,
              snapshot.body_exit_code == 44 || snapshot.body_exit_code == 107 else {
            throw POSIXError(.ENODATA)
        }
        guard let child = try readChildTerminal() else { throw POSIXError(.ENODATA) }
        guard snapshot.body_exit_code == (child.exitCode == 7 ? 44 : 107) else {
            throw POSIXError(.EINVAL)
        }
        return JoinedTerminal(generation: snapshot.generation, parentExitCode: snapshot.body_exit_code,
                              child: child, serverJoinState: snapshot.server_join_state,
                              serverJoinError: snapshot.server_join_error,
                              serverMainOutcome: snapshot.server_main_outcome)
    }
}
