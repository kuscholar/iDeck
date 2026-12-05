// SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception

import Foundation

// One native diagnostic owner polls on a single serial queue. It may pass the
// validated fixture to ordinary Wine admission once .ready is returned.
struct LabOwnedHTTPReceiver {
    enum Poll {
        case waitingForSubmission
        case waitingForResult
        case ready(LabWindowsExitFixture)
    }

    enum Failure: Error {
        case mailbox(Int32)
        case finished
    }

    private enum State {
        case submission
        case result(LabWindowsExitFixture.PendingOwnedHTTP)
        case finished
    }

    private let drive: URL
    private let parent: Data
    private let child: Data
    let reportID: UUID
    private var state = State.submission

    init(drive: URL, parent: Data, child: Data, reportID: UUID = UUID()) throws {
        let result = withUnsafeBytes(of: reportID.uuid) { bytes in
            ideck_lab_owned_http_arm(bytes.bindMemory(to: UInt8.self).baseAddress!)
        }
        guard result == 0 else { throw Failure.mailbox(result) }
        self.drive = drive
        self.parent = parent
        self.child = child
        self.reportID = reportID
    }

    mutating func poll() throws -> Poll {
        do {
            switch state {
            case .submission:
                guard let bytes = try take(IDECK_LAB_HTTP_SUBMISSION, count: Int(IDECK_LAB_HTTP_SUBMISSION_BYTES)) else {
                    return .waitingForSubmission
                }
                let staged = try LabWindowsExitFixture.stageOwnedHTTPSubmission(
                    drive: drive, parent: parent, child: child, reportID: reportID, submission: bytes)
                state = .result(staged)
                return .waitingForResult
            case .result(let staged):
                guard let bytes = try take(IDECK_LAB_HTTP_RESULT, count: Int(IDECK_LAB_HTTP_RESULT_BYTES)) else {
                    return .waitingForResult
                }
                let fixture = try staged.finish(callback: bytes)
                state = .finished
                return .ready(fixture)
            case .finished:
                throw Failure.finished
            }
        } catch {
            state = .finished
            throw error
        }
    }

    private func take(_ phase: ideck_lab_http_phase, count: Int) throws -> Data? {
        var data = Data(count: count)
        let result = withUnsafeBytes(of: reportID.uuid) { token in
            data.withUnsafeMutableBytes { bytes in
                ideck_lab_owned_http_take(token.bindMemory(to: UInt8.self).baseAddress!,
                                          phase, bytes.baseAddress, count)
            }
        }
        if result == IDECK_LAB_HTTP_NO_RECORD { return nil }
        guard result == 0 else { throw Failure.mailbox(result) }
        return data
    }
}
