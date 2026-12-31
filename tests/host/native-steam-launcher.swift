// SPDX-License-Identifier: GPL-3.0-or-later
// Madeira Converter Exception: see LICENSE-EXCEPTION.md
// Fixtures for check-native-steam-launcher.py. No real app, VPN or controller.
import Foundation
import Combine

@MainActor final class IDNativeRuntime {
    static var shared = IDNativeRuntime()
    var steamReady = true, paired = true, jitReady = false, signingOK = true, layoutOK = true
    var installing = false, pairingActive = false, enabling = false, launching = false
    var restartRequired = false, autoStart = false, progress = 0.0
    var error: String?, status: String?, diagnostics = "Test runtime"
    var changed: (() -> Void)?
    var actions: [String] = []

    func record(_ action: String) {
        actions.append(action)
        changed?() // Synchronous, even from refresh. A callback must not refresh again.
    }
    func refresh() { record("refresh") }
    func install() { installing = true; record("install") }
    func cancelInstall() { installing = false; record("cancel") }
    func pair() { pairingActive = true; record("pair") }
    func enableJIT() { enabling = true; record("enable") }
    func launch() { launching = true; record("launch") }
}

@MainActor final class UIApplication {
    enum State { case active, inactive }
    static let shared = UIApplication()
    var applicationState = State.active
}

@MainActor enum LoopbackProbe {
    struct Result { let reachable: Bool; let detail: String }
    static var pending: [@MainActor (Result) -> Void] = []
    static func waitUntilReachable(within: TimeInterval, completion: @escaping @MainActor (Result) -> Void) {
        pending.append(completion)
    }
    static func answer(_ reachable: Bool) {
        precondition(!pending.isEmpty, "Expected a connection check")
        pending.removeFirst()(.init(reachable: reachable, detail: reachable ? "Available" : "Unavailable"))
    }
}

@MainActor enum LocalDevVPN {
    static func open(completion: @escaping @MainActor @Sendable (Bool) -> Void) {
        IDNativeRuntime.shared.record("open")
        completion(true)
    }
}

// Drive each sample explicitly, without waiting for a timer or reading hardware.
@MainActor final class Timer {
    static var current: Timer?
    let tick: (Timer) -> Void
    init(tick: @escaping (Timer) -> Void) { self.tick = tick }
    static func scheduledTimer(withTimeInterval: TimeInterval, repeats: Bool,
                               block: @escaping (Timer) -> Void) -> Timer {
        precondition(current == nil)
        let timer = Timer(tick: block)
        current = timer
        return timer
    }
    func invalidate() { Timer.current = nil }
    static func sample() {
        guard let current else { preconditionFailure("Controller is inactive") }
        current.tick(current)
    }
}

@MainActor final class GCController {
    final class Pad {
        struct Button { var isPressed = false }
        struct Axis { var value: Float = 0 }
        struct Direction { var up = Button(), down = Button(), yAxis = Axis() }
        var dpad = Direction(), leftThumbstick = Direction(), buttonA = Button(), buttonB = Button()
    }
    static var current: GCController?
    static func controllers() -> [GCController] { [] }
    let extendedGamepad = Pad()
}

@main @MainActor struct LauncherTests {
    // Wait for changed callbacks already scheduled on the main queue. No sleeps.
    static func drain() async {
        await withCheckedContinuation { done in DispatchQueue.main.async { done.resume() } }
    }

    static func runtime(autoStart: Bool = false) -> IDNativeRuntime {
        precondition(LoopbackProbe.pending.isEmpty && Timer.current == nil)
        let runtime = IDNativeRuntime()
        runtime.autoStart = autoStart
        IDNativeRuntime.shared = runtime
        return runtime
    }

    static func automaticGates() async {
        for gate in ["signing", "layout", "pairing", "connection", "restart", "steam", "ready"] {
            let r = runtime(autoStart: true)
            r.signingOK = gate != "signing"
            r.layoutOK = gate != "layout"
            r.paired = gate != "pairing"
            r.steamReady = gate != "steam"
            r.restartRequired = gate == "restart"
            let state = NativeLauncherState()
            state.appear()
            state.suspend()
            state.resume()
            state.resume()
            LoopbackProbe.answer(true) // Completion from before the suspend.
            precondition(state.checkingPrerequisites && r.actions == ["refresh", "refresh"])
            LoopbackProbe.answer(gate != "connection")
            await drain()
            if gate == "ready" {
                precondition(r.actions == ["refresh", "refresh", "enable"])
                state.perform(.jit)
                state.launch()
                state.suspend()
                r.enabling = false
                r.jitReady = true
                r.changed?()
                await drain()
                precondition(!r.launching)
                state.resume()
                r.changed?()
                await drain()
                precondition(r.actions == ["refresh", "refresh", "enable", "refresh", "launch"])
            } else {
                state.perform(.jit)
                state.launch()
                if ["signing", "layout", "restart", "steam"].contains(gate) {
                    r.jitReady = true
                    state.launch() // JIT alone must never suffice.
                }
                precondition(r.actions == ["refresh", "refresh"], "Bypassed \(gate)")
            }
            state.disappear()
        }
        print("PASS automatic gates, stale connection results and a single foreground launch")
    }

