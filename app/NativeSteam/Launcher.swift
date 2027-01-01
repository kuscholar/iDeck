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

// Only open an existing installation on request. Probing the current route
// never opens an app or changes the user's VPN.
@MainActor
enum LocalDevVPN {
    static func open(completion: @escaping @MainActor @Sendable (Bool) -> Void) {
        var connect = URLComponents()
        connect.scheme = "localdevvpn"
        connect.host = "enable"
        if let scheme = SteamUIExperiment.callbackScheme {
            connect.queryItems = [URLQueryItem(name: "scheme", value: scheme)]
        }
        guard let url = connect.url else { completion(false); return }
        UIApplication.shared.open(url, options: [:], completionHandler: completion)
    }
}

@MainActor
final class NativeLauncherState: ObservableObject {
    private let runtime = IDNativeRuntime.shared
    @Published private(set) var checkingPrerequisites = true
    @Published private(set) var lastChecked: Date?
    @Published private(set) var preparingProfiles = false
    @Published var showingConnection = false {
        didSet {
            if !showingConnection { preparingProfiles = false }
        }
    }
    @Published private(set) var connectionError: String?
    enum Profile { case wireGuard, clash }
    struct Export: Identifiable {
        let url: URL
        let id = UUID()
    }
    @Published var sharedProfile: Export? {
        didSet {
            // The system can dismiss the share sheet by swipe or cancellation.
            // Remove only our temporary copy, never the user's imported file.
            if sharedProfile == nil, let url = oldValue?.url {
                try? FileManager.default.removeItem(at: url)
                // A foreground probe can complete while the share sheet is up.
                if !preparingProfiles && !busy && flow.complete(.connection) {
                    showingConnection = false
                    advanceIfRequested()
                }
            }
        }
    }
    private var connection: LoopbackProbe.Result?
    private var probeID = 0
    private var visible = false
    private var active = false
    private var activityObservers = Set<AnyCancellable>()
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
    var error: String? { runtime.error }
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
        return runtime.diagnostics + "\nDevice connection: " + route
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
        if !visible {
            visible = true
            // Observe the app for the entire setup session. A system share
            // sheet may cover the presenting SwiftUI view during an app switch.
            let center = NotificationCenter.default
            center.publisher(for: UIApplication.willResignActiveNotification)
                .sink { [weak self] _ in self?.suspend() }.store(in: &activityObservers)
            center.publisher(for: UIApplication.didBecomeActiveNotification)
                .sink { [weak self] _ in self?.resume() }.store(in: &activityObservers)
            runtime.changed = { [weak self] in
                // A callback can be synchronous inside refresh(), install() etc.
                // Never re-enter the runtime or start a new refresh from here.
                DispatchQueue.main.async { self?.runtimeChanged() }
            }
        }
        if UIApplication.shared.applicationState == .active { resume() }
    }

    func disappear() {
        // A compact-height presentation can temporarily hide the root launcher.
        // Its VPN controls, controller and pending probe still use this state.
        guard !showingConnection, sharedProfile == nil else { return }
        visible = false
        activityObservers.removeAll()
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
        connectionError = nil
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
        // A newly enabled WireGuard tunnel may still be handshaking on resume.
        // Generating the profile alone never satisfies the connection check.
        WireGuardTunnel.ensureRunning()
        LoopbackProbe.waitUntilReachable(within: WireGuardTunnel.isConfigured ? 5 : 0.65) { [weak self] result in
            guard let self, self.probeID == current, self.active else { return }
            self.connection = result
            self.checked()
        }
    }

    private func checked() {
        checkingPrerequisites = false
        previousStep = flow.next
        lastChecked = Date()
        if showingConnection && !preparingProfiles && sharedProfile == nil {
            if flow.complete(.connection) {
                showingConnection = false
            } else {
                connectionError = "Couldn’t reach this device. Turn on the iDeck tunnel or profile, then check again."
            }
        }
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
        guard automatic != .off, runtime.autoStart, !busy, !showingConnection else { return }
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
        connectionError = nil
        switch step {
        case .steam: runtime.install()
        case .connection: showingConnection = true
        case .pairing: runtime.pair()
        case .jit: runtime.enableJIT()
        }
    }

    // Let users prepare another profile without disconnecting their current
    // VPN. A passing probe belongs to that VPN until they switch themselves.
    func prepareVPNProfiles() {
        guard !busy, !showingConnection, sharedProfile == nil else { return }
        automatic = .off
        connectionError = nil
        preparingProfiles = true
        showingConnection = true
    }

    func connectLocalDevVPN() {
        guard showingConnection, !preparingProfiles, !busy, flow.actionable(.connection), sharedProfile == nil else { return }
        connectionError = nil
        LocalDevVPN.open { [weak self] opened in
            if !opened {
                self?.connectionError = "iDeck couldn’t open LocalDevVPN. If you don’t have it installed, use WireGuard or Clash."
            }
        }
    }

    func exportProfile(_ profile: Profile) {
        guard showingConnection, !busy, sharedProfile == nil,
              preparingProfiles || flow.actionable(.connection) else { return }
        connectionError = nil
        do {
            let url: URL
            switch profile {
            case .wireGuard: url = try WireGuardTunnel.profileURL()
            case .clash: url = try LocalTunnel.clashProfileURL()
            }
            sharedProfile = Export(url: url)
        } catch {
            connectionError = profile == .wireGuard
                ? "Couldn’t create iDeck.conf. Unlock this device, connect to Wi-Fi and try again."
                : "Couldn’t create iDeck.yaml. Check the available storage and try again."
        }
    }

    func finishSharing(_ profile: Export, failed: Bool) {
        // An activity callback may arrive after dismissal or a second export.
        guard sharedProfile?.id == profile.id else { return }
        if failed {
            connectionError = "Couldn’t export the profile. Try Save to Files, then import it in your VPN app."
        }
        sharedProfile = nil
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
                    Link("WireGuard integration thanks to slashplayed · © 2026 Straw Dynamics (MIT)",
                         destination: URL(string: "https://github.com/paulstraw/slashplayed")!)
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

// Use a single file URL so WireGuard can recognize the tunnel name and
// Files can preserve the extension for either Clash client.
private struct ProfileShare: UIViewControllerRepresentable {
    let url: URL
    let finished: (Bool) -> Void

    func makeUIViewController(context: Context) -> UIActivityViewController {
        let share = UIActivityViewController(activityItems: [url], applicationActivities: nil)
        if url.pathExtension == "conf" {
            share.excludedActivityTypes = [.airDrop, .mail, .message, .copyToPasteboard, .print]
        }
        share.completionWithItemsHandler = { _, _, _, error in finished(error != nil) }
        return share
    }
    func updateUIViewController(_ controller: UIActivityViewController, context: Context) {}
}

struct NativeConnectionSetup: View {
    @ObservedObject var state: NativeLauncherState
    @Environment(\.dismiss) private var dismiss

    var body: some View {
        NavigationStack {
            List {
                Section {
                    Text(state.preparingProfiles
                         ? "Exporting a profile keeps your current VPN connected. Only switch when ready. Return to Setup to check the active connection."
                         : "Use one local VPN for pairing and JIT. Connecting may disconnect your current VPN. Return here after connecting and iDeck will check automatically.")
                        .font(.subheadline)
                }
                Section("WireGuard · Recommended") {
                    Link("Get WireGuard on the App Store", destination: URL(string: "https://apps.apple.com/app/wireguard/id1441195209")!)
                    Text("Connect to Wi-Fi. Open iDeck.conf only in WireGuard. It contains a private key. Never send it to anyone.")
                        .font(.subheadline)
                    Button { state.exportProfile(.wireGuard) } label: {
                        Label("Export iDeck.conf", systemImage: "square.and.arrow.up")
                    }.buttonStyle(.borderedProminent).disabled(state.busy)
                    Text("Allow the VPN configuration, then switch on iDeck in WireGuard. If already imported, just switch it on.")
                        .font(.subheadline)
                    DisclosureGroup("WireGuard missing from the share sheet?") {
                        Text("Save to Files on this device. In WireGuard, tap + and import iDeck.conf from Files. Delete the saved copy after importing.")
                            .font(.subheadline)
                    }
                }
                Section("Clash Mi or Clash Meta") {
                    Text("Save iDeck.yaml to Files. Import it as a new profile, select it and start the VPN (TUN). Internet traffic may go directly, without a proxy.")
                        .font(.subheadline)
                    Button { state.exportProfile(.clash) } label: {
                        Label("Export iDeck.yaml", systemImage: "square.and.arrow.up")
                    }.disabled(state.busy)
                }
                if !state.preparingProfiles {
                    Section("Already have LocalDevVPN?") {
                        Button("Connect LocalDevVPN") { state.connectLocalDevVPN() }.disabled(state.busy)
                    }
                }
            }
            .safeAreaInset(edge: .bottom) {
                if state.checkingPrerequisites {
                    ProgressView("Checking this device…").padding().frame(maxWidth: .infinity).background(.regularMaterial)
                } else if let error = state.connectionError {
                    Label(error, systemImage: "exclamationmark.triangle")
                        .font(.subheadline).padding().frame(maxWidth: .infinity).background(.regularMaterial)
                }
            }
            .navigationTitle(state.preparingProfiles ? "VPN profiles" : "Local VPN")
            .navigationBarTitleDisplayMode(.inline)
            .toolbar {
                ToolbarItem(placement: .cancellationAction) { Button("Close") { dismiss() } }
                if !state.preparingProfiles {
                    ToolbarItem(placement: .confirmationAction) {
                        Button("Check again") { state.checkPrerequisites() }.disabled(state.busy)
                    }
                }
            }
        }
        .sheet(item: $state.sharedProfile) { profile in
            ProfileShare(url: profile.url) { failed in state.finishSharing(profile, failed: failed) }
                .presentationCompactAdaptation(.none)
        }
        .onReceive(state.commands) { command in
            if command == "back", state.sharedProfile == nil { dismiss() }
        }
    }
}
#endif
