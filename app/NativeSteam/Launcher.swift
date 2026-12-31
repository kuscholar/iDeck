// SPDX-License-Identifier: GPL-3.0-or-later
// Madeira Converter Exception: see LICENSE-EXCEPTION.md
//
// iDeck's setup UI drives the standalone runtime via Runtime.h. The pairing
// flow is adapted from DroidDeck-iOS v0.3.22. See PROVENANCE.md.
#if IDECK_NATIVE_STEAM
import Combine
import GameController
import SwiftUI
import UIKit

@MainActor
@_cdecl("IDeckCreateLauncher")
public func IDeckCreateLauncher() -> UnsafeMutableRawPointer {
    let controller = UIHostingController(rootView: IDeckLauncher())
    return Unmanaged.passRetained(controller).toOpaque()
}

// Same user-initiated action as Madeira/JITSetup.swift. Probing the current
// route never opens an app or changes the user's VPN.
@MainActor
enum LocalDevVPN {
    static let actionTitle = "Connect LocalDevVPN"
    private static let store = URL(string: "https://apps.apple.com/us/app/localdevvpn/id6755608044")!

    static func open(completion: @escaping @MainActor @Sendable (Bool) -> Void) {
        var connect = URLComponents()
        connect.scheme = "localdevvpn"
        connect.host = "enable"
        if let scheme = SteamUIExperiment.callbackScheme {
            connect.queryItems = [URLQueryItem(name: "scheme", value: scheme)]
        }
        guard let url = connect.url else { completion(false); return }
        UIApplication.shared.open(url) { opened in
            if opened { completion(true) }
            else { UIApplication.shared.open(store, options: [:], completionHandler: completion) }
        }
    }
}

@MainActor
final class NativeLauncherState: ObservableObject {
    private let runtime = IDNativeRuntime.shared
    @Published private(set) var checkingPrerequisites = true
    @Published private(set) var lastChecked: Date?
    @Published private var openError: String?
    private var connection: LoopbackProbe.Result?
    private var probeID = 0
    private var visible = false
    private var active = false
    private var previousStep: IDeckSetupStep?
    private var wasInstalling = false
    private var wasEnabling = false
    private enum AutomaticStart { case pending, enabling, off }
    private var automatic: AutomaticStart = .off

    var pairingActive: Bool { runtime.pairingActive }
    var enabling: Bool { runtime.enabling }
    var preparing: Bool { runtime.installing }
    var launching: Bool { runtime.launching }
    var busy: Bool { !active || checkingPrerequisites || preparing || pairingActive || enabling || launching }
    var progress: Double { min(1, max(0, runtime.progress)) }
    var error: String? { openError ?? runtime.error }
    var status: String? { runtime.status }
    var autoStart: Bool {
        get { runtime.autoStart }
        set {
            objectWillChange.send()
            automatic = .off // The toggle takes effect on the next cold start.
            runtime.autoStart = newValue
        }
    }
    var diagnostics: String {
        let route = connection?.detail ?? (runtime.jitReady ? "Already active" : "Checking…")
        return runtime.diagnostics + "\nLocalDevVPN: " + route
    }
    var repairRequiresRestart: Bool { runtime.restartRequired }

    var prerequisites: [IDeckPrerequisiteResult] {
        func check(_ id: IDeckPrerequisite, _ passed: Bool, _ problem: String = "") -> IDeckPrerequisiteResult {
            .init(id: id, status: passed ? .passed : .needsAction, detail: passed ? "" : problem)
        }
        let jit = runtime.jitReady
        return [
            check(.runtime, runtime.steamReady),
            check(.steam, runtime.steamReady),
            check(.signing, runtime.signingOK, "Check the development profile, increased memory limit and helper extension in Runtime diagnostics."),
            check(.addressSpace, runtime.layoutOK, "The runtime could not reserve its address space. Fully close iDeck and try again."),
            check(.connection, jit || connection?.reachable == true),
            check(.pairing, runtime.paired || jit),
            check(.jit, jit)
        ]
    }
    private var flow: IDeckSetupFlow { .init(checks: prerequisites, restartRequired: repairRequiresRestart) }
    var prerequisitesPassed: Bool { flow.launchReady && !busy }

    init() {
        automatic = runtime.autoStart ? .pending : .off
    }

    func appear() {
        visible = true
        runtime.changed = { [weak self] in
            // A callback can be synchronous inside refresh(), install() etc.
            // Never re-enter the runtime or start a new refresh from here.
            DispatchQueue.main.async { self?.runtimeChanged() }
        }
        if UIApplication.shared.applicationState == .active { resume() }
    }

    func disappear() {
        visible = false
        runtime.changed = nil
        suspend()
    }

    func resume() {
        guard visible, !active else { return }
        active = true
        startController()
        checkPrerequisites()
    }

    func suspend() {
        active = false
        probeID += 1
        controllerTimer?.invalidate()
        controllerTimer = nil
        checkingPrerequisites = true
    }

    func checkPrerequisites() {
        guard active, !launching else { return }
        openError = nil
        checkingPrerequisites = true
        runtime.refresh()
        checkConnection()
    }

    private func checkConnection() {
        probeID += 1
        let current = probeID
        checkingPrerequisites = true
        guard !runtime.jitReady else {
            connection = nil
            checked()
            return
        }
        // A just-enabled tunnel may need a moment to route on app resume.
        LoopbackProbe.waitUntilReachable(within: 0.65) { [weak self] result in
            guard let self, self.probeID == current, self.active else { return }
            self.connection = result
            self.checked()
        }
    }

