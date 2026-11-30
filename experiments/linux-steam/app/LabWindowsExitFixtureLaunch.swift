// SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception

// Appended to the private Lab ContentView source by the package control.
private struct LabWindowsExitFixtureLaunch {
    static let mode = "ideck-owned-wine-handle-control"
    static let sequence: UInt64 = 1
    @MainActor private static var attempted = false
    let fixture: LabWindowsExitFixture
    let receipt: URL

    @MainActor
    static func prepare() throws -> Self? {
        let args = ProcessInfo.processInfo.arguments
        guard Bundle.main.bundleIdentifier == "com.kuschqin.ideck.freshtest",
              args.filter({ $0 == mode }).count == 1,
              args.filter({ $0 == "madeira-linux-lab-setup" }).count == 1,
              !args.contains(where: { $0.hasPrefix("linux-") || $0 == "ideck-owned-wine-loopback-control" }),
              !attempted, StikJITHelper.ready, jit_check_debugged(),
              !StikJITHelper.poolTaken,
              wine_process_is_running() == 0, wineserver_is_running() == 0,
              LibraryModel.sessionsThisRun == 0 else { return nil }
        var previous = ideck_wine_initial_snapshot()
        guard ideck_lab_wine_initial_snapshot(&previous) == 0, previous.generation == 0 else {
            return nil
        }
        attempted = true
        guard let support = FileManager.default.urls(for: .applicationSupportDirectory, in: .userDomainMask).first else {
            throw POSIXError(.ENOENT)
        }
        let lab = support.resolvingSymlinksInPath().appendingPathComponent("iDeckLinuxLab", isDirectory: true)
        let prefix = lab.appendingPathComponent("LinuxSteamRootFS/MadeiraPrefix", isDirectory: true).standardizedFileURL
        let diagnostics = lab.appendingPathComponent("NativeDiagnostics", isDirectory: true).standardizedFileURL
        guard prefix.resolvingSymlinksInPath().path == prefix.path,
              diagnostics.resolvingSymlinksInPath().path == diagnostics.path,
              SteamUIExperiment.runtimePrefix.resolvingSymlinksInPath().standardizedFileURL.path == prefix.path,
              let parent = Bundle.main.url(forResource: "ideck-owned-parent", withExtension: "exe", subdirectory: "LabCompatibility"),
              let child = Bundle.main.url(forResource: "ideck-owned-child", withExtension: "exe", subdirectory: "LabCompatibility") else {
            throw POSIXError(.EPERM)
        }
        let fixture = try LabWindowsExitFixture(drive: prefix.appendingPathComponent("drive_c", isDirectory: true),
                                               parent: Data(contentsOf: parent), child: Data(contentsOf: child))
        let name = "wine-handle-" + fixture.reportID.uuidString.lowercased() + ".json"
        return Self(fixture: fixture, receipt: diagnostics.appendingPathComponent(name))
    }

    func preparedEnvironment() -> Bool {
        setenv("MADEIRA_EXE", fixture.windowsExecutable, 1) == 0 &&
        unsetenv("MADEIRA_ARGS") == 0 &&
        unsetenv("MADEIRA_DESKTOP") == 0
    }

    func start(prefix: String) -> Int32 {
        var previous = ideck_wine_initial_snapshot()
        guard jit_check_debugged(), wine_process_is_running() == 0,
              ideck_lab_wine_initial_snapshot(&previous) == 0, previous.generation == 0,
              preparedEnvironment() else { return -1 }
        let token = fixture.reportID.uuidString.lowercased()
        let result = prefix.withCString { p in
            token.withCString { ideck_lab_wine_process_start_for_report(p, Self.sequence, $0) }
        }
        guard result == 0 else { return result }
        DispatchQueue.global(qos: .utility).async { observe() }
        return 0
    }

    private func observe() {
        let bound = DispatchTime.now().uptimeNanoseconds + 90_000_000_000
        let build = Bundle.main.object(forInfoDictionaryKey: "CFBundleVersion") as? String ?? ""
        var report: [String: Any] = ["schema": 1, "scope": "owned_windows_handle_control_only",
            "build": build, "pid": getpid(), "generation": 1, "capture_sequence": Self.sequence,
            "report_token": fixture.reportID.uuidString.lowercased(), "gameplay_qualified": false]
        report["result"] = "timed_out"
        do {
            while DispatchTime.now().uptimeNanoseconds < bound {
                if let observed = try fixture.readJoinedTerminal(sequence: Self.sequence, generation: 1) {
                    report["result"] = observed.parentExitCode == 44 ? "owned_child_exit_observed" : "owned_child_unexpected_exit"
                    report["parent_exit_code"] = observed.parentExitCode
                    report["child_exit_code"] = observed.child.exitCode
                    report["parent_windows_pid"] = observed.child.parentPID
                    report["child_windows_pid"] = observed.child.childPID
                    break
                }
                Thread.sleep(forTimeInterval: 0.1)
            }
        } catch let error as POSIXError {
            report["result"] = "evidence_refused"
            report["posix"] = error.code.rawValue
        } catch {
            report["result"] = "evidence_refused"
        }
        do {
            let serialized = try JSONSerialization.data(withJSONObject: report)
            try serialized.write(to: receipt, options: [.withoutOverwriting])
        } catch {
            NSLog("IDECK_WINE_HANDLE_CONTROL_V1 receipt_write_failed=1")
        }
    }
}

extension ContentView {
    @MainActor
    private func launchLabWindowsExitFixtureIfRequested() {
        guard library.current == nil else { return }
        do {
            guard let fixture = try LabWindowsExitFixtureLaunch.prepare(),
                  fixture.preparedEnvironment() else { return }
            NSLog("IDECK_WINE_HANDLE_CONTROL_V1 starting_owned_fixture=1")
            runWineFullSequence(labHandleFixture: fixture)
        } catch {
            NSLog("IDECK_WINE_HANDLE_CONTROL_V1 preflight_refused=1")
        }
    }
}
