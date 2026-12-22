// SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception

import CryptoKit
import Foundation
import UIKit

@_cdecl("ideck_lab_offer_owned_title_path")
func ideckLabOfferOwnedTitlePath(_ viewer: UnsafeRawPointer) {
    let controller = Unmanaged<UIViewController>.fromOpaque(viewer).takeUnretainedValue()
    MainActor.assumeIsolated { LabOwnedTitlePath.offer(in: controller) }
}

/// Query the guest Linux client interfaces from the owned x64 caller during the single original Play.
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
    private let fixtureHash = "56ae482113f53f74df41ad9fc04272ffa14247b7806afd2813e4dea7f0c2c9d0"
    private let clientHash = "e6d14fbe42db9ff1a19e5e2659afee5da12315a53d2d82de25cee998c3d2dc6c"
    @MainActor private var awaitingJIT = false
    @MainActor private var holdsInput = false

    private var library: URL {
        root.deletingLastPathComponent().deletingLastPathComponent()
            .appendingPathComponent("LinuxSteamRootFS/MadeiraPrefix/drive_c/SteamLibrary/steamapps")
    }
    private var prefix: URL { library.appendingPathComponent("compatdata/2949320/pfx") }
    private var title: URL { library.appendingPathComponent("common/Ratatan") }
    private var binding: Int32 = -1
    private func exactTitle() -> Bool {
        do {
            let client = try fileHash(title.appendingPathComponent("game_Data/Plugins/x86_64/steam_api64.dll"))
            let exe = try fileHash(title.appendingPathComponent("game.exe"))
            return client == "e6d9bafb9a41e42fba7b21553db49f8719027af3f0deb23ff86cfc44d60e776d" &&
                exe == "2cbd29c05180cb9ce866cfa2e98d0852f698e9dc72ed34f30a99be572d2386b4"
        } catch { return false }
    }
    private var exchangeFolder: URL {
        prefix.appendingPathComponent("drive_c/iDeckLab").appendingPathComponent(tokenString)
    }
    private var workDirectory: String { #"C:\iDeckLab\"# + tokenString }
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
        button.setTitle("Arm Wine client check", for: .normal)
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
                  let client = Bundle.main.url(forResource: "lsteamclient", withExtension: "dll"),
                  try fileHash(client) == clientHash,
                  root.deletingLastPathComponent().resolvingSymlinksInPath().path ==
                    root.deletingLastPathComponent().path else { throw POSIXError(.EPERM) }
            try FileManager.default.createDirectory(at: root, withIntermediateDirectories: false,
                                                    attributes: [.posixPermissions: 0o700])
            // No writes to the prefix before Play and SDK admission.
            let prior = prefix.appendingPathComponent("drive_c/iDeckLab/client175.exe")
            let status: Int32 = try fileHash(prior) == "8aa34cb41117cb802047784d4ef97478ef10f3b48eaa2fde148dd99e25e03efd" ? 0 : -1
            let receipt: [String: Any] = [
                "schema": 1, "build": Bundle.main.object(forInfoDictionaryKey: "CFBundleVersion") as? String ?? "",
                "pid": getpid(), "token": tokenString, "wave": wave, "status": status,
                "stage": 1, "prior_fixture_matched": status == 0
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
        let alert = UIAlertController(title: "Ratatan Steamworks check",
            message: "Enable JIT, then press Play once on Ratatan. Check the Wine client DLL and the original Windows SDK in this Steam session. This test stops before gameplay.",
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
        guard exactTitle(), ideck_title_storage_active() == 1, live, ideck_air_live() == 1 else {
            finish("title_or_storage_unconfirmed")
            return
        }
        guard let source = Bundle.main.url(forResource: "owned-title-path", withExtension: "exe"),
              (try? fileHash(source)) == fixtureHash else { finish("fixture_mismatch"); return }
        binding = ideck_title_client_reopen(prefix.path,source.path,tokenString)
        guard binding == 0, ideck_title_client_ready(prefix.path) == 1,
              (try? fileHash(exchangeFolder.appendingPathComponent("client.exe"))) == fixtureHash else {
            finish("prefix_binding_refused", status: binding)
            return
        }
        // The prefix lock and fresh per-Play directory already exist. Keep
        // the DLL beside the probe, outside the game and all Steam directories.
        do {
            guard live, ideck_air_live() == 1, ideck_title_storage_active() == 1,
                  let client = Bundle.main.url(forResource: "lsteamclient", withExtension: "dll"),
                  try fileHash(client) == clientHash else { throw POSIXError(.EPERM) }
            let target = exchangeFolder.appendingPathComponent("lsteamclient.dll")
            let bytes = try Data(contentsOf: client, options: .mappedIfSafe)
            guard bytes.count == 2039296 else { throw POSIXError(.EINVAL) }
            try bytes.write(to: target, options: .withoutOverwriting)
            guard try fileHash(target) == clientHash,
                  ideck_title_client_ready(prefix.path) == 1 else { throw POSIXError(.ESTALE) }
        } catch {
            finish("client_module_unconfirmed")
            return
        }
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
              setenv("MADEIRA_EXE", workDirectory + #"\client.exe"#, 1) == 0,
              setenv("MADEIRA_WORKDIR", workDirectory, 1) == 0,
              setenv("MADEIRA_STEAM_APPID","2949320",1) == 0,
              setenv("MADEIRA_STEAM_APPPATH", #"C:\SteamLibrary\steamapps\common\Ratatan"#,1) == 0,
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
              ideck_title_client_ready(prefix.path) == 1, exactTitle(),
              ideck_wine_round_prepare(exchangeFolder.path, tokenString) == 1,
              ideck_lab_wine_process_start_for_report(prefix.path, Self.sequence, tokenString) == 0 else {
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
                let result = !joined ? "runtime_join_unverified" :
                    ideck_wine_round_counter(0) == 7 && ideck_wine_round_counter(1) == 8 && ideck_wine_round_counter(2) == 0 && state.body_exit_code == 0 && ideck_air_live() == 1 ?
                    "owned_client_table_received" : "owned_client_table_incomplete"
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
                "scope": "owned_client_table", "prefix_bind": self.binding,
                "guest_write_refusals": ideck_title_storage_refusals(), "query_phase": queryPhase, "sequence": 1, "schema": 1, "pid": getpid(),
                "build": Bundle.main.object(forInfoDictionaryKey: "CFBundleVersion") as? String ?? "",
                "result": result, "token": self.tokenString, "wave_before": self.wave,
                "wave_after": Self.liveWave(), "input_resumed": resumed, "gameplay_qualified": false
            ]
            receipt["native_rounds"] = ideck_wine_round_counter(0)
            receipt["native_calls"] = ideck_wine_round_counter(1)
            receipt["native_denied"] = ideck_wine_round_counter(2)
            receipt["status"] = status
            do {
                try JSONSerialization.data(withJSONObject: receipt, options: [.sortedKeys])
                    .write(to: self.root.appendingPathComponent("readback.json"), options: [.withoutOverwriting])
            } catch { NSLog("IDECK_OWNED_TITLE_PATH_V1 receipt_refused") }
        }
    }
}
