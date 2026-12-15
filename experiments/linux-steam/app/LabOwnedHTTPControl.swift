// SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception

import Foundation

// Called on the frontend preparation worker, before Linux initialization.
// All observations run on the listener's serial queue or the probe timer's
// queue. Steam credentials and game launch requests never enter this control.
@_cdecl("ideck_lab_owned_http_start")
public func ideckLabOwnedHTTPStart(_ path: UnsafePointer<CChar>) -> Int32 {
    let bundle = Bundle.main
    guard bundle.bundleIdentifier == "com.kuschqin.ideck.freshtest",
          let resources = bundle.resourceURL?.appendingPathComponent("LabCompatibility", isDirectory: true) else {
        return Int32(EPERM)
    }
    do {
        let run = URL(fileURLWithPath: String(cString: path), isDirectory: true).standardizedFileURL
        guard run.resolvingSymlinksInPath().path == run.path else { return Int32(EPERM) }
        let drive = run.appendingPathComponent("drive_c", isDirectory: true)
        try FileManager.default.createDirectory(at: drive, withIntermediateDirectories: false,
                                                attributes: [.posixPermissions: 0o700])
        let receiver = try LabOwnedHTTPReceiver(
            drive: drive,
            parent: Data(contentsOf: resources.appendingPathComponent("ideck-live-http-parent.exe")),
            child: Data(contentsOf: resources.appendingPathComponent("ideck-live-http-child.exe")))
        let probe = try Data(contentsOf: resources.appendingPathComponent("owned-steam-http-mailbox"))
        let nonce = String(UUID().uuidString.lowercased().filter { $0 != "-" }.prefix(24))
        let origin = try LabOwnedHTTPOrigin(nonce: nonce, lifetime: .seconds(330))
        let opened = DispatchGroup()
        opened.enter()
        var port: UInt16?
        origin.start(ready: { url in
            port = url.port.flatMap(UInt16.init(exactly:))
            opened.leave()
        }, finished: { success in
            ideck_lab_owned_http_origin_closed(success ? 1 : 0)
        })
        guard opened.wait(timeout: .now() + .seconds(5)) == .success, let port else {
            origin.cancel()
            return Int32(ETIMEDOUT)
        }
        let status = probe.withUnsafeBytes { data in
            nonce.withCString { route in
                withUnsafeBytes(of: receiver.reportID.uuid) { token in
                    ideck_lab_owned_http_probe_configure(data.baseAddress, data.count, port, route,
                                                        token.bindMemory(to: UInt8.self).baseAddress!)
                }
            }
        }
        guard status == 0 else {
            origin.cancel()
            return status
        }
        observeOwnedFixture(receiver, origin: origin, in: run)
        return 0
    } catch {
        return Int32(EIO)
    }
}

private func observeOwnedFixture(_ receiver: LabOwnedHTTPReceiver, origin: LabOwnedHTTPOrigin, in run: URL) {
    var receiver = receiver
    let deadline = DispatchTime.now() + .seconds(334)
    let timer = DispatchSource.makeTimerSource(queue: DispatchQueue(label: "iDeck.owned-http-probe"))
    timer.setEventHandler {
        var result = "timed_out"
        var ready = false
        do {
            switch try receiver.poll() {
            case .ready(let fixture):
                #if IDECK_LAB_OWNED_HTTP_WINE
                LabOwnedHTTPWine.offer(fixture, prefix: run)
                #else
                _ = fixture
                #endif
                ready = true
                result = "owned_windows_fixture_ready"
            case .waitingForSubmission, .waitingForResult:
                if DispatchTime.now() < deadline { return }
            }
        } catch {
            result = "evidence_refused"
        }
        timer.cancel()
        ideck_lab_owned_http_origin_closed(ready ? 1 : 0)
        origin.cancel()
        let report: [String: Any] = [
            "schema": 1, "scope": "owned_http_fixture_only", "result": result,
            "pid": getpid(), "build": Bundle.main.object(forInfoDictionaryKey: "CFBundleVersion") as? String ?? "",
            "report_token": receiver.reportID.uuidString.lowercased(),
            "fixture_ready": ready, "gameplay_qualified": false
        ]
        do {
            try JSONSerialization.data(withJSONObject: report).write(
                to: run.appendingPathComponent("owned-http-prepared.json"), options: [.withoutOverwriting])
        } catch {
            NSLog("IDECK_OWNED_HTTP_CONTROL_V1 receipt_write_failed=1")
        }
    }
    timer.schedule(deadline: .now(), repeating: .milliseconds(100), leeway: .milliseconds(20))
    timer.activate()
}
