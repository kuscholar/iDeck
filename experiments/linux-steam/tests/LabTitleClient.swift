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
    private let fixtureHash = "01d3738f04339f3144698bafebac96061649e431dc1f1dac647cd3e99048585c"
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
    // A separate opt-in to measuring the actual game. The test launcher
    // and its DLLs stay outside the title's working directory.
    private static let titleFlag = "linux-steam-original-ratatan"
    private static var original: Bool {
        #if IDECK_LAB_ORIGINAL_TITLE
        return ProcessInfo.processInfo.arguments.contains(titleFlag)
        #else
        return false
        #endif
    }
    // Unity 6000.3 diagnostic. Never accept an argument string from the guest.
    private static var allocatorControl: Bool {
        ProcessInfo.processInfo.arguments.contains("linux-steam-ratatan-systemallocator")
    }

    private func configureTitleAllocator() -> Bool {
        guard getenv("MADEIRA_ARGS") == nil else { return false }
        guard Self.allocatorControl else { return true }
        guard Self.original, live, ideck_air_live() == 1,
              (try? fileHash(title.appendingPathComponent("UnityPlayer.dll"))) ==
                "3b2f029955ee8fe5db452ef46ac61284a1fd805f9406cb9346f6ddccdc90a324",
              live, ideck_air_live() == 1,
              setenv("MADEIRA_ARGS", "-systemallocator", 0) == 0 else { return false }
        return getenv("MADEIRA_ARGS").map({ String(cString: $0) }) == "-systemallocator"
    }

    private static let gameFolder = #"C:\SteamLibrary\steamapps\common\Ratatan"#
    private static let gamePath = gameFolder + #"\game.exe"#
    @MainActor private var surface: MetalBackedView?
    @MainActor private var firstPresent: UInt64 = 0

    @MainActor private func attachGame() -> Bool {
        guard live, holdsInput, ideck_air_live() == 1, surface == nil,
              let window = viewer.view.window, window.rootViewController === viewer,
              viewer.presentedViewController == nil, window.isKeyWindow,
              window.windowScene?.activationState == .foregroundActive,
              MetalHostView.shared.superview == nil, MetalHostView.shared.metalLayer.device != nil
        else { return false }
        GuestDisplay.configureSessionDefault(view: window.bounds.size, knob: "1280x720")
        firstPresent = madeira_get_present_count()
        MetalBackedView.presentCountAtLaunch = firstPresent
        let input = MetalBackedView(frame: window.bounds)
        input.autoresizingMask = [.flexibleWidth, .flexibleHeight]
        input.backgroundColor = .black
        surface = input
        window.addSubview(input)
        input.layoutIfNeeded()
        MetalHostView.shared.isHidden = false
        return input.window === window && MetalHostView.shared.window === window &&
            MetalBackedView.keyboardTarget === input
    }

    @MainActor private func detachGame() -> Bool {
        guard let input = surface else { return true }
        guard let window = input.window, viewer.view.window === window,
              window.rootViewController === viewer, MetalHostView.shared.window === window,
              MetalBackedView.keyboardTarget === input else { return false }
        input.resignFirstResponder()
        MetalHostView.shared.isHidden = true
        MetalHostView.shared.removeFromSuperview()
        input.removeFromSuperview()
        surface = nil
        return input.window == nil && MetalHostView.shared.window == nil
    }

    #if IDECK_LAB_POOL_ADMISSION && IDECK_LAB_ORIGINAL_TITLE
    // Only the Lab's original-title route uses this before prefix staging.
    // Reuse Madeira's fixed, non-overwriting claim if image load missed it.
    // The process owns a successful reservation until the normal Wine handoff.
    private enum WindowStatus: String {
        case held, unavailable, inconsistent, occupied, protectionFailed, releaseFailed, reserved
    }

    @MainActor
    private static func prepareExecutableWindow() -> WindowStatus {
        let base: vm_address_t = 0x140000000
        let size: vm_size_t = 0x8000000
        guard !StikJITHelper.poolTaken,
              (ProcessInfo.processInfo.environment["MADEIRA_NO_EXE_WINDOW"] ?? "0") == "0"
        else { return .unavailable }
        if madeira_early_window_base == base && madeira_early_window_size == size {
            return .held
        }
        guard madeira_early_window_base == 0 && madeira_early_window_size == 0 else {
            return .inconsistent
        }
        var address = base
        let status = vm_allocate(mach_task_self_, &address, size, 0 /* VM_FLAGS_FIXED */)
        guard status == KERN_SUCCESS else { return .occupied }
        guard address == base,
              vm_protect(mach_task_self_, address, size, 0, VM_PROT_NONE) == KERN_SUCCESS else {
            // Only the allocation returned by our successful call belongs to us.
            return vm_deallocate(mach_task_self_, address, size) == KERN_SUCCESS
                ? .protectionFailed : .releaseFailed
        }
        madeira_early_window_base = base
        madeira_early_window_size = size
        return .reserved
    }
    #endif

    private var tokenString: String { token.uuidString.lowercased() }

    @MainActor
    static func offer(in viewer: UIViewController) {
        let args = ProcessInfo.processInfo.arguments
        guard Bundle.main.bundleIdentifier == "com.kuschqin.ideck.freshtest", !offered,
              args.filter({ $0 == flag }).count == 1,
              args.filter({ $0 == "linux-steam-retained-frontend" }).count == 1,
              SigningStatus.current.debuggable else { return }
        if args.contains(titleFlag) {
            guard original, args.filter({ $0 == titleFlag }).count == 1,
                  !args.contains("linux-steam-ratatan-update-only") else { return }
        }
        offered = true

        // The operator verifies the real interactive Library before using
        // this diagnostic control. The updater alone can present RFB frames.
        let button = UIButton(configuration: .borderedProminent())
        button.setTitle(original ? "Prepare Ratatan" : "Arm Wine client check", for: .normal)
        button.translatesAutoresizingMaskIntoConstraints = false
        button.addAction(UIAction { [weak viewer, weak button] _ in
            guard let viewer, let button, !attempted,
                  viewer.view.window?.rootViewController === viewer,
                  viewer.presentedViewController == nil else { return }
            let wave = liveWave()
            guard canPrepare(wave), IDECKLabSteamInputAdmissionForViewer(viewer) == .ready,
                  let support = FileManager.default.urls(for: .applicationSupportDirectory,
                                                         in: .userDomainMask).first else {
                NSLog("IDECK_OWNED_TITLE_PATH_V1 operator_admission_not_ready")
                return
            }
            #if IDECK_LAB_POOL_ADMISSION && IDECK_LAB_ORIGINAL_TITLE
            if original {
                let state = prepareExecutableWindow()
                LogStore.shared.log("Ratatan executable window before prefix \(state.rawValue)", level: .info)
                guard state == .held || state == .reserved else {
                    let notice = UIAlertController(title: "Ratatan could not start",
                        message: "iDeck could not reserve the game’s memory range. Steam is still available. No launch was submitted.",
                        preferredStyle: .alert)
                    notice.addAction(UIAlertAction(title: "OK", style: .default))
                    viewer.present(notice, animated: true)
                    return
                }
            }
            #endif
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

    // An update can occupy an entire wave. The ordinal alone cannot
    // distinguish it from the interactive client. This check only permits
    // preparation. The first subscribed Play still has to bind the runtime.
    private static func canPrepare(_ wave: UInt32) -> Bool {
        guard original else { return wave == 2 }
        #if IDECK_LAB_ORIGINAL_TITLE
        var prior = ideck_game_file_observation()
        guard ideck_game_file_policy_observation(&prior) == 0 else { return false }
        return freshPlayWindow(wave, current: liveWave(), submitted: prior.submitted,
                               completed: prior.completed_sequence, pending: prior.pending_shared_sequence,
                               sdk: prior.sdk_sequence)
        #else
        return false
        #endif
    }

    private static func freshPlayWindow(_ wave: UInt32, current: UInt32, submitted: UInt64,
                                        completed: UInt64, pending: UInt64, sdk: UInt64) -> Bool {
        (1...3).contains(wave) && current == wave &&
            submitted == 0 && completed == 0 && pending == 0 && sdk == 0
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
        let alert = UIAlertController(title: Self.original ? "Prepare Ratatan" : "Ratatan Steamworks check",
            message: Self.original ? "Enable JIT, then select Play once in Steam. The Lab will try the installed game in this app." : "Enable JIT, then press Play once on Ratatan. Check whether the original Windows SDK connects to the current Linux Steam session. This test stops before gameplay.",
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
        guard live, Self.canPrepare(wave), jit_check_debugged(), StikJITHelper.ready,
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
            if Self.original && !self.attachGame() {
                self.finish("title_surface_unavailable")
                return
            }
            DispatchQueue.global(qos: .userInitiated).async { self.launch() }
        }
        if !accepted { finish("linux_input_hold_refused") }
    }

    #if IDECK_LAB_POOL_ADMISSION
    // Build 224 needed 195.65625 MiB just to reach the IL2CPP copy.
    // Use the smallest explicit game pool from the main launch policy.
    private static func poolRequest(original: Bool) -> Int {
        (original ? 256 : 128) * 1024 * 1024
    }

    private static func poolFits(original: Bool, request: Int, largest: UInt, held: Bool) -> Bool {
        held && request == poolRequest(original: original) && largest >= UInt(request)
    }

    // This is a rejection filter only. Allocation and all existing checks
    // still belong to Madeira. "largest" excludes gaps below 64 MiB.
    private func admitPool(_ request: Int, _ largest: UInt, _ early: UInt, _ held: Bool) -> Bool {
        guard live, ideck_air_live() == 1, ideck_title_storage_active() == 1 else { return false }
        let fits = Self.poolFits(original: Self.original, request: request, largest: largest, held: held)
        var spare: Int32 = -1
        #if IDECK_LAB_TITLE_SPAN
        if Self.original && fits { spare = ideck_title_release_spare() }
        #endif
        let sample: [String: Any] = [
            "spare_release": spare,
            "schema": 1, "token": tokenString, "pid": getpid(), "wave": wave,
            "build": Bundle.main.object(forInfoDictionaryKey: "CFBundleVersion") as? String ?? "",
            "request": request, "largest_eligible": largest, "early": early,
            "window_held": held, "fits": fits, "gameplay_qualified": false
        ]
        do {
            try JSONSerialization.data(withJSONObject: sample, options: [.sortedKeys])
                .write(to: root.appendingPathComponent("pool-check.json"), options: [.withoutOverwriting])
        } catch { return false }
        return fits && (spare == -1 || spare == 0) && live && ideck_air_live() == 1 && ideck_title_storage_active() == 1
    }
    #endif

    private func allocateLabPool() -> (rx: UnsafeMutableRawPointer, rw: UnsafeMutableRawPointer, size: Int)? {
        #if IDECK_LAB_POOL_ADMISSION
        let request = Self.poolRequest(original: Self.original)
        guard let pool = StikJITHelper.allocatePool(poolSize: request, labCheck: admitPool),
              pool.size == request else { return nil }
        return pool
        #else
        return StikJITHelper.allocatePool()
        #endif
    }

    #if IDECK_LAB_STEAM_CLIENT64_PATH
    // Keep only numeric outcomes, never source paths or error descriptions.
    private var moduleStep = 0
    private var moduleError = 0
    private var cloneResults: [Int32] = []

    // Read the pinned length in small pieces. A native read error, an
    // unexpected length and a changed digest are all terminal for this Play.
    private static func verifyModule(_ path: String, under parent: Int32,
                                     size: Int, pin: String, copy: FileHandle? = nil,
                                     progress: (Int) -> Void = { _ in }) throws {
        progress(0)
        let fd = openat(parent, path, O_RDONLY | O_CLOEXEC | O_NONBLOCK | O_NOFOLLOW_ANY)
        guard fd >= 0 else { throw POSIXError(POSIXErrorCode(rawValue: errno) ?? .EIO) }
        defer { close(fd) }
        progress(1)
        var st = stat()
        guard fstat(fd, &st) == 0 else { throw POSIXError(POSIXErrorCode(rawValue: errno) ?? .EIO) }
        guard st.st_mode & S_IFMT == S_IFREG, st.st_size == size, size > 0 else {
            throw POSIXError(.ESTALE)
        }
        progress(2)
        var hash = SHA256()
        var buffer = [UInt8](repeating: 0, count: 64 * 1024)
        var remaining = size
        while true {
            let n = buffer.withUnsafeMutableBytes {
                Darwin.read(fd, $0.baseAddress!, min($0.count, remaining + 1))
            }
            if n < 0 {
                if errno == EINTR { continue }
                throw POSIXError(POSIXErrorCode(rawValue: errno) ?? .EIO)
            }
            guard n <= remaining else { throw POSIXError(.ESTALE) }
            if n == 0 { break }
            buffer.withUnsafeBytes { hash.update(bufferPointer: UnsafeRawBufferPointer(rebasing: $0[..<n])) }
            if let copy { try copy.write(contentsOf: Data(buffer.prefix(n))) }
            remaining -= n
        }
        progress(3)
        guard remaining == 0, hash.finalize().map({ String(format: "%02x", $0) }).joined() == pin
        else { throw POSIXError(.ESTALE) }
    }

    // Anchor traversal at the app-owned support directory. The system may
    // expose the container through an alias. Reject links in every relative
    // directory and in both leaf names, even when a path changes mid-copy.
    private static func moduleParent(_ url: URL, under support: URL) throws -> Int32 {
        let directory = O_RDONLY | O_DIRECTORY | O_CLOEXEC | O_NOFOLLOW
        let base = open(support.path, directory)
        guard base >= 0 else { throw POSIXError(POSIXErrorCode(rawValue: errno) ?? .EIO) }
        defer { close(base) }
        let prefix = support.pathComponents
        let parts = url.pathComponents
        guard parts.starts(with: prefix), parts.count > prefix.count,
              parts.dropFirst(prefix.count).allSatisfy({
                  !$0.isEmpty && $0 != "." && $0 != ".." && !$0.contains("/") && !$0.utf8.contains(0)
              }) else { throw POSIXError(.EINVAL) }
        var current = dup(base)
        guard current >= 0 else { throw POSIXError(.EIO) }
        for part in parts.dropFirst(prefix.count).dropLast() {
            let next = openat(current, part, directory)
            let code = errno
            close(current)
            guard next >= 0 else { throw POSIXError(POSIXErrorCode(rawValue: code) ?? .EIO) }
            current = next
        }
        return current
    }

    private static func verifyStagedModule(_ url: URL, under support: URL,
                                           size: Int, pin: String,
                                           progress: (Int) -> Void = { _ in }) throws {
        let parent = try moduleParent(url, under: support)
        defer { close(parent) }
        try verifyModule(url.lastPathComponent, under: parent, size: size, pin: pin, progress: progress)
    }

    private static func publishModule(from source: URL, to target: URL, under support: URL,
                                      size: Int, pin: String, report: (Int32) -> Void = { _ in }) throws {
        let src = try moduleParent(source, under: support)
        defer { close(src) }
        let dst = try moduleParent(target, under: support)
        defer { close(dst) }
        let input = source.lastPathComponent
        let output = target.lastPathComponent
        var st = stat()
        guard fstatat(src, input, &st, AT_SYMLINK_NOFOLLOW) == 0,
              st.st_mode & S_IFMT == S_IFREG, st.st_size == size,
              source.resolvingSymlinksInPath().path == source.path,
              target.deletingLastPathComponent().resolvingSymlinksInPath().path ==
                target.deletingLastPathComponent().path else { throw POSIXError(.ESTALE) }
        let flags = UInt32(CLONE_NOFOLLOW_ANY | CLONE_NOOWNERCOPY)
        if clonefileat(src, input, dst, output, flags) != 0 {
            let code = errno
            report(code)
            guard [EXDEV, ENOTSUP, ENOSYS, EINVAL, EPERM].contains(code) else {
                throw POSIXError(POSIXErrorCode(rawValue: code) ?? .EIO)
            }
            try verifyModule(input, under: src, size: size, pin: pin)
            let fd = openat(dst, output, O_WRONLY | O_CREAT | O_EXCL | O_CLOEXEC | O_NOFOLLOW, 0o600)
            guard fd >= 0 else { throw POSIXError(POSIXErrorCode(rawValue: errno) ?? .EIO) }
            let file = FileHandle(fileDescriptor: fd, closeOnDealloc: true)
            try verifyModule(input, under: src, size: size, pin: pin, copy: file)
            try file.close()
        } else {
            report(0)
        }
        var published = stat()
        guard fstatat(dst, output, &published, AT_SYMLINK_NOFOLLOW) == 0,
              published.st_mode & S_IFMT == S_IFREG,
              published.st_nlink == 1, published.st_size == size,
              published.st_dev != st.st_dev || published.st_ino != st.st_ino,
              target.resolvingSymlinksInPath().path == target.path else {
            throw POSIXError(.ESTALE)
        }
        try verifyModule(output, under: dst, size: size, pin: pin)
    }

    // The Air client stays authoritative. The two direct imports come
    // from the same pinned Valve package and live outside the signed app.
    private func stageClient64() throws {
        let support = root.deletingLastPathComponent().deletingLastPathComponent()
        let steam = support.appendingPathComponent("LinuxSteamRootFS/data/Steam")
        let dependencies = support.appendingPathComponent("LabClientSupport-1792618285")
        let modules = [
            (steam, "steamclient64.dll", 26_547_864,
             "253e0a11a4415b38c78a42f7bdd6ecc426455f06c1ba6453a48090df3142dbbc"),
            (dependencies, "tier0_s64.dll", 887_960,
             "8559e6bd32eb3fddd95079633272866deb292211ec4f7e69aeb0ec48fdafef72"),
            (dependencies, "vstdlib_s64.dll", 487_576,
             "f63f348bb18460b3046db5293a0646af593fc9a21e6a2b1743e7e5074722b564")
        ]
        func requireOwner() throws {
            guard live, ideck_air_live() == 1, ideck_title_client_ready(prefix.path) == 1,
                  exchangeFolder.resolvingSymlinksInPath().path == exchangeFolder.path
            else { throw POSIXError(.ESTALE) }
        }
        // Validate all inputs before publishing any of them. A write race
        // fails this exclusive attempt and never overwrites a prior file.
        var copies: [(URL, URL, Int, String)] = []
        for (index, module) in modules.enumerated() {
            let (folder, name, size, pin) = module
            moduleStep = 10 + index
            try requireOwner()
            let source = folder.appendingPathComponent(name)
            let target = exchangeFolder.appendingPathComponent(name)
            guard source.resolvingSymlinksInPath().path == source.path,
                  !FileManager.default.fileExists(atPath: target.path),
                  try source.resourceValues(forKeys: [.isRegularFileKey]).isRegularFile == true,
                  try source.resourceValues(forKeys: [.fileSizeKey]).fileSize == size
            else { throw POSIXError(.ESTALE) }
            try Self.verifyStagedModule(source, under: support, size: size, pin: pin) { step in
                self.moduleStep = 100 + 10 * index + step
            }
            copies.append((source, target, size, pin))
        }
        for (index, copy) in copies.reversed().enumerated() {
            let (source, target, size, pin) = copy
            moduleStep = 20 + index
            try requireOwner()
            moduleStep = 30 + index
            try Self.publishModule(from: source, to: target, under: support, size: size, pin: pin) { code in
                self.cloneResults.append(code)
            }
            moduleStep = 40 + index
            guard target.resolvingSymlinksInPath().path == target.path else { throw POSIXError(.ESTALE) }
            try Self.verifyStagedModule(target, under: support, size: size, pin: pin)
        }
        moduleStep = 50
        try requireOwner()
        moduleStep = 60
    }
    #endif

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
        #if IDECK_LAB_STEAM_CLIENT64_PATH
        do { try stageClient64() }
        catch {
            moduleError = (error as NSError).code
            finish("steam_compat_module_unconfirmed")
            return
        }
        #endif
        guard live, ideck_air_live() == 1, jit_check_debugged(), StikJITHelper.ready, !StikJITHelper.poolTaken,
              wine_process_is_running() == 0, wineserver_is_running() == 0,
              ideck_lab_wine_initial_snapshot(&state) == 0, state.generation == 0,
              let pool = allocateLabPool() else {
            finish("runtime_preflight_refused")
            return
        }
        let program = Self.original ? Self.gamePath : workDirectory + #"\client.exe"#
        let cwd = Self.original ? Self.gameFolder : workDirectory
        guard !Self.original || (getenv("MADEIRA_STEAM_UI_SESSION") == nil &&
                                 getenv("MADEIRA_DOCK_SESSION") == nil) else {
            finish("competing_session")
            return
        }
        guard setenv("WINE_IOS_JIT_RX", String(format: "%lx", Int(bitPattern: pool.rx)), 1) == 0,
              setenv("WINE_IOS_JIT_RW", String(format: "%lx", Int(bitPattern: pool.rw)), 1) == 0,
              setenv("WINE_IOS_JIT_SIZE", String(format: "%lx", pool.size), 1) == 0,
              export("WINE_IOS_JIT_HOLE", StikJITHelper.poolHole),
              export("WINE_IOS_JIT_HOLE2", StikJITHelper.poolHole2),
              export("WINE_IOS_JIT_TAIL_REGION", StikJITHelper.poolLow.map { ($0.rx, $0.size) }),
              setenv("MADEIRA_EXE", program, 1) == 0,
              setenv("MADEIRA_WORKDIR", cwd, 1) == 0,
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
        #if IDECK_LAB_TITLE_SPAN
        if Self.original {
            guard live, ideck_air_live() == 1, ideck_title_client_ready(prefix.path) == 1,
                  wineserver_is_ready() != 0, wineserver_is_running() != 0 else {
                stopUnusedServer()
                return
            }
            #if IDECK_LAB_LOADER_GAP
            var loaderBytes: UInt64 = 0
            var armedBytes: UInt64 = 0
            let code = ideck_title_span_arm_loader(&loaderBytes, &armedBytes)
            let info: [String: Any] = ["pid": getpid(), "wave": wave, "attempt": tokenString,
                "code": code, "released": 0, "loader_bytes": loaderBytes, "armed_bytes": armedBytes]
            #else
            let code = ideck_title_span_arm()
            let info: [String: Any] = ["pid": getpid(), "wave": wave, "attempt": tokenString,
                "code": code, "released": 0, "armed_bytes": code == 0 ? 1280 * 1024 * 1024 : 0]
            #endif
            do {
                try JSONSerialization.data(withJSONObject: info, options: [.sortedKeys])
                    .write(to: root.appendingPathComponent("span.json"), options: [.withoutOverwriting])
            } catch {
                stopUnusedServer()
                return
            }
            guard code == 0 else { stopUnusedServer(); return }
        }
        #endif
        guard getenv("MADEIRA_EXE").map({ String(cString: $0) }) == program,
              getenv("MADEIRA_WORKDIR").map({ String(cString: $0) }) == cwd,
              getenv("MADEIRA_ARGS") == nil, getenv("MADEIRA_DESKTOP") == nil,
              wineserver_is_ready() != 0, wineserver_is_running() != 0, live, ideck_air_live() == 1,
              ideck_title_client_ready(prefix.path) == 1, exactTitle(),
              ideck_wine_round_prepare(exchangeFolder.path, tokenString) == 1,
              configureTitleAllocator(), live, ideck_air_live() == 1 else {
            stopUnusedServer()
            return
        }
        #if IDECK_LAB_TITLE_SPAN
        let gap = Self.original ? ideck_title_span_gap() : -1
        #else
        let gap: Int64 = -1
        #endif
        guard live, ideck_air_live() == 1,
              ideck_lab_wine_process_start_for_report(prefix.path, Self.sequence, tokenString) == 0 else {
            stopUnusedServer()
            return
        }
        if Self.original { recordTitleStart(gap: gap) }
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

    private func recordTitleStart(gap: Int64) {
        // This records a successful thread submission only. A renderer,
        // input, normal exit and a live Steam return each need evidence.
        let info: [String: Any] = [
            "schema": 1, "pid": getpid(), "attempt": tokenString, "wave": wave,
            "sequence": Self.sequence, "appid": 2949320, "program": "game.exe",
            "released_span_gap": gap, "allocator_control": Self.allocatorControl, "prefix_bind": binding, "wine_submitted": true, "gameplay_qualified": false
        ]
        do {
            try JSONSerialization.data(withJSONObject: info, options: [.sortedKeys])
                .write(to: root.appendingPathComponent("title-submit.json"), options: [.withoutOverwriting])
        } catch { NSLog("IDECK_RATATAN_V1 receipt_refused") }
    }

    // Joining the initial pthread does not establish that Wine reported
    // its exit code. A worker can terminate it before either report path.
    private static func reportedExit(_ source: UInt32, code: UInt32) -> Int32? {
        guard source == IDECK_WINE_BODY_LONGJMP.rawValue ||
              (source == IDECK_WINE_BODY_NORMAL_RETURN.rawValue && code == 0) else { return nil }
        return Int32(bitPattern: code)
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
                let bound = state.generation == 1 && state.report.capture_sequence == Self.sequence &&
                    owner == tokenString
                let status = bound ? Self.reportedExit(state.body_result_source, code: state.body_exit_code) : nil
                let evidence: [String: Any] = [
                    "bound": bound, "created": state.initial_created, "joined": state.initial_joined,
                    "create_error": state.create_error, "observer_error": state.observer_error,
                    "body_source": state.body_result_source, "body_reported": status != nil,
                    "server_join": state.server_join_state, "server_error": state.server_join_error,
                    "server_outcome": state.server_main_outcome
                ]
                let joined = bound && state.initial_created == 1 && state.initial_joined == 1 &&
                    state.create_error == 0 && state.observer_error == 0 &&
                    state.body_result_source == IDECK_WINE_BODY_LONGJMP.rawValue &&
                    state.server_join_state == IDECK_WINE_SERVER_JOINED.rawValue && state.server_join_error == 0 &&
                    state.server_main_outcome == IDECK_WINE_SERVER_MAIN_RETURNED_ZERO.rawValue
                if Self.original {
                    let stillOwned = live && ideck_air_live() == 1 &&
                        ideck_title_client_ready(prefix.path) == 1 && ideck_wine_round_counter(2) == 0
                    let label = !joined ? "title_join_unverified" : !stillOwned ? "title_owner_lost" :
                        state.body_exit_code == 0 ? "title_joined_zero" : "title_joined_error"
                    var titleEvidence = evidence
                    #if IDECK_LAB_TITLE_SPAN
                    if joined && stillOwned {
                        // Wine may have failed before its first large reserve.
                        // Return only a still-armed, validated Lab placeholder.
                        titleEvidence["unused_span_release"] = ideck_title_span_after_join()
                    }
                    #endif
                    finish(label, status: status, safeToResume: joined && stillOwned, joinEvidence: titleEvidence)
                    return
                }
                var discovery: [String: Any]?
                if joined, state.body_exit_code == 0, live, ideck_air_live() == 1,
                   ideck_title_client_ready(prefix.path) == 1, ideck_wine_round_counter(2) == 0 {
                    var words = [UInt32](repeating: 0, count: 22)
                    let observed = words.withUnsafeMutableBufferPointer {
                        ideck_wine_sdk_first(tokenString, $0.baseAddress, UInt32($0.count))
                    }
                    if observed == 1 {
                        let digest = words.withUnsafeBytes { SHA256.hash(data: Data($0.prefix(84))) }
                        discovery = ["version": 5, "init_calls": words[21],
                                     "stage": words[2], "status": words[3],
                                     "sha256": digest.map { String(format: "%02x", $0) }.joined()]
                    }
                }
                let result = !joined ? "runtime_join_unverified" :
                    discovery == nil ? "sdk_first_incomplete" : "sdk_first_sample"
                finish(result, status: status, safeToResume: joined, discovery: discovery, joinEvidence: evidence)
                return
            }
            if state.phase != IDECK_WINE_INITIAL_ACTIVE.rawValue { break }
            Thread.sleep(forTimeInterval: 0.05)
        }
        finish("wine_terminal_unconfirmed", safeToResume: false)
    }

    @MainActor private var finished = false

    private func finish(_ result: String, status: Int32? = nil, safeToResume: Bool = true,
                        discovery: [String: Any]? = nil, joinEvidence: [String: Any]? = nil) {
        DispatchQueue.main.async {
            guard !self.finished else { return }
            self.finished = true
            let queryPhase = ideck_air_finish()
            let attached = self.surface != nil
            let presents = attached ? madeira_get_present_count() : 0
            let complete: @MainActor (Bool, Int32?) -> Void = { permitted, retirement in
                let resumed = permitted && self.holdsInput && safeToResume && self.live && self.detachGame() &&
                    IDECKLabResumeSteamInput(self.viewer, self.token)
                var receipt: [String: Any] = [
                    "scope": Self.original ? "original_ratatan" : "owned_sdk_first", "pipe_protocol": "apps_session_v1", "prefix_bind": self.binding,
                    "guest_write_refusals": ideck_title_storage_refusals(), "query_phase": queryPhase, "sequence": 1, "schema": 1, "pid": getpid(),
                    "build": Bundle.main.object(forInfoDictionaryKey: "CFBundleVersion") as? String ?? "",
                    "result": result, "token": self.tokenString, "wave_before": self.wave,
                    "wave_after": Self.liveWave(), "input_resumed": resumed, "gameplay_qualified": false
                ]
                if Self.original {
                    receipt["title_surface"] = attached
                    receipt["present_delta"] = attached && presents >= self.firstPresent ? presents - self.firstPresent : 0
                }
                #if IDECK_LAB_STEAM_CLIENT64_PATH
                receipt["module_step"] = self.moduleStep
                receipt["module_error"] = self.moduleError
                receipt["clone_results"] = self.cloneResults
                #endif
                receipt["last_method"] = ideck_wine_round_counter(0)
                receipt["native_calls"] = ideck_wine_round_counter(1)
                receipt["native_denied"] = ideck_wine_round_counter(2)
                #if IDECK_LAB_TITLE_SPAN
                if Self.original { receipt["terminal_span_gap"] = ideck_title_span_gap() }
                #endif
                if let retirement { receipt["play_retirement"] = retirement }
                if let status { receipt["status"] = status }
                if let joinEvidence { receipt["wine_join"] = joinEvidence }
                if let discovery {
                    receipt["sdk_discovery"] = discovery
                }
                do {
                    try JSONSerialization.data(withJSONObject: receipt, options: [.sortedKeys])
                        .write(to: self.root.appendingPathComponent("readback.json"), options: [.withoutOverwriting])
                } catch { NSLog("IDECK_OWNED_TITLE_PATH_V1 receipt_refused") }
            }
            #if IDECK_LAB_PLAY_RETIREMENT
            if self.holdsInput && safeToResume && self.live {
                self.waitForRelease(deadline: .now() + .seconds(5), remaining: 100, complete: complete)
            } else {
                complete(false, nil)
            }
            #else
            complete(true, nil)
            #endif
        }
    }

#if IDECK_LAB_PLAY_RETIREMENT
    // A closed descriptor alone cannot identify a clean SDK shutdown.
    // An aborted query may release input but never qualifies as game exit.
    @MainActor
    private func waitForRelease(deadline: DispatchTime, remaining: Int,
                                complete: @escaping @MainActor (Bool, Int32?) -> Void) {
        guard live, holdsInput, DispatchTime.now() < deadline else {
            complete(false, nil)
            return
        }
        let code = ideck_air_retirement()
        if code != 0 || remaining <= 0 {
            complete(code == 125 || code == 126, code)
            return
        }
        DispatchQueue.main.asyncAfter(deadline: .now() + .milliseconds(50)) {
            self.waitForRelease(deadline: deadline, remaining: remaining - 1, complete: complete)
        }
    }
#endif
}
