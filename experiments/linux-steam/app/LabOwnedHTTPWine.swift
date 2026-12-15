// SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception

import Foundation
import UIKit

/// One owned diagnostic. The original Steam guest stays live while the
/// fixed Windows fixture runs in a disposable Wine prefix.
final class LabOwnedHTTPWine {
    private enum UnclaimedStop { case idle, waiting, published }
    private static let mode = "linux-steam-owned-http-wine-control"
    private static let sequence: UInt64 = 1
    private let fixture: LabWindowsExitFixture
    private let prefix: URL
    private let wave: UInt32
    private var machPortsAtStart: UInt32?
    private var machPortsWhileRunning: UInt32 = 0
    private var assessedRunningPorts = false
    @MainActor private var awaitingJITTap = false
    @MainActor private var unclaimedStop = UnclaimedStop.idle
    @MainActor private weak var steamController: UIViewController?

    static func offer(_ fixture: LabWindowsExitFixture, prefix: URL) {
        let arguments = ProcessInfo.processInfo.arguments
        guard arguments.filter({ $0 == mode }).count == 1,
              arguments.contains("linux-steam-retained-frontend"),
              !arguments.contains("madeira-linux-lab-setup"),
              !arguments.contains("linux-steam-owned-http-prepare") else { return }
        let launch = Self(fixture: fixture, prefix: prefix, wave: liveWave())
        DispatchQueue.main.async { launch.offerJIT() }
    }

    private init(fixture: LabWindowsExitFixture, prefix: URL, wave: UInt32) {
        self.fixture = fixture
        self.prefix = prefix
        self.wave = wave
    }

    private static func liveWave() -> UInt32 {
        var state = ideck_frontend_result()
        guard ideck_retained_frontend_snapshot(&state) == 0, state.error == 0 else { return 0 }
        if state.phase == Int32(IDECK_FRONTEND_RUNNING.rawValue) { return state.wave }
        // Wave 1 uses the startup adapter directly. Later waves report
        // through the retained owner; the one-shot startup stage is stale.
        return state.wave == 1 &&
            state.phase == Int32(IDECK_FRONTEND_PREPARING.rawValue) &&
            strcmp(ideck_linux_lab_stage(), "guest-running") == 0 ? state.wave : 0
    }

    private var linuxStillLive: Bool { wave != 0 && Self.liveWave() == wave }

    @MainActor
    private func offerJIT() {
        guard linuxStillLive, SigningStatus.current.debuggable else {
            finish("live_wave_or_debug_signing_refused")
            return
        }
        if jit_check_debugged(), StikJITHelper.ready {
            acquireSteamInput()
            return
        }
        let windows = UIApplication.shared.connectedScenes.compactMap { $0 as? UIWindowScene }
            .filter { $0.activationState == .foregroundActive }.flatMap(\.windows)
        guard var presenter = windows.first(where: { $0.isKeyWindow })?.rootViewController else {
            finish("jit_button_unavailable")
            return
        }
        while let presented = presenter.presentedViewController { presenter = presented }
        guard !(presenter is UIAlertController), !JITCoordinator.shared.busy else {
            finish("jit_button_unavailable")
            return
        }
        let alert = UIAlertController(
            title: "Owned Windows runtime test",
            message: "The Linux guest is running. Enable JIT to start the bundled Windows test.",
            preferredStyle: .alert)
        alert.addAction(UIAlertAction(title: "Cancel", style: .cancel) { _ in
            guard self.awaitingJITTap else { return }
            self.awaitingJITTap = false
            self.finish("jit_cancelled")
        })
        alert.addAction(UIAlertAction(title: "Enable JIT", style: .default) { _ in
            guard self.awaitingJITTap else { return }
            self.awaitingJITTap = false
            guard self.linuxStillLive else { self.finish("linux_wave_no_longer_live"); return }
            // Same built-in debugger helper as the Lab setup page. This path
            // never invokes a VPN/cellular shortcut or handles device trust.
            JITCoordinator.shared.enableBuiltIn { result in
                guard case .success = result else { self.finish("jit_helper_refused"); return }
                self.acquireSteamInput()
            }
        })
        awaitingJITTap = true
        presenter.present(alert, animated: true)
        DispatchQueue.main.asyncAfter(deadline: .now() + .seconds(60)) { [weak alert] in
            guard self.awaitingJITTap else { return }
            self.awaitingJITTap = false
            alert?.dismiss(animated: true)
            self.finish("jit_action_timed_out")
        }
    }

    @MainActor
    private func acquireSteamInput() {
        guard linuxStillLive, let controller = foregroundSteamViewer() else {
            finish("steam_input_owner_unavailable")
            return
        }
        waitForSteamInput(controller, deadline: .now() + .seconds(5))
    }

