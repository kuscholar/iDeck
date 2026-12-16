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
    @MainActor private static var offered = false
    @MainActor private static var attempted = false
    private let token = UUID()
    private let viewer: UIViewController
    private let root: URL
    private let wave: UInt32
    private let templateHash = "7fe642c4e07910d5956e43bac243e01fd079c271391f22283dd1e377e876cc9f"
    private let fixtureHash = "1870b9e491a2bb935470c35ccfa90404579824bf8ed6d874e939b0502f4b26fb"
    @MainActor private var awaitingJIT = false
    @MainActor private var holdsInput = false

    private var prefix: URL { root.appendingPathComponent(IDECK_OWNED_TITLE_PREFIX) }
    private var tokenString: String { token.uuidString.lowercased() }

    @MainActor
    static func offer(in viewer: UIViewController) {
        let args = ProcessInfo.processInfo.arguments
        guard Bundle.main.bundleIdentifier == "com.kuschqin.ideck.freshtest", !offered,
              args.filter({ $0 == flag }).count == 1,
              args.filter({ $0 == "linux-steam-retained-frontend" }).count == 1,
              SigningStatus.current.debuggable else { return }
        offered = true

        // The operator verifies the real interactive Library before using
        // this diagnostic control. The updater alone can present RFB frames.
        let button = UIButton(configuration: .borderedProminent())
        button.setTitle("Arm x64 callback test", for: .normal)
        button.translatesAutoresizingMaskIntoConstraints = false
        button.addAction(UIAction { [weak viewer, weak button] _ in
            guard let viewer, let button, !attempted,
                  viewer.view.window?.rootViewController === viewer,
                  viewer.presentedViewController == nil else { return }
            let wave = liveWave()
            guard wave == 2, IDECKLabSteamInputAdmissionForViewer(viewer) == .ready,
                  let support = FileManager.default.urls(for: .applicationSupportDirectory,
                                                         in: .userDomainMask).first else {
                NSLog("IDECK_OWNED_TITLE_PATH_V1 operator_admission_not_ready")
                return
            }
            attempted = true
            button.removeFromSuperview()
            let root = support.resolvingSymlinksInPath()
                .appendingPathComponent("iDeckLinuxLab/NativeDiagnostics", isDirectory: true)
                .appendingPathComponent("owned-title-path-" + UUID().uuidString.lowercased(), isDirectory: true)
            let control = Self(viewer: viewer, root: root, wave: wave)
            DispatchQueue.global(qos: .utility).async { control.prepare() }
        }, for: .touchUpInside)
        viewer.view.addSubview(button)
        NSLayoutConstraint.activate([
            button.leadingAnchor.constraint(equalTo: viewer.view.safeAreaLayoutGuide.leadingAnchor, constant: 16),
            button.bottomAnchor.constraint(equalTo: viewer.view.safeAreaLayoutGuide.bottomAnchor, constant: -64)
        ])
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
        if jit_check_debugged(), StikJITHelper.ready { armQuery(); return }
        let alert = UIAlertController(title: "Linux Steam callback test",
            message: "Enable JIT, then press Play once on Ratatan. This checks a bundled x64 test program only. The game will not start.",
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
                self.armQuery()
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
    private func armQuery() {
        guard live, jit_check_debugged(), StikJITHelper.ready,
              !StikJITHelper.poolTaken, ideck_air_arm() == 1 else {
            finish("arm_refused")
            return
        }
        DispatchQueue.global(qos: .utility).async {
            let deadline = DispatchTime.now() + .seconds(720)
            let data = try? JSONSerialization.data(withJSONObject: ["pid": Int(getpid()), "armed": 1])
            try? data?.write(to: self.root.appendingPathComponent("armed.json"), options: .withoutOverwriting)
            while self.live && DispatchTime.now() < deadline {
                let claim = ideck_air_claim()
                if claim == 1 {
                    DispatchQueue.main.async { self.holdInput() }
                    return
                }
                if claim < 0 { break }
                Thread.sleep(forTimeInterval: 0.15)
            }
            self.finish("play_wait_expired")
        }
    }

    @MainActor
    private func holdInput() {
        guard live, ideck_air_live() == 1, IDECKLabSteamInputAdmissionForViewer(viewer) == .ready else {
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
        guard live, ideck_air_live() == 1, jit_check_debugged(), StikJITHelper.ready, !StikJITHelper.poolTaken,
              wine_process_is_running() == 0, wineserver_is_running() == 0,
              ideck_lab_wine_initial_snapshot(&state) == 0, state.generation == 0,
              let pool = StikJITHelper.allocatePool() else {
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
        guard wineserver_is_ready() != 0, wineserver_is_running() != 0, live, ideck_air_live() == 1,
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
        let dataPath = root.appendingPathComponent("library/steamapps/common/Owned fixture/data").path
        var exchange: Int32 = 0
        while DispatchTime.now() < deadline {
            if exchange == 0 { exchange = ideck_air_exchange(dataPath) }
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
                    state.body_exit_code == 0 && published && exchange == 1 && ideck_air_live() == 1 ? "owned_x64_callback_verified" : "windows_path_check_failed"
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
            let queryPhase = ideck_air_finish()
            let resumed = self.holdsInput && safeToResume && self.live &&
                IDECKLabResumeSteamInput(self.viewer, self.token)
            var receipt: [String: Any] = [
                "scope": "owned_x64_players", "query_phase": queryPhase, "sequence": 1, "schema": 1, "pid": getpid(),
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