    static func setup() async {
        let r = runtime()
        r.steamReady = false
        r.paired = false
        let state = NativeLauncherState()
        UIApplication.shared.applicationState = .inactive
        state.appear()
        precondition(r.actions.isEmpty)
        UIApplication.shared.applicationState = .active
        state.resume()
        LoopbackProbe.answer(false)
        state.perform(.steam)
        state.perform(.steam)
        r.progress = 0.6
        r.status = "Downloading"
        r.changed?()
        await drain()
        precondition(state.progress == 0.6 && state.status == r.status && state.busy)
        state.cancelInstall()
        await drain()
        state.perform(.steam)
        await drain()
        r.installing = false
        r.steamReady = true
        r.changed?()
        await drain()
        LoopbackProbe.answer(false)
        state.perform(.pairing)
        precondition(r.actions == ["refresh", "install", "cancel", "install"])
        precondition(state.diagnostics.contains("Unavailable"))
        state.perform(.connection)
        state.suspend()
        state.resume()
        LoopbackProbe.answer(true)
        state.perform(.pairing)
        precondition(r.actions.suffix(3) == ["open", "refresh", "pair"] && state.pairingActive)
        r.pairingActive = false
        r.paired = true
        r.changed?()
        await drain()
        precondition(!r.enabling)
        state.autoStart = true
        state.perform(.jit)
        state.perform(.jit)
        await drain()
        r.enabling = false
        r.jitReady = true
        r.changed?()
        await drain()
        precondition(r.autoStart && !r.launching && state.prerequisitesPassed)
        state.launch()
        state.launch()
        precondition(r.actions.suffix(3) == ["pair", "enable", "launch"])
        state.disappear()
        print("PASS install progress and retry, explicit VPN, pairing, next-start preference and duplicate taps")
    }

    static func failedActivation() async {
        let r = runtime(autoStart: true)
        let state = NativeLauncherState()
        state.appear()
        LoopbackProbe.answer(true)
        await drain()
        r.enabling = false
        r.error = "Connection lost"
        r.changed?()
        await drain()
        LoopbackProbe.answer(true)
        r.error = nil
        state.checkPrerequisites()
        LoopbackProbe.answer(true)
        precondition(r.actions == ["refresh", "enable", "refresh"])
        state.perform(.jit)
        await drain()
        r.enabling = false
        r.error = "Pairing rejected"
        r.paired = false
        r.changed?()
        await drain()
        LoopbackProbe.answer(true)
        precondition(state.error == r.error && r.actions.suffix(2) == ["refresh", "enable"])
        state.perform(.pairing)
        r.pairingActive = false
        r.paired = true
        r.error = nil
        r.changed?()
        await drain()
        state.checkPrerequisites()
        LoopbackProbe.answer(true)
        precondition(r.actions.suffix(4) == ["refresh", "enable", "pair", "refresh"])
        state.perform(.jit)
        precondition(r.enabling)
        state.disappear()
        print("PASS rejected pairing can be retried without an automatic activation loop")
    }

    static func controller() {
        let r = runtime()
        let state = NativeLauncherState()
        state.appear()
        LoopbackProbe.answer(true)
        let device = GCController()
        GCController.current = device
        let pad = device.extendedGamepad
        var commands: [String] = []
        let subscription = state.commands.sink { commands.append($0) }
        pad.dpad.up.isPressed = true
        Timer.sample()
        pad.dpad.up.isPressed = false
        pad.leftThumbstick.yAxis.value = -1
        Timer.sample()
        pad.leftThumbstick.yAxis.value = 0
        pad.buttonA.isPressed = true
        Timer.sample()
        Timer.sample()
        pad.buttonB.isPressed = true
        Timer.sample()
        precondition(commands == ["up", "down", "accept", "back"])
        subscription.cancel()
        GCController.current = nil
        state.disappear()
        precondition(Timer.current == nil && r.changed == nil)
        print("PASS controller navigation, held-button suppression and teardown")
    }

    static func main() async {
        await automaticGates()
        await setup()
        await failedActivation()
        controller()
    }
}