    @MainActor
    private func foregroundSteamViewer() -> LinuxSteamViewController? {
        let windows = UIApplication.shared.connectedScenes.compactMap { $0 as? UIWindowScene }
            .filter { $0.activationState == .foregroundActive }.flatMap(\.windows)
        return windows.first(where: { $0.isKeyWindow })?.rootViewController as? LinuxSteamViewController
    }

    @MainActor
    private func waitForSteamInput(_ controller: LinuxSteamViewController, deadline: DispatchTime) {
        guard linuxStillLive, foregroundSteamViewer() === controller else {
            finish("steam_input_owner_unavailable")
            return
        }
        guard DispatchTime.now() < deadline else {
            finish("steam_input_frame_timed_out")
            return
        }
        switch IDECKLabSteamInputAdmissionForViewer(controller) {
        case .waitingForFrame:
            DispatchQueue.main.asyncAfter(deadline: min(deadline, .now() + .milliseconds(100))) {
                self.waitForSteamInput(controller, deadline: deadline)
            }
        case .ready:
            holdSteamInput(controller)
        default:
            finish("steam_input_owner_unavailable")
        }
    }

    @MainActor
    private func holdSteamInput(_ controller: LinuxSteamViewController) {
        let started = ProcessInfo.processInfo.systemUptime
        let accepted = IDECKLabHoldSteamInput(controller, fixture.reportID) { released in
            guard released else { self.finish("steam_input_release_unconfirmed"); return }
            self.steamController = controller
            guard ProcessInfo.processInfo.systemUptime - started <= 3, self.linuxStillLive else {
                self.finish("steam_input_admission_expired")
                return
            }
            DispatchQueue.global(qos: .userInitiated).async { self.launch() }
        }
        if !accepted { finish("steam_input_owner_unavailable") }
    }

    private func launch() {
        var previous = ideck_wine_initial_snapshot()
        guard linuxStillLive, jit_check_debugged(), StikJITHelper.ready, !StikJITHelper.poolTaken,
              wine_process_is_running() == 0, wineserver_is_running() == 0,
              ideck_lab_wine_initial_snapshot(&previous) == 0, previous.generation == 0 else {
            finish("runtime_admission_refused")
            return
        }
        // Stock non-Dock size and the same debugger-backed RX/RW pool interface.
        guard let pool = StikJITHelper.allocatePool(poolSize: 896 * 1024 * 1024) else {
            finish("jit_pool_refused")
            return
        }
        guard setenv("WINE_IOS_JIT_RX", String(format: "%lx", Int(bitPattern: pool.rx)), 1) == 0,
              setenv("WINE_IOS_JIT_RW", String(format: "%lx", Int(bitPattern: pool.rw)), 1) == 0,
              setenv("WINE_IOS_JIT_SIZE", String(format: "%lx", pool.size), 1) == 0,
              exportHole("WINE_IOS_JIT_HOLE", StikJITHelper.poolHole),
              exportHole("WINE_IOS_JIT_HOLE2", StikJITHelper.poolHole2),
              exportHole("WINE_IOS_JIT_TAIL_REGION", StikJITHelper.poolLow.map { ($0.rx, $0.size) }),
              setenv("MADEIRA_EXE", fixture.windowsExecutable, 1) == 0,
              unsetenv("MADEIRA_ARGS") == 0, unsetenv("MADEIRA_DESKTOP") == 0,
              unsetenv("MADEIRA_WORKDIR") == 0 else {
            finish("launch_environment_refused")
            return
        }
        StikJITHelper.detachDebugger()
        machPortsAtStart = exceptionCoverage()
        guard linuxStillLive, fixture.stagedPathMatches(directoryIn: prefix) else {
            finish("live_wave_or_fixture_path_refused")
            return
        }

        let token = fixture.reportID.uuidString.lowercased()
        let serverStart = ideck_lab_owned_wineserver_start(prefix.path, Self.sequence, token)
        guard serverStart == 0 else {
            finish("wineserver_start_refused", requireLiveOwner: serverStart != EIO)
            return
        }
        let deadline = DispatchTime.now() + .seconds(15)
        while wineserver_is_running() != 0, wineserver_is_ready() == 0,
              linuxStillLive, DispatchTime.now() < deadline {
            Thread.sleep(forTimeInterval: 0.05)
        }
        guard wineserver_is_ready() != 0, wineserver_is_running() != 0,
              linuxStillLive, fixture.stagedPathMatches(directoryIn: prefix) else {
            finishAfterUnclaimedStop("wineserver_or_live_wave_unready", token: token)
            return
        }
        guard ideck_lab_wine_start_owned_typed_fixture(prefix.path, Self.sequence, token) == 0 else {
            finishAfterUnclaimedStop("typed_start_refused", token: token)
            return
        }
        observe()
    }

