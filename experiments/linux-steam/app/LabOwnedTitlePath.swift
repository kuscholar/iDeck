// SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception

import CryptoKit
import Foundation
import UIKit

@_cdecl("ideck_lab_offer_owned_title_path")
func ideckLabOfferOwnedTitlePath(_ viewer: UnsafeRawPointer) {
    let controller = Unmanaged<UIViewController>.fromOpaque(viewer).takeUnretainedValue()
    MainActor.assumeIsolated { LabOwnedTitlePath.offer(in: controller) }
}

/// A no-Steam-API Windows executable verifies the isolated prefix's mapped
/// module and working-directory paths while the Linux frontend stays live.
private final class LabOwnedTitlePath {
    private static let flag = "linux-steam-owned-title-path-control"
    private static let sequence: UInt64 = 1
    @MainActor private static var attempted = false
    private let token = UUID()
    private let viewer: UIViewController
    private let root: URL
    private let wave: UInt32
    private let templateHash = "7fe642c4e07910d5956e43bac243e01fd079c271391f22283dd1e377e876cc9f"
    private let fixtureHash = "355b09fa86b6cd68af8e45e4eab280e3a6ad6adbefa88b204d426e49e73e2052"
    @MainActor private var awaitingJIT = false
    @MainActor private var holdsInput = false

    private var prefix: URL { root.appendingPathComponent(IDECK_OWNED_TITLE_PREFIX) }
    private var tokenString: String { token.uuidString.lowercased() }

    @MainActor
    static func offer(in viewer: UIViewController) {
        let args = ProcessInfo.processInfo.arguments
        guard Bundle.main.bundleIdentifier == "com.kuschqin.ideck.freshtest", !attempted,
              args.filter({ $0 == flag }).count == 1,
              args.filter({ $0 == "linux-steam-retained-frontend" }).count == 1,
              SigningStatus.current.debuggable else { return }
        attempted = true
        wait(in: viewer, deadline: .now() + .seconds(150))
    }

    @MainActor
    private static func wait(in viewer: UIViewController, deadline: DispatchTime) {
        let wave = liveWave()
        if wave != 0, IDECKLabSteamInputAdmissionForViewer(viewer) == .ready {
            guard let support = FileManager.default.urls(for: .applicationSupportDirectory, in: .userDomainMask).first,
                  viewer.view.window?.rootViewController === viewer else { return }
            let root = support.resolvingSymlinksInPath()
                .appendingPathComponent("iDeckLinuxLab/NativeDiagnostics", isDirectory: true)
                .appendingPathComponent("owned-title-path-" + UUID().uuidString.lowercased(), isDirectory: true)
            let control = Self(viewer: viewer, root: root, wave: wave)
            DispatchQueue.global(qos: .utility).async { control.prepare() }
        } else if DispatchTime.now() < deadline {
            DispatchQueue.main.asyncAfter(deadline: .now() + .milliseconds(250)) { wait(in: viewer, deadline: deadline) }
        } else {
            NSLog("IDECK_OWNED_TITLE_PATH_V1 retained_viewer_not_ready")
        }
    }

    private static func liveWave() -> UInt32 {
        var state = ideck_frontend_result()
        guard ideck_retained_frontend_snapshot(&state) == 0, state.error == 0 else { return 0 }
        if state.phase == Int32(IDECK_FRONTEND_RUNNING.rawValue) { return state.wave }
        return state.wave == 1 && state.phase == Int32(IDECK_FRONTEND_PREPARING.rawValue) &&
            strcmp(ideck_linux_lab_stage(), "guest-running") == 0 ? state.wave : 0
    }

    private init(viewer: UIViewController, root: URL, wave: UInt32) {
        self.viewer = viewer
        self.root = root
        self.wave = wave
    }

    private var live: Bool { Self.liveWave() == wave }
    private func fileHash(_ path: URL) throws -> String {
        SHA256.hash(data: try Data(contentsOf: path, options: .mappedIfSafe))
            .map { String(format: "%02x", $0) }.joined()
    }