    private func checked() {
        checkingPrerequisites = false
        previousStep = flow.next
        lastChecked = Date()
        advanceIfRequested()
    }

    private func runtimeChanged() {
        guard visible else { return }
        objectWillChange.send()
        let installed = wasInstalling && !preparing && runtime.steamReady
        let activationFailed = wasEnabling && !enabling && !runtime.jitReady
        wasInstalling = preparing
        wasEnabling = enabling
        guard active, !checkingPrerequisites else { return }
        if installed || activationFailed {
            // A download or failed activation can outlast the route. Recheck it.
            checkConnection()
            return
        }
        if previousStep != flow.next {
            previousStep = flow.next
            lastChecked = Date()
        }
        advanceIfRequested()
    }

    private func advanceIfRequested() {
        guard automatic != .off, runtime.autoStart, !busy else { return }
        guard error == nil else { automatic = .off; return }
        if flow.launchReady {
            launch()
        } else if automatic == .pending, flow.actionable(.jit) {
            automatic = .enabling
            runtime.enableJIT()
        } else if automatic == .enabling {
            automatic = .off // Never loop on failed JIT activation.
        }
    }

    func perform(_ step: IDeckSetupStep) {
        guard !busy, flow.actionable(step) else { return }
        if step != .connection { automatic = .off }
        openError = nil
        switch step {
        case .steam: runtime.install()
        case .connection:
            LocalDevVPN.open { [weak self] opened in
                if !opened { self?.openError = "Open LocalDevVPN, connect, then come back and tap Check again." }
            }
        case .pairing: runtime.pair()
        case .jit: runtime.enableJIT()
        }
    }

    func cancelInstall() {
        if preparing { runtime.cancelInstall() }
    }

    func launch() {
        guard prerequisitesPassed else { return }
        automatic = .off
        runtime.launch()
    }

    // Sample only while the launcher is active. Do not replace the runtime's
    // controller handlers or carry a pressed A through to the next setup step.
    let commands = PassthroughSubject<String, Never>()
    private var controllerTimer: Timer?
    private var direction = 0
    private var repeatAfter: TimeInterval = 0
    private var accepting = false
    private var backing = false

    private func startController() {
        controllerTimer = Timer.scheduledTimer(withTimeInterval: 1.0 / 30, repeats: true) { [weak self] timer in
            MainActor.assumeIsolated {
                guard let self else { timer.invalidate(); return }
                self.sampleController()
            }
        }
    }

    private func sampleController() {
        guard let pad = (GCController.current ?? GCController.controllers().first)?.extendedGamepad else {
            direction = 0
            accepting = false
            backing = false
            return
        }
        let y = pad.leftThumbstick.yAxis.value
        let next = pad.dpad.up.isPressed || y > 0.5 ? 1 : (pad.dpad.down.isPressed || y < -0.5 ? -1 : 0)
        let now = ProcessInfo.processInfo.systemUptime
        if next != 0, next != direction || now >= repeatAfter {
            commands.send(next > 0 ? "up" : "down")
            repeatAfter = now + (next == direction ? 0.12 : 0.4)
        } else if pad.buttonA.isPressed && !accepting {
            commands.send("accept")
        } else if pad.buttonB.isPressed && !backing {
            commands.send("back")
        }
        direction = next
        accepting = pad.buttonA.isPressed
        backing = pad.buttonB.isPressed
    }
}

struct NativeDiagnostics: View {
    @ObservedObject var state: NativeLauncherState
    @Environment(\.dismiss) private var dismiss
    private var files: [URL] {
        let directory = Bundle.main.bundleURL.appendingPathComponent("Notices", isDirectory: true)
        let entries = try? FileManager.default.contentsOfDirectory(at: directory, includingPropertiesForKeys: nil,
                                                                    options: .skipsHiddenFiles)
        return (entries ?? []).sorted { $0.lastPathComponent < $1.lastPathComponent }
    }

    var body: some View {
        NavigationStack {
            List {
                Section {
                    Text(state.diagnostics)
                        .font(.system(.footnote, design: .monospaced))
                        .textSelection(.enabled)
                }
                DisclosureGroup("Credits and licenses") {
                    Text("With thanks to Kurt Himebauch and the DroidDeck-iOS contributors for the Steam integration and pairing helper.")
                        .font(.footnote)
                    Link("DroidDeck-iOS 0.3.22 source · 59ea9b4",
                         destination: URL(string: "https://gitlab.com/droiddeck/DroidDeck-iOS/-/tree/59ea9b4ab5e0a7c77fd4dde6e756d020215ee4fb")!)
                    ForEach(files, id: \.self) { url in
                        NavigationLink(url.lastPathComponent) {
                            ScrollView {
                                Text((try? String(contentsOf: url, encoding: .utf8)) ?? "Notice unavailable.")
                                    .font(.footnote)
                                    .textSelection(.enabled)
                                    .frame(maxWidth: .infinity, alignment: .leading)
                                    .padding()
                            }.navigationTitle(url.lastPathComponent)
                        }
                    }
                }
            }
            .navigationTitle("Runtime diagnostics")
            .navigationBarTitleDisplayMode(.inline)
            .toolbar {
                ToolbarItem(placement: .confirmationAction) { Button("Done") { dismiss() } }
            }
        }
    }
}
#endif