    private func exportHole(_ name: String, _ range: (Int, Int)?) -> Bool {
        if let (start, end) = range {
            return setenv(name, String(format: "%lx:%lx", start, end), 1) == 0
        }
        return unsetenv(name) == 0
    }

    private func exceptionCoverage() -> UInt32? {
        var mask: UInt32 = 0
        return ideck_lab_owned_wine_exception_coverage(&mask) == 0 ? mask : nil
    }

    private func observe() {
        let deadline = DispatchTime.now() + .seconds(90)
        do {
            while DispatchTime.now() < deadline {
                if let observed = try fixture.readJoinedTerminal(sequence: Self.sequence, generation: 1) {
                    let childResult = observed.child.exitCode == 7 ? "owned_child_exited_7" : "owned_child_failed"
                    finish(observed.serverJoinedNormally ? childResult : "wine_server_exit_unverified",
                           terminal: observed)
                    return
                }
                if let mask = exceptionCoverage() {
                    assessedRunningPorts = true
                    machPortsWhileRunning |= mask
                }
                Thread.sleep(forTimeInterval: 0.05)
            }
            finish("joined_terminal_timed_out", requireLiveOwner: true)
        } catch {
            finish("joined_terminal_refused", requireLiveOwner: true)
        }
    }

    private func finishAfterUnclaimedStop(_ result: String, token: String) {
        DispatchQueue.main.async {
            guard self.unclaimedStop == .idle else { return }
            self.unclaimedStop = .waiting
            let deadline = DispatchTime.now() + .seconds(15)
            DispatchQueue.main.asyncAfter(deadline: deadline) {
                self.acceptUnclaimedStop(result, status: ETIMEDOUT)
            }
            DispatchQueue.global(qos: .utility).async {
                let status = ideck_lab_owned_wineserver_stop(Self.sequence, token)
                DispatchQueue.main.async {
                    self.acceptUnclaimedStop(result, status: DispatchTime.now() < deadline ? status : ETIMEDOUT)
                }
            }
        }
    }

    @MainActor
    private func acceptUnclaimedStop(_ result: String, status: Int32) {
        guard unclaimedStop == .waiting else { return }
        unclaimedStop = .published
        finish(result, requireLiveOwner: status != 0, unclaimedStopStatus: status)
    }

    private func finish(_ result: String, terminal: LabWindowsExitFixture.JoinedTerminal? = nil,
                        requireLiveOwner: Bool = false, unclaimedStopStatus: Int32? = nil) {
        DispatchQueue.main.async {
            let holdInput = requireLiveOwner || !self.linuxStillLive ||
                terminal?.serverJoinedNormally == false
            let resumed = !holdInput && self.steamController.map {
                IDECKLabResumeSteamInput($0, self.fixture.reportID)
            } == true
            self.writeReceipt(result, terminal: terminal, unclaimedStopStatus: unclaimedStopStatus,
                              inputResumed: resumed, unresolvedOwner: holdInput && self.steamController != nil)
        }
    }

    private func writeReceipt(_ result: String, terminal: LabWindowsExitFixture.JoinedTerminal?,
                              unclaimedStopStatus: Int32?, inputResumed: Bool, unresolvedOwner: Bool) {
        var receipt: [String: Any] = [
            "schema": 1, "scope": "owned_http_wine_control_only", "result": result,
            "pid": getpid(), "build": Bundle.main.object(forInfoDictionaryKey: "CFBundleVersion") as? String ?? "",
            "report_token": fixture.reportID.uuidString.lowercased(),
            "linux_wave_at_callback": wave, "linux_wave_at_receipt": Self.liveWave(),
            "requires_owned_server_stop": unclaimedStopStatus != nil,
            "steam_input_reopened": inputResumed, "steam_input_held_pending_join": unresolvedOwner,
            "gameplay_qualified": false
        ]
        receipt["owned_server_stop_status"] = unclaimedStopStatus
        receipt["exceptions_after_debugger_detach"] = machPortsAtStart
        if assessedRunningPorts { receipt["exceptions_observed_before_join"] = machPortsWhileRunning }
        if let terminal {
            receipt["generation"] = terminal.generation
            receipt["capture_sequence"] = Self.sequence
            receipt["parent_exit_code"] = terminal.parentExitCode
            receipt["child_exit_code"] = terminal.child.exitCode
            receipt["server_join_state"] = terminal.serverJoinState
            receipt["server_join_error"] = terminal.serverJoinError
            receipt["server_main_outcome"] = terminal.serverMainOutcome
            receipt["exceptions_after_initial_join"] = exceptionCoverage()
        }
        do {
            try JSONSerialization.data(withJSONObject: receipt).write(
                to: prefix.appendingPathComponent("owned-http-wine.json"), options: [.withoutOverwriting])
        } catch {
            NSLog("IDECK_OWNED_HTTP_WINE_V1 receipt_write_failed=1")
        }
    }
}