    private func prepare() {
        do {
            guard let template = Bundle.main.url(forResource: "prefix-template.tar", withExtension: "gz"),
                  let executable = Bundle.main.url(forResource: "owned-title-path", withExtension: "exe"),
                  try fileHash(template) == templateHash, try fileHash(executable) == fixtureHash,
                  root.deletingLastPathComponent().resolvingSymlinksInPath().path ==
                    root.deletingLastPathComponent().path else { throw POSIXError(.EPERM) }
            try FileManager.default.createDirectory(at: root, withIntermediateDirectories: false,
                                                    attributes: [.posixPermissions: 0o700])
            var preparation = ideck_owned_title_preparation()
            let status = ideck_lab_owned_title_prepare(root.path, template.path, executable.path, &preparation)
            let receipt: [String: Any] = [
                "schema": 1, "build": Bundle.main.object(forInfoDictionaryKey: "CFBundleVersion") as? String ?? "",
                "pid": getpid(), "token": tokenString, "wave": wave, "status": status,
                "stage": preparation.stage, "system_var_alias": preparation.system_var_alias == 1
            ]
            try JSONSerialization.data(withJSONObject: receipt, options: [.sortedKeys])
                .write(to: root.appendingPathComponent("prefix-preparation.json"), options: [.withoutOverwriting])
            guard status == 0 else { finish("prefix_refused", status: status); return }
            DispatchQueue.main.async { self.requestJIT() }
        } catch {
            NSLog("IDECK_OWNED_TITLE_PATH_V1 setup_refused")
        }
    }

    @MainActor
    private func requestJIT() {
        guard live, viewer.view.window?.rootViewController === viewer,
              viewer.presentedViewController == nil, !JITCoordinator.shared.busy else {
            finish("jit_admission_refused")
            return
        }
        if jit_check_debugged(), StikJITHelper.ready { holdInput(); return }
        let alert = UIAlertController(title: "Owned Wine path test",
            message: "Enable JIT to run the bundled Windows path test while Linux Steam stays open.",
            preferredStyle: .alert)
        awaitingJIT = true
        alert.addAction(UIAlertAction(title: "Cancel", style: .cancel) { _ in
            guard self.awaitingJIT else { return }
            self.awaitingJIT = false
            self.finish("jit_cancelled")
        })
        alert.addAction(UIAlertAction(title: "Enable JIT", style: .default) { _ in
            guard self.awaitingJIT else { return }
            self.awaitingJIT = false
            JITCoordinator.shared.enableBuiltIn { result in
                guard case .success = result else { self.finish("jit_helper_refused"); return }
                self.holdInput()
            }
        })
        viewer.present(alert, animated: true)
        DispatchQueue.main.asyncAfter(deadline: .now() + .seconds(90)) { [weak alert] in
            guard self.awaitingJIT else { return }
            self.awaitingJIT = false
            alert?.dismiss(animated: true)
            self.finish("jit_action_timed_out")
        }
    }

    @MainActor
    private func holdInput() {
        guard live, IDECKLabSteamInputAdmissionForViewer(viewer) == .ready else {
            finish("linux_input_owner_refused")
            return
        }
        let accepted = IDECKLabHoldSteamInput(viewer, token) { confirmed in
            guard confirmed else { self.finish("linux_input_release_unconfirmed"); return }
            self.holdsInput = true
            DispatchQueue.global(qos: .userInitiated).async { self.launch() }
        }
        if !accepted { finish("linux_input_hold_refused") }
    }

    private func launch() {
        var state = ideck_wine_initial_snapshot()
        guard live, jit_check_debugged(), StikJITHelper.ready, !StikJITHelper.poolTaken,
              wine_process_is_running() == 0, wineserver_is_running() == 0,
              ideck_lab_wine_initial_snapshot(&state) == 0, state.generation == 0,
              let pool = StikJITHelper.allocatePool(poolSize: 896 * 1024 * 1024) else {
            finish("runtime_preflight_refused")
            return
        }
        guard setenv("WINE_IOS_JIT_RX", String(format: "%lx", Int(bitPattern: pool.rx)), 1) == 0,
              setenv("WINE_IOS_JIT_RW", String(format: "%lx", Int(bitPattern: pool.rw)), 1) == 0,
              setenv("WINE_IOS_JIT_SIZE", String(format: "%lx", pool.size), 1) == 0,
              export("WINE_IOS_JIT_HOLE", StikJITHelper.poolHole),
              export("WINE_IOS_JIT_HOLE2", StikJITHelper.poolHole2),
              export("WINE_IOS_JIT_TAIL_REGION", StikJITHelper.poolLow.map { ($0.rx, $0.size) }),
              setenv("MADEIRA_EXE", IDECK_OWNED_TITLE_EXE, 1) == 0,
              setenv("MADEIRA_WORKDIR", IDECK_OWNED_TITLE_CWD, 1) == 0,
              unsetenv("MADEIRA_ARGS") == 0, unsetenv("MADEIRA_DESKTOP") == 0, live else {
            finish("runtime_environment_refused")
            return
        }
        StikJITHelper.detachDebugger()
        let server = ideck_lab_owned_wineserver_start(prefix.path, Self.sequence, tokenString)
        guard server == 0 else {
            finish("wineserver_start_refused", status: server, safeToResume: server != EIO)
            return
        }
        let deadline = DispatchTime.now() + .seconds(15)
        while wineserver_is_running() != 0 && wineserver_is_ready() == 0 && live && DispatchTime.now() < deadline {
            Thread.sleep(forTimeInterval: 0.05)
        }
        guard wineserver_is_ready() != 0, wineserver_is_running() != 0, live,
              ideck_lab_wine_start_owned_title_path(prefix.path, Self.sequence, tokenString) == 0 else {
            stopUnusedServer()
            return
        }
        observe()
    }

    private func export(_ name: String, _ range: (Int, Int)?) -> Bool {
        guard let (start, end) = range else { return unsetenv(name) == 0 }
        return setenv(name, String(format: "%lx:%lx", start, end), 1) == 0
    }

    private func stopUnusedServer() {
        DispatchQueue.global(qos: .utility).async {
            let status = ideck_lab_owned_wineserver_stop(Self.sequence, self.tokenString)
            self.finish("wine_start_unconfirmed", status: status, safeToResume: status == 0)
        }
        DispatchQueue.global(qos: .utility).asyncAfter(deadline: .now() + .seconds(15)) {
            self.finish("wineserver_stop_timed_out", safeToResume: false)
        }
    }

    private func observe() {
        let deadline = DispatchTime.now() + .seconds(90)
        var state = ideck_wine_initial_snapshot()
        while DispatchTime.now() < deadline {
            guard ideck_lab_wine_initial_snapshot(&state) == 0 else { break }
            if state.phase == IDECK_WINE_INITIAL_JOINED.rawValue {
                let owner = withUnsafeBytes(of: state.report.report_token) { bytes in
                    String(bytes: bytes.prefix(while: { $0 != 0 }), encoding: .ascii)
                }
                let joined = state.generation == 1 && state.report.capture_sequence == Self.sequence &&
                    owner == tokenString && state.initial_created == 1 && state.initial_joined == 1 &&
                    state.create_error == 0 && state.observer_error == 0 &&
                    state.body_result_source == IDECK_WINE_BODY_LONGJMP.rawValue &&
                    state.server_join_state == IDECK_WINE_SERVER_JOINED.rawValue && state.server_join_error == 0 &&
                    state.server_main_outcome == IDECK_WINE_SERVER_MAIN_RETURNED_ZERO.rawValue
                let marker = root.appendingPathComponent(
                    "library/steamapps/common/Owned fixture/data/windows-path-readback.txt")
                let published = (try? Data(contentsOf: marker)) == Data("owned-win32-paths-v1".utf8)
                let result = !joined ? "runtime_join_unverified" :
                    state.body_exit_code == 0 && published ? "owned_windows_paths_verified" : "windows_path_check_failed"
                finish(result, status: Int32(bitPattern: state.body_exit_code), safeToResume: joined)
                return
            }
            if state.phase != IDECK_WINE_INITIAL_ACTIVE.rawValue { break }
            Thread.sleep(forTimeInterval: 0.05)
        }
        finish("wine_terminal_unconfirmed", safeToResume: false)
    }

    @MainActor private var finished = false

    private func finish(_ result: String, status: Int32? = nil, safeToResume: Bool = true) {
        DispatchQueue.main.async {
            guard !self.finished else { return }
            self.finished = true
            let resumed = self.holdsInput && safeToResume && self.live &&
                IDECKLabResumeSteamInput(self.viewer, self.token)
            var receipt: [String: Any] = [
                "scope": "owned_windows_title_path_control", "schema": 1, "pid": getpid(),
                "build": Bundle.main.object(forInfoDictionaryKey: "CFBundleVersion") as? String ?? "",
                "result": result, "token": self.tokenString, "wave_before": self.wave,
                "wave_after": Self.liveWave(), "input_resumed": resumed, "gameplay_qualified": false
            ]
            receipt["status"] = status
            do {
                try JSONSerialization.data(withJSONObject: receipt, options: [.sortedKeys])
                    .write(to: self.root.appendingPathComponent("readback.json"), options: [.withoutOverwriting])
            } catch { NSLog("IDECK_OWNED_TITLE_PATH_V1 receipt_refused") }
        }
    }
}
