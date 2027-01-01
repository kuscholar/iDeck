// SPDX-License-Identifier: GPL-3.0-or-later
// Madeira Converter Exception: see LICENSE-EXCEPTION.md
import Foundation

// Experimental genuine Windows Steam UI. No Dock token transfer and no UI replica.
enum SteamUIExperiment {
#if !IDECK_NATIVE_STEAM
    static let flag = "env.MADEIRA_EXPERIMENTAL_STEAM_UI"
    static let bigPictureFlag = "env.MADEIRA_EXPERIMENTAL_BIG_PICTURE"
    static let sessionKey = "MADEIRA_STEAM_UI_SESSION"
    // Explicit migration experiment: separate registry, Steam/auth and save tree.
    static func usesSteam64(arguments: [String], selectedRuntime: String? = nil) -> Bool {
        if arguments.contains("madeira-steam64-experiment") || arguments.contains("madeira-steam64-big-picture-experiment") || arguments.contains("madeira-cef64-component-diagnostics") { return true }
        if arguments.dropFirst().contains(where: { $0.hasPrefix("madeira-") }) { return false }
        return selectedRuntime == "steam64"
    }
    static var steam64: Bool { usesSteam64(arguments: ProcessInfo.processInfo.arguments, selectedRuntime: MadeiraConfig.get("steam-runtime")) }
    static func runtimePrefix(documents: URL, arguments: [String], selectedRuntime: String? = nil) -> URL {
        documents.appendingPathComponent(usesSteam64(arguments: arguments, selectedRuntime: selectedRuntime) ? "wine-steam64" : "wine")
    }
    static var runtimePrefix: URL {
        runtimePrefix(documents: FileManager.default.urls(for: .documentDirectory, in: .userDomainMask)[0], arguments: ProcessInfo.processInfo.arguments, selectedRuntime: MadeiraConfig.get("steam-runtime"))
    }
    // Default compatibility remains interpreted. An explicit opt-out must not
    // be overwritten by the genuine Steam launcher immediately before spawn.
    static func v8JitlessMode(environment: [String: String], configuration: [String: String], steam64: Bool) -> String {
        let value = environment["MADEIRA_JITLESS"]
            ?? (steam64 ? configuration["steam64.env.MADEIRA_JITLESS"] : nil)
            ?? configuration["env.MADEIRA_JITLESS"]
        return value == "0" ? "0" : "1"
    }

#endif
    // Re-signing can change the bundle ID without changing the registered
    // schemes. Use the installed Info.plist contract, never infer a scheme
    // from an old experimental bundle suffix.
    static func callbackScheme(bundleID: String?, registeredSchemes: [String]) -> String? {
        let schemes = registeredSchemes.filter {
            $0.range(of: #"^[A-Za-z][A-Za-z0-9+.-]*$"#, options: .regularExpression) != nil
        }
        if let bundleID, let own = schemes.first(where: { $0.caseInsensitiveCompare(bundleID) == .orderedSame }) { return own }
        return schemes.first(where: { $0 == "madeira-steamui" }) ?? schemes.first(where: { $0 == "madeira" }) ?? schemes.first
    }
    static var callbackScheme: String? {
        let types = Bundle.main.object(forInfoDictionaryKey: "CFBundleURLTypes") as? [[String: Any]] ?? []
        return callbackScheme(bundleID: Bundle.main.bundleIdentifier,
            registeredSchemes: types.flatMap { $0["CFBundleURLSchemes"] as? [String] ?? [] })
    }
#if !IDECK_NATIVE_STEAM
    static func allowed(flag: String?, bundleID: String?, product: Bool = Bundle.main.object(forInfoDictionaryKey: "IDeckEnabled") as? Bool == true) -> Bool {
        guard flag == "1", let bundleID, !bundleID.isEmpty else { return false }
        return product || bundleID.hasSuffix(".steamui")
    }
    static var enabled: Bool {
        let productDefault = Bundle.main.object(forInfoDictionaryKey: "IDeckEnabled") as? Bool == true ? "1" : nil
        return allowed(flag: MadeiraConfig.get(flag) ?? productDefault, bundleID: Bundle.main.bundleIdentifier)
    }
    static func prepareCEF64ComponentProbe(prefix: URL, flag: String?, bundleID: String?, ownedContract: Bool = false, renderer: Bool = false, splitContract: Bool = false, nearCodeContract: Bool = false, crashPoolContract: Bool = false, crashpadContract: Bool = false, restoreCrashConfig: Bool = false, networkContract: Bool = false) throws -> String {
        guard allowed(flag: flag, bundleID: bundleID), prefix.lastPathComponent == "wine-steam64" else { throw Failure.disabled }
        guard !(ownedContract && renderer), !splitContract || ownedContract, !nearCodeContract || (ownedContract && splitContract), !crashPoolContract || nearCodeContract else { throw Failure.disabled }
        let drive = prefix.appendingPathComponent("drive_c")
        if networkContract {
            guard !ownedContract, !renderer, !splitContract, !nearCodeContract, !crashPoolContract,
                  !crashpadContract, !restoreCrashConfig,
                  isX64PE(drive.appendingPathComponent("steam64-network-probe.exe")) else { throw Failure.disabled }
            let batch = "@echo off\r\nC:\\steam64-network-probe.exe > C:\\madeira-cef64-network-results.txt 2>&1\r\necho probe-exit=%errorlevel% >> C:\\madeira-cef64-network-results.txt\r\n"
            try batch.write(to: drive.appendingPathComponent("madeira-cef64-network.cmd"), atomically: true, encoding: .utf8)
            return "/c C:\\madeira-cef64-network.cmd"
        }
        if restoreCrashConfig {
            guard !ownedContract, !renderer, !splitContract, !nearCodeContract, !crashPoolContract, !crashpadContract,
                  isX64PE(drive.appendingPathComponent("iDeckCEF64Crashpad/config_guard.exe")) else { throw Failure.disabled }
            let batch = "@echo off\r\nC:\\iDeckCEF64Crashpad\\config_guard.exe --restore > C:\\madeira-cef64-config-restore-results.txt 2>&1\r\necho restore-exit=%errorlevel% >> C:\\madeira-cef64-config-restore-results.txt\r\n"
            try batch.write(to: drive.appendingPathComponent("madeira-cef64-config-restore.cmd"), atomically: true, encoding: .utf8)
            return "/c C:\\madeira-cef64-config-restore.cmd"
        }
        if crashpadContract {
            guard !ownedContract, !renderer, !splitContract, !nearCodeContract, !crashPoolContract else { throw Failure.disabled }
            let directory = drive.appendingPathComponent("iDeckCEF64Crashpad")
            guard isX64PE(directory.appendingPathComponent("crashpad_handler.exe")),
                  isX64PE(directory.appendingPathComponent("crashpad_smoke.exe")) else { throw Failure.incompleteProbe }
            let database = "own-" + UUID().uuidString
            try FileManager.default.createDirectory(at: directory.appendingPathComponent(database), withIntermediateDirectories: false)
            let batch = "@echo off\r\nC:\\iDeckCEF64Crashpad\\crashpad_smoke.exe C:\\iDeckCEF64Crashpad\\crashpad_handler.exe C:\\iDeckCEF64Crashpad\\\(database) > C:\\madeira-cef64-crashpad-results.txt 2>&1\r\necho probe-exit=%errorlevel% >> C:\\madeira-cef64-crashpad-results.txt\r\n"
            try batch.write(to: drive.appendingPathComponent("madeira-cef64-crashpad.cmd"), atomically: true, encoding: .utf8)
            return "/c C:\\madeira-cef64-crashpad.cmd"
        }
        guard isX64PE(drive.appendingPathComponent("steam64-cef-load-probe.exe")),
              ownedContract || isX64PE(drive.appendingPathComponent("iDeckCEF64SourceProbe/chrome_elf.dll")) else { throw Failure.incompleteProbe }
        let argument = ownedContract ? "--owned-contract\(crashPoolContract ? " --crash" : nearCodeContract ? " --near" : splitContract ? " --split" : "")" : "C:\\iDeckCEF64SourceProbe\\chrome_elf.dll\(renderer ? " --type=renderer" : "")"
        let batch = "@echo off\r\nC:\\steam64-cef-load-probe.exe \(argument) > C:\\madeira-cef64-load-results.txt 2>&1\r\necho probe-exit=%errorlevel% >> C:\\madeira-cef64-load-results.txt\r\n"
        try batch.write(to: drive.appendingPathComponent("madeira-cef64-load.cmd"), atomically: true, encoding: .utf8)
        return "/c C:\\madeira-cef64-load.cmd"
    }
    static func prepareProbe(prefix: URL, flag: String?, bundleID: String?, fls: Bool = false, reservation: Bool = false, x86CEF: Bool = false, keyedEvent: Bool = false, swiftshader: Bool = false, platform: Bool = false, atlThunk: Bool = false) throws -> String {
        guard allowed(flag: flag, bundleID: bundleID) else { throw Failure.disabled }
        let drive = prefix.appendingPathComponent("drive_c")
        if atlThunk {
            guard prefix.lastPathComponent == "wine-steam64", isX86PE(drive.appendingPathComponent("steam-ui-atlthunk32.exe")) else { throw Failure.incompleteProbe }
            return "/c C:\\steam-ui-atlthunk32.exe"
        }
        if platform {
            guard isX86PE(drive.appendingPathComponent("platform32-probe.exe")) else { throw Failure.incompleteProbe }
            return "/c C:\\platform32-probe.exe"
        }
        if swiftshader {
            guard isX86PE(drive.appendingPathComponent("swiftshader32-probe.exe")) else { throw Failure.incompleteProbe }
            return "/c C:\\swiftshader32-probe.exe"
        }
        if keyedEvent {
            guard isX86PE(drive.appendingPathComponent("steam-ui-keyed-event32.exe")) else { throw Failure.incompleteProbe }
            return "/c C:\\steam-ui-keyed-event32.exe"
        }
        if reservation {
            guard isX64PE(drive.appendingPathComponent("steam-ui-reservation-probe.exe")) else { throw Failure.incompleteProbe }
            let batch = "@echo off\r\necho reservation-diagnostic-begin > C:\\madeira-reservation-results.txt\r\nC:\\steam-ui-reservation-probe.exe --isolated-reserve-only >> C:\\madeira-reservation-results.txt 2>&1\r\necho reservation-exit=%errorlevel% >> C:\\madeira-reservation-results.txt\r\n"
            try batch.write(to: drive.appendingPathComponent("madeira-reservation-probe.cmd"), atomically: true, encoding: .utf8)
            return "/c C:\\madeira-reservation-probe.cmd"
        }
        if x86CEF {
            guard isX86PE(drive.appendingPathComponent("Steam32Probe/bin/cef/cef.win7/madeira-chrome-elf32-probe.exe")) else { throw Failure.incompleteProbe }
            guard ["chrome_elf.dll", "libcef.dll"].allSatisfy({ isX86PE(drive.appendingPathComponent("Steam32Probe/bin/cef/cef.win7/" + $0)) }) else { throw Failure.incompleteProbe }
            let batch = "@echo off\r\necho x86-cef-diagnostic-begin > C:\\madeira-x86-cef-results.txt\r\nC:\\Steam32Probe\\bin\\cef\\cef.win7\\madeira-chrome-elf32-probe.exe >> C:\\madeira-x86-cef-results.txt 2>&1\r\necho x86-cef-exit=%errorlevel% >> C:\\madeira-x86-cef-results.txt\r\n"
            try batch.write(to: drive.appendingPathComponent("madeira-x86-cef-probe.cmd"), atomically: true, encoding: .utf8)
            return "/c C:\\madeira-x86-cef-probe.cmd"
        }
        if fls {
            guard isX64PE(drive.appendingPathComponent("steam-ui-fls-probe.exe")) else { throw Failure.incompleteProbe }
            let batch = "@echo off\r\necho fls-diagnostic-begin > C:\\madeira-fls-results.txt\r\nC:\\steam-ui-fls-probe.exe >> C:\\madeira-fls-results.txt 2>&1\r\necho fls-exit=%errorlevel% >> C:\\madeira-fls-results.txt\r\n"
            try batch.write(to: drive.appendingPathComponent("madeira-fls-probe.cmd"), atomically: true, encoding: .utf8)
            return "/c C:\\madeira-fls-probe.cmd"
        }
        guard ["steam-ui-atomic-probe.exe", "steam-ui-process-probe.exe"].allSatisfy({ isX64PE(drive.appendingPathComponent($0)) })
        else { throw Failure.incompleteProbe }
        let elfProbe = "Program Files (x86)/Steam/bin/cef/cef.win64/madeira-chrome-elf-probe.exe"
        guard isX64PE(drive.appendingPathComponent(elfProbe)) else { throw Failure.incompleteProbe }
        let lines = ["@echo off", "echo diagnostic-begin > C:\\madeira-probe-results.txt",
            "C:\\steam-ui-atomic-probe.exe >> C:\\madeira-probe-results.txt 2>&1",
            "echo atomic-exit=%errorlevel% >> C:\\madeira-probe-results.txt",
            "C:\\steam-ui-process-probe.exe >> C:\\madeira-probe-results.txt 2>&1",
            "echo process-exit=%errorlevel% >> C:\\madeira-probe-results.txt",
            "\"C:\\\(elfProbe.replacingOccurrences(of: "/", with: "\\"))\" >> C:\\madeira-probe-results.txt 2>&1",
            "echo elf-exit=%errorlevel% >> C:\\madeira-probe-results.txt"]
        try (lines.joined(separator: "\r\n") + "\r\n").write(to: drive.appendingPathComponent("madeira-runtime-probes.cmd"), atomically: true, encoding: .utf8)
        return "/c C:\\madeira-runtime-probes.cmd"
    }
    struct Plan {
        let windowsDirectory: String
        let width: Int
        let height: Int
        let bigPicture: Bool
        var accountChooser = false
        var frozenX86 = false
        // A matched source-component experiment must not apply a queued client
        // update before its own CEF is loaded. Ordinary AMD64 remains updated.
        var frozenSourceCEF = false
        var ratatanThreadTest = false
        var externalCrashpad = false
        var restoreCrashpadConfig = false
        var gpuAccelerated = false
        var batch: String {
            var lines = ["@echo off", "start \"\" \"C:\\windows\\system32\\services.exe\"",
             "if exist C:\\ideck-control.exe start \"\" C:\\ideck-control.exe",
             "cd /d \"\(windowsDirectory)\""]
            if restoreCrashpadConfig {
                lines += ["C:\\iDeckCEF64Crashpad\\config_guard.exe --restore > C:\\madeira-cef64-config-guard-results.txt 2>&1", "if errorlevel 1 exit /b 1"]
            }
            if externalCrashpad {
                lines += ["C:\\iDeckCEF64Crashpad\\config_guard.exe --protect >> C:\\madeira-cef64-config-guard-results.txt 2>&1", "if errorlevel 1 exit /b 1"]
            }
            lines += ["\"\(windowsDirectory)\\steam.exe\" -no-cef-sandbox\(gpuAccelerated ? "" : " -cef-disable-gpu") -nocrashmonitor\((frozenX86 || frozenSourceCEF) ? " -nobootstrapperupdate -skipinitialbootstrap" : "")\(bigPicture ? " -bigpicture" : "")\(accountChooser ? " steam://changeuser" : "")\(ratatanThreadTest ? " -applaunch 2949320 -job-worker-count 2 -background-job-worker-count 2" : "")"]
            if externalCrashpad { lines += ["C:\\iDeckCEF64Crashpad\\config_guard.exe --restore >> C:\\madeira-cef64-config-guard-results.txt 2>&1"] }
            return lines.joined(separator: "\r\n") + "\r\n"
        }
        var arguments: String { "/desktop=steamui,\(width)x\(height) cmd /c C:\\madeira-steam-ui.cmd" }
    }
    enum Failure: LocalizedError {
        case disabled, incompleteClient, incompleteProbe, invalidSize
        var errorDescription: String? {
            switch self {
            case .disabled: return "Steam UI requires the experimental .steamui app and its feature flag."
            case .incompleteClient: return "Steam client or browser files are missing or incompatible. In the iDeck launcher, use Install Steam64, or Advanced options → Verify / Repair Steam64."
            case .incompleteProbe: return "All x64 runtime probes must be present in the experimental app's own drive_c and matching CEF directory."
            case .invalidSize: return "Unsupported experimental desktop size."
            }
        }
    }
    static func isX64PE(_ url: URL) -> Bool { isPE(url, machine: 0x8664) }
    static func isX86PE(_ url: URL) -> Bool { isPE(url, machine: 0x014c) }
    private static func isPE(_ url: URL, machine: UInt16) -> Bool {
        guard url.standardizedFileURL.path == url.resolvingSymlinksInPath().standardizedFileURL.path,
              let handle = try? FileHandle(forReadingFrom: url) else { return false }
        defer { try? handle.close() }
        guard let data = try? handle.read(upToCount: 4096), data.count >= 64,
              data[0] == 0x4d, data[1] == 0x5a else { return false }
        let p = Int(data[60]) | Int(data[61]) << 8 | Int(data[62]) << 16 | Int(data[63]) << 24
        guard p >= 64, p <= data.count - 6 else { return false }
        return data[p..<p+4].elementsEqual([0x50, 0x45, 0, 0]) && data[p+4] == UInt8(machine & 255) && data[p+5] == UInt8(machine >> 8)
    }
    static func importBundledX86(source: URL, prefix: URL, flag: String?, bundleID: String?) throws {
        guard allowed(flag: flag, bundleID: bundleID) else { throw Failure.disabled }
        guard source.standardizedFileURL.path == source.resolvingSymlinksInPath().standardizedFileURL.path,
              ["steam.exe", "steamclient.dll", "bin/cef/cef.win7/steamwebhelper.exe", "bin/cef/cef.win7/libcef.dll"].allSatisfy({ isX86PE(source.appendingPathComponent($0)) }) else { throw Failure.incompleteClient }
        let target = prefix.appendingPathComponent("drive_c/Steam32BundleLab")
        // Never overwrite a previous client, prefix, login cache or save.
        guard !FileManager.default.fileExists(atPath: target.path) else { return }
        guard target.deletingLastPathComponent().standardizedFileURL.path == target.deletingLastPathComponent().resolvingSymlinksInPath().standardizedFileURL.path else { throw Failure.incompleteClient }
        let temporary = target.deletingLastPathComponent().appendingPathComponent(".steam32-import-" + UUID().uuidString)
        defer { try? FileManager.default.removeItem(at: temporary) }
        try FileManager.default.copyItem(at: source, to: temporary)
        try FileManager.default.moveItem(at: temporary, to: target)
    }
    /// Explicit maintenance only: restore verified public client resources after
    /// an architecture-triggered client upgrade. Never copy account/game data.
    static func restorePinnedX86(source: URL, prefix: URL, flag: String?, bundleID: String?) throws -> URL {
        guard allowed(flag: flag, bundleID: bundleID) else { throw Failure.disabled }
        guard try source.resourceValues(forKeys: [.isSymbolicLinkKey]).isSymbolicLink != true else { throw Failure.incompleteClient }
        let source = source.resolvingSymlinksInPath()
        let fm = FileManager.default
        guard source.standardizedFileURL == source.resolvingSymlinksInPath(),
              ["steam.exe", "steamclient.dll", "bin/cef/cef.win7/steamwebhelper.exe", "bin/cef/cef.win7/libcef.dll"].allSatisfy({ isX86PE(source.appendingPathComponent($0)) }) else { throw Failure.incompleteClient }
        let target = prefix.resolvingSymlinksInPath().appendingPathComponent("drive_c/Steam32BundleLab")
        guard target.path == target.resolvingSymlinksInPath().path, fm.fileExists(atPath: target.path) else { throw Failure.incompleteClient }
        let publicFolders: Set<String> = ["bin", "clientui", "controller_base", "friends", "graphics", "public", "resource", "steam", "steamui", "tenfoot", "win64"]
        let privateNames: Set<String> = ["config", "userdata", "steamapps", "logs", "appcache", "htmlcache", "dumps", "steam.cfg", "loginusers.vdf", "config.vdf", "localconfig.vdf"]
        guard let files = fm.enumerator(atPath: source.path) else { throw Failure.incompleteClient }
        var resources: [String] = []
        for case let relative as String in files {
            let file = source.appendingPathComponent(relative)
            let components = relative.split(separator: "/").map(String.init)
            guard let first = components.first else { continue }
            if components.contains(where: { privateNames.contains($0.lowercased()) || $0.lowercased().hasPrefix("ssfn") }) || first.lowercased().hasPrefix("ssfn") || first.hasPrefix(".") || (components.count > 1 && !publicFolders.contains(first)) {
                files.skipDescendants(); continue
            }
            let values = try file.resourceValues(forKeys: [.isRegularFileKey, .isSymbolicLinkKey])
            guard values.isSymbolicLink != true else { throw Failure.incompleteClient }
            if values.isRegularFile == true { resources.append(relative) }
        }
        guard Set(resources).isSuperset(of: ["steam.exe", "steamclient.dll", "bin/cef/cef.win7/steamwebhelper.exe", "bin/cef/cef.win7/libcef.dll"]) else { throw Failure.incompleteClient }
        // Validate every destination before changing anything; exclude symlink traversal.
        for name in resources {
            let destination = target.appendingPathComponent(name)
            guard destination.standardizedFileURL == destination.resolvingSymlinksInPath() else { throw Failure.incompleteClient }
        }
        let backup = prefix.appendingPathComponent("client-rollbacks/" + UUID().uuidString)
        try fm.createDirectory(at: backup, withIntermediateDirectories: true)
        for name in resources {
            let destination = target.appendingPathComponent(name), saved = backup.appendingPathComponent(name)
            if fm.fileExists(atPath: destination.path) {
                try fm.createDirectory(at: saved.deletingLastPathComponent(), withIntermediateDirectories: true)
                try fm.copyItem(at: destination, to: saved)
            }
        }
        var written: [String] = []
        var moved: [String] = []
        do {
            for name in resources {
                let destination = target.appendingPathComponent(name)
                try fm.createDirectory(at: destination.deletingLastPathComponent(), withIntermediateDirectories: true)
                written.append(name)
                try Data(contentsOf: source.appendingPathComponent(name)).write(to: destination, options: .atomic)
            }
            for folder in ["bin/cef/cef.win64", "bin/cef/cef.win7x64", "bin/cef/cef.win7.x64"] {
                let extra = target.appendingPathComponent(folder)
                if fm.fileExists(atPath: extra.path), !fm.fileExists(atPath: source.appendingPathComponent(folder).path) {
                    let saved = backup.appendingPathComponent(folder)
                    try fm.createDirectory(at: saved.deletingLastPathComponent(), withIntermediateDirectories: true)
                    try fm.moveItem(at: extra, to: saved)
                    moved.append(folder)
                }
            }
            guard IDeckRules.clientIssues(prefix: prefix).isEmpty else { throw Failure.incompleteClient }
        } catch {
            // Best-effort rollback after a failed write. Keep the complete public
            // backup even if low storage also prevents a rollback write.
            for name in written.reversed() {
                let destination = target.appendingPathComponent(name), saved = backup.appendingPathComponent(name)
                if fm.fileExists(atPath: saved.path) {
                    if let data = try? Data(contentsOf: saved) { try? data.write(to: destination, options: .atomic) }
                } else { try? fm.removeItem(at: destination) }
            }
            for folder in moved.reversed() {
                try? fm.moveItem(at: backup.appendingPathComponent(folder), to: target.appendingPathComponent(folder))
            }
            throw error
        }
        return backup
    }
    static func clientDirectory(prefix: URL, x86Client: Bool) -> String? {
        let drive = prefix.appendingPathComponent("drive_c")
        for relative in (x86Client ? ["Steam32BundleLab", "Steam32Lab"] : ["Program Files (x86)/Steam", "Program Files/Steam"]) {
            let root = drive.appendingPathComponent(relative)
            guard root.standardizedFileURL.path == root.resolvingSymlinksInPath().standardizedFileURL.path,
                  isPE(root.appendingPathComponent("steam.exe"), machine: x86Client ? 0x014c : 0x8664),
                  isPE(root.appendingPathComponent(x86Client ? "steamclient.dll" : "steamclient64.dll"), machine: x86Client ? 0x014c : 0x8664) else { continue }
            let hasCEF = (x86Client ? ["bin/cef/cef.win7"] : ["bin/cef/cef.win7x64", "bin/cef/cef.win64", "bin/cef"]).contains { folder in
                let cef = root.appendingPathComponent(folder)
                return isPE(cef.appendingPathComponent("steamwebhelper.exe"), machine: x86Client ? 0x014c : 0x8664) && isPE(cef.appendingPathComponent("libcef.dll"), machine: x86Client ? 0x014c : 0x8664)
            }
            guard hasCEF else { continue }
            return relative
        }
        return nil
    }
    static func prepare(prefix: URL, width: Int, height: Int, flag: String?, bundleID: String?, x86Client: Bool = false, bigPicture: Bool = false, bigPictureFlag: String? = nil, accountChooser: Bool = false, loginFirst: Bool = false, ratatanThreadTest: Bool = false, sourceCEFLayout: Bool = false, externalCrashpad: Bool = false, gpuAcceleration: Bool = false) throws -> Plan {
        guard allowed(flag: flag, bundleID: bundleID) else { throw Failure.disabled }
        guard !bigPicture || bigPictureFlag == "1" else { throw Failure.disabled }
        guard !ratatanThreadTest || (x86Client && !accountChooser && !loginFirst) else { throw Failure.disabled }
        guard !sourceCEFLayout || (!x86Client && prefix.lastPathComponent == "wine-steam64") else { throw Failure.disabled }
        guard !externalCrashpad || sourceCEFLayout else { throw Failure.disabled }
        guard !gpuAcceleration || (sourceCEFLayout && !x86Client && prefix.lastPathComponent == "wine-steam64") else { throw Failure.disabled }
        guard (640...3840).contains(width), (360...2160).contains(height) else { throw Failure.invalidSize }
        let drive = prefix.appendingPathComponent("drive_c")
        if let relative = clientDirectory(prefix: prefix, x86Client: x86Client) {
            let guardPresent = prefix.lastPathComponent == "wine-steam64" && relative == "Program Files/Steam"
                && isX64PE(drive.appendingPathComponent("iDeckCEF64Crashpad/config_guard.exe"))
            if externalCrashpad {
                guard guardPresent, isX64PE(drive.appendingPathComponent("iDeckCEF64Crashpad/crashpad_handler.exe")) else { throw Failure.incompleteProbe }
            }
            let plan = Plan(windowsDirectory: "C:\\" + relative.replacingOccurrences(of: "/", with: "\\"), width: width, height: height, bigPicture: bigPicture && !(accountChooser || loginFirst), accountChooser: accountChooser, frozenX86: x86Client, frozenSourceCEF: sourceCEFLayout, ratatanThreadTest: ratatanThreadTest, externalCrashpad: externalCrashpad, restoreCrashpadConfig: guardPresent, gpuAccelerated: gpuAcceleration)
            try plan.batch.write(to: drive.appendingPathComponent("madeira-steam-ui.cmd"), atomically: true, encoding: .utf8)
            return plan
        }
        throw Failure.incompleteClient
    }
    // Only categorical new-log evidence leaves the reader, never raw lines.
    static func milestones(in text: String) -> Set<String> {
        var found = Set<String>()
        if text.contains("ChromeMainDelegate") { found.insert("cef-initialization-reported") }
        if text.contains("BrowserReady") { found.insert("browser-ready-reported") }
        return found
    }
#endif
}

#if !IDECK_NATIVE_STEAM
enum IDeckCommand: String {
    case steamMenu = "menu", exitGame = "exit-game", changeAccount = "change-account", bigPicture = "big-picture"
}

enum IDeckOverlayPosition {
    static func center(size: CGSize, saved: CGPoint, left: CGFloat, top: CGFloat, right: CGFloat, bottom: CGFloat) -> CGPoint {
        let minX=left+32, minY=top+32
        let maxX=max(minX,size.width-right-32), maxY=max(minY,size.height-bottom-32)
        let candidate = saved.x >= 0 && saved.y >= 0 && saved.x.isFinite && saved.y.isFinite
            ? CGPoint(x:saved.x*size.width,y:saved.y*size.height) : CGPoint(x:maxX,y:minY)
        return CGPoint(x:min(maxX,max(minX,candidate.x)),y:min(maxY,max(minY,candidate.y)))
    }
}

// Observe only new categorical Steam login transitions; never export log payloads.
struct IDeckLoginObservation {
    let file: URL
    private var offset: UInt64 = 0
    private var identity: UInt64?
    private var partial = ""
    init(file: URL) {
        self.file = file
        let attributes = try? FileManager.default.attributesOfItem(atPath: file.path)
        offset = (attributes?[.size] as? NSNumber)?.uint64Value ?? 0
        identity = (attributes?[.systemFileNumber] as? NSNumber)?.uint64Value
    }
    mutating func succeeded() -> Bool {
        guard let attributes = try? FileManager.default.attributesOfItem(atPath: file.path),
              let handle = try? FileHandle(forReadingFrom: file) else { return false }
        defer { try? handle.close() }
        let size = (attributes[.size] as? NSNumber)?.uint64Value ?? 0
        let currentIdentity = (attributes[.systemFileNumber] as? NSNumber)?.uint64Value
        if size < offset || currentIdentity != identity { offset = 0; partial = "" }
        identity = currentIdentity
        do {
            try handle.seek(toOffset: offset)
            guard let data = try handle.read(upToCount: 16384), !data.isEmpty else { return false }
            offset += UInt64(data.count)
            let lines = (partial + String(decoding: data, as: UTF8.self)).components(separatedBy: "\n")
            partial = String((lines.last ?? "").suffix(8192))
            return lines.dropLast().contains { IDeckRules.loginSucceeded($0) }
        } catch { return false }
    }
}

// Foundation-only lifecycle policy, shared by the launcher and host checks.
enum IDeckRules {
    static func loginSucceeded(_ line: String) -> Bool {
        line.trimmingCharacters(in: .whitespacesAndNewlines).range(of:
            #"^\[\d{4}-\d{2}-\d{2} \d{2}:\d{2}:\d{2}\] \[ [A-Za-z]+ \] SetLoginState: Success - OK$"#,
            options: .regularExpression) != nil
    }
    static func shouldAutoStart(setup: Bool, ready: Bool, automatic: Bool, arguments: [String]) -> Bool {
        setup && ready && automatic && !arguments.contains { $0.hasPrefix("madeira-") }
    }
    static func runtimeReady(prefix: URL) -> Bool {
        FileManager.default.fileExists(atPath: prefix.appendingPathComponent("system.reg").path)
    }
    static let clientFiles = ["steam.exe", "steamclient.dll", "bin/cef/cef.win7/steamwebhelper.exe", "bin/cef/cef.win7/libcef.dll"]
    static func clientIssues(prefix: URL) -> [String] {
        let fm = FileManager.default
        let folders = ["Steam32BundleLab", "Steam32Lab"]
        let reports = folders.map { folder -> [String] in
            let root = prefix.appendingPathComponent("drive_c/" + folder)
            return clientFiles.compactMap { name in
                let file = root.appendingPathComponent(name)
                if !fm.fileExists(atPath: file.path) { return folder + "/" + name + ": missing" }
                if SteamUIExperiment.isX64PE(file) { return folder + "/" + name + ": unsupported 64-bit client update" }
                return SteamUIExperiment.isX86PE(file) ? nil : folder + "/" + name + ": invalid or unsafe file"
            }
        }
        if reports.contains(where: { $0.isEmpty }) { return [] }
        // Prefer the installed product client; avoid irrelevant missing fallback files.
        return fm.fileExists(atPath: prefix.appendingPathComponent("drive_c/Steam32BundleLab").path) ? reports[0] : reports[1]
    }
    static func steamClientReady(prefix: URL) -> Bool { SteamUIExperiment.clientDirectory(prefix: prefix, x86Client: true) != nil }
    static func clientReady(prefix: URL) -> Bool {
        runtimeReady(prefix: prefix) && steamClientReady(prefix: prefix)
    }
}
#endif

// Necessary capacity check, not a reservation or proof CEF will initialize.
struct IDeckAddressCapacity {
    let mapEnd: UInt64
    let freeBytes: UInt64
    var minMapGB: UInt64 = 48
    var minFreeGB: UInt64 = 8
    var allowsWindow: Bool {
        minMapGB <= UInt64.max >> 30 && minFreeGB <= (UInt64.max - (1 << 32)) >> 30
            && mapEnd >= minMapGB << 30 && freeBytes >= (1 << 32) + (minFreeGB << 30)
    }
    var detail: String {
        allowsWindow ? "A 4 GiB WoW64 window plus the configured margin fits the current free-VA total. Runtime reservation may still fail."
            : "Insufficient virtual address space for 32-bit Steam: \(freeBytes >> 20) MiB free; one child needs 4096 MiB plus \(minFreeGB) GiB headroom (minimum map \(minMapGB) GiB). This is address space, not free storage or physical RAM. Reopen iDeck and check again. This signing/device layout may be unsupported; do not lower the guard or reinstall Steam to bypass it."
    }
}

/// Reads only newly appended bytes, independently of the paused UI log tail.
struct IDeckStartupObservation {
    let file: URL
    private var offset: UInt64
    private var partial = ""
    init(file: URL) {
        self.file = file
        offset = (try? FileManager.default.attributesOfItem(atPath: file.path)[.size] as? NSNumber)?.uint64Value ?? 0
    }
    static func failedWindow(_ line: String) -> Bool {
        line.contains("[Wine child] BOOT FAILED at stage 'guest-window-reserve'")
            && line.contains("0xc0000017")
    }
    mutating func failed() -> Bool {
        guard let handle = try? FileHandle(forReadingFrom: file) else { return false }
        defer { try? handle.close() }
        guard let end = try? handle.seekToEnd() else { return false }
        if end < offset { offset = 0; partial = "" }
        guard end > offset else { return false }
        try? handle.seek(toOffset: offset)
        // Sequential bounded reads: never skip the failure between busy log tails.
        for _ in 0..<16 {
            guard let data = try? handle.read(upToCount: 65536), !data.isEmpty else { break }
            offset += UInt64(data.count)
            let lines = (partial + String(decoding: data, as: UTF8.self)).components(separatedBy: "\n")
            partial = String((lines.last ?? "").suffix(4096))
            if lines.dropLast().contains(where: Self.failedWindow) { return true }
        }
        return false
    }
}

// Observations, never a persisted "setup complete" flag, determine each checkmark.
enum IDeckPrerequisite: String, CaseIterable, Identifiable {
    case runtime, steam, signing, pairing, connection, jit, addressSpace
    var id: String { rawValue }
    var title: String {
        switch self {
        case .runtime: return "Local runtime"
        case .steam: return "Steam & browser files"
        case .signing: return "Development signing"
        case .pairing: return "JIT setup"
        case .connection: return "Device connection"
        case .jit: return "JIT for this session"
        case .addressSpace: return "32-bit address space"
        }
    }
}
struct IDeckPrerequisiteResult: Identifiable {
    enum Status { case unchecked, checking, passed, needsAction }
    let id: IDeckPrerequisite
    var status: Status
    var detail: String
}
#if !IDECK_NATIVE_STEAM
struct IDeckPreflight {
    let runtime: Bool
    let steam: Bool
    let signing: Bool?
    let builtIn: Bool
    let helper: Bool
    let paired: Bool
    let externalJIT: Bool
    let connection: Bool
    let jitReady: Bool
    let freshSession: Bool
    var capacity: IDeckAddressCapacity? = nil

    var results: [IDeckPrerequisiteResult] {
        func result(_ id: IDeckPrerequisite, _ passed: Bool, _ yes: String, _ no: String) -> IDeckPrerequisiteResult {
            .init(id: id, status: passed ? .passed : .needsAction, detail: passed ? yes : no)
        }
        let configured = jitReady || (builtIn && helper && paired)
        var rows = [
            result(.runtime, runtime, "The local Windows runtime is prepared.", "Prepare the local runtime first. Existing files are preserved."),
            result(.steam, steam, "Steam, steamclient, steamwebhelper and CEF are present with the correct architecture.", "Add a complete compatible Windows Steam client, including its browser files."),
            result(.signing, signing == true || jitReady, "This copy permits the debugging required by JIT.", signing == false ? "Re-sign with a development profile that allows debugging." : "Signing could not be verified. Enable JIT to verify this session."),
            result(.pairing, configured, jitReady ? "JIT is confirmed for this session." : "Built-in helper and a saved pairing file are present. Activation verifies the pairing.", builtIn ? (helper ? "Pair this device or import its pairing file in JIT setup." : "The built-in JIT helper is unavailable. Check JIT setup.") : (externalJIT ? "StikDebug is installed. Enable JIT to verify its external pairing." : "Install StikDebug or select Built-in StikJIT in JIT setup.")),
            result(.connection, connection || jitReady, connection ? "The device's local debug connection is reachable." : "JIT is already active; reconnect when enabling a new session.", "Connect LocalDevVPN, then check again."),
            result(.jit, jitReady && freshSession, "JIT is active and a fresh Steam session can start.", !freshSession ? "A session is active or has already used this app run. Reopen iDeck before a new launch." : "Enable JIT, return to iDeck, then check again.")
        ]
        rows.append(.init(id: .addressSpace, status: capacity?.allowsWindow == false ? .needsAction : .passed,
            detail: capacity?.detail ?? "Address-space snapshot unavailable; the runtime will check again. JIT alone does not prove a 32-bit child can start."))
        return rows
    }
    var canLaunch: Bool { results.allSatisfy { $0.status == .passed } }
}
#endif

// Product steps represent user actions. Runtime preparation is part of Steam
// installation; signing and address ownership remain mandatory automatic checks.
enum IDeckSetupStep: String, CaseIterable, Identifiable {
    case steam, connection, pairing, jit
    var id: String { rawValue }
    var title: String {
        switch self {
        case .steam: return "Install Steam"
#if IDECK_NATIVE_STEAM
        case .connection: return "Connect a local VPN"
#else
        case .connection: return "Connect LocalDevVPN"
#endif
        case .pairing: return "Pair this device"
        case .jit: return "Enable JIT"
        }
    }
}
struct IDeckSetupFlow {
    let checks: [IDeckPrerequisiteResult]
    var restartRequired = false
    func passed(_ id: IDeckPrerequisite) -> Bool { checks.first { $0.id == id }?.status == .passed }
    func complete(_ step: IDeckSetupStep) -> Bool {
        switch step {
        case .steam: return !restartRequired && passed(.runtime) && passed(.steam)
        case .connection: return passed(.connection)
        case .pairing: return passed(.pairing)
        case .jit: return passed(.jit)
        }
    }
    var next: IDeckSetupStep? { IDeckSetupStep.allCases.first { !complete($0) } }
    var automaticallyReady: Bool { passed(.signing) && passed(.addressSpace) }
    var launchReady: Bool {
        !restartRequired && IDeckPrerequisite.allCases.allSatisfy(passed)
    }
    func actionable(_ step: IDeckSetupStep) -> Bool {
        guard next == step, !restartRequired else { return false }
        // Never suggest enabling JIT past a known signing/address-layout failure.
        return step != .jit || automaticallyReady
    }
}

@MainActor
final class SteamUIEvidence {
#if !IDECK_NATIVE_STEAM
    static let shared = SteamUIEvidence()
    private var timer: Timer?
    private var offsets: [URL: UInt64] = [:]
    private var reported = Set<String>()
    private var ticks = 0
    private var firstPresent: UInt64 = 0
    private var sawRunning = false
    private var startup: IDeckStartupObservation?
    func start(prefix: URL, bigPicture: Bool = false) {
        timer?.invalidate(); offsets = [:]; reported = []; ticks = 0; sawRunning = false
        startup = IDeckStartupObservation(file: LogStore.shared.runtimeLogURL)
        firstPresent = winios_surface_present_count()
        for base in ["Program Files (x86)/Steam", "Program Files/Steam", "Steam32Lab", "Steam32BundleLab"] {
            for file in ["logs/cef_log.txt", "logs/webhelper.txt", "logs/console_log.txt"] {
                let url = prefix.appendingPathComponent("drive_c/" + base + "/" + file)
                let size = (try? FileManager.default.attributesOfItem(atPath: url.path)[.size] as? NSNumber)?.uint64Value ?? 0
                offsets[url] = size
            }
        }
        LogStore.shared.log(bigPicture ? "[steam-ui] experiment-begin genuine Big Picture; evidence excludes credential payloads" : "[steam-ui] experiment-begin login-only; evidence excludes credential payloads")
        timer = Timer.scheduledTimer(withTimeInterval: 1, repeats: true) { [weak self] _ in
            MainActor.assumeIsolated { self?.poll() }
        }
    }
    private func poll() {
        ticks += 1
        if startup?.failed() == true && reported.insert("guest-window-failed").inserted {
            // A child failure does not establish that Steam/the active game
            // failed. Keep it available in options without taking input away.
            // Required launch/preflight errors still use startupFailure.
            IDeckState.shared.runtimeNotice = "A 32-bit process could not start because its 4 GiB address window and required headroom were unavailable (STATUS_NO_MEMORY 0xc0000017). Steam or a 64-bit game may continue. If something did not open, inspect Runtime Diagnostics for the affected process. This notice does not establish that Steam or your game failed."
            LogStore.shared.log("[steam-ui] child-window-unavailable; recorded in iDeck options, not a session-failure verdict", level: .error)
        }
        let running = wine_process_is_running() != 0
        if running { sawRunning = true }
        for (url, offset) in Array(offsets) {
            guard let handle = try? FileHandle(forReadingFrom: url) else { continue }
            defer { try? handle.close() }
            guard let end = try? handle.seekToEnd() else { continue }
            let begin = end < offset ? 0 : offset
            guard end > begin else { continue }
            // Read a bounded tail; it is not a complete CEF trace or success oracle.
            try? handle.seek(toOffset: max(begin, end > 65536 ? end - 65536 : 0))
            if let bytes = try? handle.read(upToCount: 65536) {
                for event in SteamUIExperiment.milestones(in: String(decoding: bytes, as: UTF8.self)) where reported.insert(event).inserted {
                    LogStore.shared.log("[steam-ui] " + event)
                }
            }
            offsets[url] = end
        }
        if winios_surface_present_count() > firstPresent, reported.insert("host-surface-present").inserted {
            LogStore.shared.log("[steam-ui] host-surface-present (not proof of CEF content or interaction)")
        }
        if (sawRunning && !running) || ticks >= 600 {
            timer?.invalidate(); timer = nil
            LogStore.shared.log("[steam-ui] observation-ended running=\(running ? 1 : 0) seconds=\(ticks)")
        }
    }
#endif
}

// iDeck is an isolated product shell around the genuine local Steam runtime.
// Authentication remains entirely inside Valve's client and its existing prefix.
#if canImport(SwiftUI) && canImport(UIKit)
import Combine
import SwiftUI
import UIKit

#if !IDECK_NATIVE_STEAM
@MainActor final class IDeckState: ObservableObject {
    static let shared = IDeckState()
    private init() {
        // Present the new account entry once; subsequent auto-start remains opt-in.
        if !UserDefaults.standard.bool(forKey: "iDeckAccountLauncherV1") {
            autoStart = false
            UserDefaults.standard.set(false, forKey: "iDeckAutoStart")
            UserDefaults.standard.set(true, forKey: "iDeckAccountLauncherV1")
        }
    }
    static var enabled: Bool {
        SteamUIExperiment.enabled && MadeiraConfig.flag("MADEIRA_IDECK", fallback: Bundle.main.object(forInfoDictionaryKey: "IDeckEnabled") as? Bool == true)
    }
    @Published var running = false
    @Published var preparing = false
    @Published var error: String?
    @Published var startupFailure: String?
    @Published var runtimeNotice: String?
    @Published var menu = false
    var menuRect = CGRect.zero
    @Published var ready = false
    @Published var autoStart = UserDefaults.standard.object(forKey: "iDeckAutoStart") as? Bool ?? true {
        didSet { UserDefaults.standard.set(autoStart, forKey: "iDeckAutoStart") }
    }
    @Published private(set) var checkingPrerequisites = false
    @Published private(set) var lastChecked: Date?
    @Published private(set) var prerequisites = IDeckPrerequisite.allCases.map {
        IDeckPrerequisiteResult(id: $0, status: .unchecked, detail: "Not checked yet")
    }
    var prerequisitesPassed: Bool {
        !repairRequiresRestart && !checkingPrerequisites && prerequisites.allSatisfy { $0.status == .passed }
    }
    var bundledRuntimeAvailable: Bool {
        guard let root = Bundle.main.resourceURL else { return false }
        return ["aarch64-windows/cmd.exe", "aarch64-windows/explorer.exe", "i386-windows/ntdll.dll"]
            .allSatisfy { FileManager.default.fileExists(atPath: root.appendingPathComponent($0).path) }
            && SteamUIExperiment.isX64PE(root.appendingPathComponent("ideck-control.exe"))
    }
    var bundledSteamAvailable: Bool {
        guard let source = Bundle.main.resourceURL?.appendingPathComponent("Steam32OfficialClient") else { return false }
        return FileManager.default.fileExists(atPath: source.path)
    }
    private func preflight(connection: Bool) -> IDeckPreflight {
        let signing = SigningStatus.current
        let helper = Bundle.main.builtInPlugInsURL?.appendingPathComponent(MadeiraBuiltInJIT.helperFile)
        return IDeckPreflight(
            runtime: bundledRuntimeAvailable && IDeckRules.runtimeReady(prefix: prefix),
            steam: SteamUIExperiment.clientDirectory(prefix: prefix, x86Client: !SteamUIExperiment.steam64) != nil,
            signing: signing.known ? signing.debuggable : nil,
            builtIn: JITCoordinator.shared.resolvedMethod == .builtIn,
            helper: MadeiraBuiltInJIT.isAvailable && helper.map { FileManager.default.fileExists(atPath: $0.path) } == true,
            paired: JITPairingFileStore.isImported,
            externalJIT: StikJITHelper.isAvailable,
            connection: connection, jitReady: StikJITHelper.ready,
            freshSession: !repairRequiresRestart && !running && wine_process_is_running() == 0 && wineserver_is_running() == 0 && !StikJITHelper.poolTaken,
            capacity: SteamUIExperiment.steam64 ? nil : IDeckAddressSpace.current())
    }
    func checkPrerequisites() {
        guard !checkingPrerequisites, !preparing else { return }
        checkingPrerequisites = true
        prerequisites = IDeckPrerequisite.allCases.map { .init(id: $0, status: .unchecked, detail: "Waiting to check") }
        Task { @MainActor in
            var connection = false
            for (index, step) in IDeckPrerequisite.allCases.enumerated() {
                prerequisites[index] = .init(id: step, status: .checking, detail: "Checking…")
                await Task.yield()
                if step == .connection {
                    connection = await withCheckedContinuation { continuation in
                        LoopbackProbe.check { result in continuation.resume(returning: result.reachable) }
                    }
                }
                prerequisites[index] = preflight(connection: connection).results[index]
                if step == .runtime && !bundledRuntimeAvailable {
                    prerequisites[index].detail = "Runtime files are missing from this installation. Reinstall iDeck."
                }
            }
            // Re-evaluate together so a JIT handoff during a check cannot leave stale green rows.
            prerequisites = preflight(connection: connection).results
            if !bundledRuntimeAvailable {
                prerequisites[0].detail = "Runtime files are missing from this installation. Reinstall iDeck."
            }
            if !SteamUIExperiment.steam64 && !IDeckRules.steamClientReady(prefix: prefix) {
                prerequisites[1].detail = IDeckRules.clientIssues(prefix: prefix).joined(separator: "\n") + "\nInstall Steam below to prepare the complete Steam64 environment. Existing data is preserved."
            }
            if let relative = SteamUIExperiment.clientDirectory(prefix: prefix, x86Client: !SteamUIExperiment.steam64) {
                prerequisites[1].detail += " Selected client: drive_c/" + relative + "."
            }
            if SteamUIExperiment.steam64 {
                let owned = madeira_cef64_hold_state() == 1
                prerequisites[IDeckPrerequisite.allCases.firstIndex(of: .addressSpace)!] = .init(id: .addressSpace, status: owned ? .passed : .needsAction,
                    detail: owned ? "Steam64's native address reservations are held. Launch checks remain active." : "Steam64's required native address reservations are unavailable. Fully reopen after setup; use Return to previous environment if this device/signing layout is unsupported.")
            }
            refresh()
            lastChecked = Date()
            checkingPrerequisites = false
        }
    }
    var setupDone: Bool { UserDefaults.standard.bool(forKey: "iDeckSetupComplete") }
    var prefix: URL { SteamUIExperiment.runtimePrefix }
    func refresh() {
        ready = IDeckRules.runtimeReady(prefix: prefix) && SteamUIExperiment.clientDirectory(prefix: prefix, x86Client: !SteamUIExperiment.steam64) != nil
    }
    @Published var steam64Progress: Steam64Progress?
    @Published private(set) var steam64Committing = false
    private var steam64Task: Task<Void, Never>?
    var canManageEnvironment: Bool {
        !preparing && !running && !checkingPrerequisites && !repairRequiresRestart && wine_process_is_running() == 0 && wineserver_is_running() == 0 && !StikJITHelper.poolTaken
    }
    var canRestoreEnvironment: Bool {
        MadeiraConfig.documents.map { FileManager.default.fileExists(atPath: $0.appendingPathComponent(Steam64Profile.receiptName).path) } == true
    }
    func cancelSteam64Setup() { if !steam64Committing { steam64Task?.cancel() } }
    func installSteam64() {
        guard Self.enabled, canManageEnvironment, let documents = MadeiraConfig.documents, let config = MadeiraConfig.url else { return }
        preparing = true; self.error = nil
        let target = documents.appendingPathComponent("wine-steam64")
        let mapEnd = IDeckAddressSpace.current()?.mapEnd
        steam64Task = Task { @MainActor in
            defer { preparing = false; steam64Task = nil; steam64Committing = false; checkPrerequisites() }
            do {
                guard Steam64Profile.eligible(mapEnd: mapEnd) else { throw Steam64SetupError.unsupported }
                // Check all open components before seeding or downloading anything.
                try await Task.detached { try Steam64Components.validateRuntime(); try Steam64Components.validateBundle() }.value
                let previous = try Steam64Profile.read(config)
                steam64Progress = .init(phase: .checking)
                try await Task.detached(priority: .userInitiated) {
                    let fm = FileManager.default
                    guard target.standardizedFileURL == target.resolvingSymlinksInPath() else { throw Steam64InstallError.unsafePath }
                    if !fm.fileExists(atPath: target.appendingPathComponent("system.reg").path) {
                        guard let archive = Bundle.main.path(forResource: "prefix-template", ofType: "tar.gz") else { throw Steam64InstallError.runtime }
                        if fm.fileExists(atPath: target.path), !(try fm.contentsOfDirectory(atPath: target.path)).isEmpty { throw Steam64InstallError.runtime }
                        try fm.createDirectory(at: target, withIntermediateDirectories: true)
                        guard madeira_extract_prefix_tgz(archive, target.path) == 0 else { throw Steam64InstallError.runtime }
                    }
                }.value
                try Task.checkCancellation()
                _ = try await Steam64Installer.shared.run(prefix: target, cache: documents.appendingPathComponent("Steam64DownloadCache"), sessionInactive: {
                    await MainActor.run { !self.running && wine_process_is_running() == 0 && wineserver_is_running() == 0 && !StikJITHelper.poolTaken }
                }, progress: { value in await MainActor.run { if self.preparing && !self.steam64Committing { self.steam64Progress = value } } })
                try Task.checkCancellation()
                steam64Committing = true
                // Repair also restores an incomplete selected Steam64 profile. A retry
                // keeps the first pre-upgrade receipt, so rollback still selects legacy.
                try await Task.detached(priority: .userInitiated) {
                    try Steam64Profile.activate(config: config, expected: previous, mapEnd: mapEnd, prefix: target, catalog: Steam64Catalog.load())
                }.value
                autoStart = false
                UserDefaults.standard.set(true, forKey: "iDeckSetupComplete")
                repairRequiresRestart = true
                ready = false
                self.error = nil // The current install card now explains the required reopen.
            } catch is CancellationError {
                self.error = "Steam64 setup cancelled. Downloads can be resumed; the selected environment was not changed."
                steam64Progress = nil
            } catch { self.error = error.localizedDescription; steam64Progress = nil }
        }
    }
    func restorePreviousEnvironment() {
        guard canManageEnvironment, let config = MadeiraConfig.url else { return }
        do {
            try Steam64Profile.restore(config: config)
            autoStart = false; repairRequiresRestart = true; ready = false
            self.error = "Previous environment selected. Fully close and reopen iDeck before launching. Both environments and their data were kept."
        } catch { self.error = error.localizedDescription }
    }
    @Published private(set) var repairRequiresRestart = false
    var canRepairSteam: Bool {
        !SteamUIExperiment.steam64 && !preparing && !running && wine_process_is_running() == 0 && wineserver_is_running() == 0 && !StikJITHelper.poolTaken
    }
    func repairSteam() {
        guard Self.enabled, canRepairSteam else { return }
        preparing = true; error = nil
        let target = prefix
        let bundled = Bundle.main.resourceURL?.appendingPathComponent("Steam32OfficialClient")
        let imported = target.deletingLastPathComponent().appendingPathComponent("Steam32OfficialRepair")
        let source = [bundled, imported].compactMap { $0 }.first { root in
            IDeckRules.clientFiles.allSatisfy { SteamUIExperiment.isX86PE(root.appendingPathComponent($0)) }
        }
        guard let source else {
            error = "No compatible repair source is available. In Files, copy a complete compatible Windows Steam client to iDeck/Steam32OfficialRepair, then try Repair Steam files again. Do not delete wine or reinstall iDeck; your games and account data are preserved."
            preparing = false; return
        }
        let bundleID = Bundle.main.bundleIdentifier
        Task {
            do {
                _ = try await Task.detached(priority: .userInitiated) {
                    let client = target.appendingPathComponent("drive_c/Steam32BundleLab")
                    if FileManager.default.fileExists(atPath: client.path) {
                        return try SteamUIExperiment.restorePinnedX86(source: source, prefix: target, flag: "1", bundleID: bundleID)
                    }
                    try SteamUIExperiment.importBundledX86(source: source, prefix: target, flag: "1", bundleID: bundleID)
                    return client
                }.value
                guard IDeckRules.steamClientReady(prefix: target) else { throw SteamUIExperiment.Failure.incompleteClient }
                repairRequiresRestart = true
                autoStart = false
                error = "Steam files repaired. Account data, games and saves were preserved; replaced public files have a rollback copy. Close and reopen iDeck before enabling JIT or launching Steam."
                LogStore.shared.log("[ideck-repair] public client restored; reopen required; private data preserved")
            } catch {
                self.error = "Steam repair did not complete. Your account, games and saves were not removed. Check free storage and the repair source, then retry."
                LogStore.shared.log("[ideck-repair] failed; retry available", level: .error)
            }
            preparing = false
            checkPrerequisites()
        }
    }
    @Published var controlReady = false
    @Published var controlBusy = false
    @Published var controlStatus: String?
    @Published var accountSetup = false
    private var loginObservation: IDeckLoginObservation?
    private var loginConfirmed = false
    func beginLoginObservation(client: URL, enabled: Bool) {
        accountSetup = enabled; loginConfirmed = false
        loginObservation = enabled ? IDeckLoginObservation(file: client.appendingPathComponent("logs/steamui_login.txt")) : nil
    }
    private func advanceLogin() {
        guard accountSetup else { return }
        if loginObservation?.succeeded() == true {
            loginConfirmed = true
            LogStore.shared.log("[ideck-account] Steam reported Success/OK; no account payload recorded")
        }
        if loginConfirmed && controlReady && !controlBusy {
            command(.bigPicture)
            if controlBusy { accountSetup = false; loginObservation = nil; loginConfirmed = false }
        }
    }
    private var controlTimer: Timer?
    private var requestID: String?
    private var requestedAt = Date.distantPast
    func installControl() throws {
        guard let source=Bundle.main.resourceURL?.appendingPathComponent("ideck-control.exe"), SteamUIExperiment.isX64PE(source) else {
            throw NSError(domain:"iDeck",code:10,userInfo:[NSLocalizedDescriptionKey:"iDeck control helper is missing from this build."])
        }
        let drive=prefix.appendingPathComponent("drive_c")
        try Data(contentsOf:source).write(to:drive.appendingPathComponent("ideck-control.exe"),options:.atomic)
        for name in ["ideck-command.txt","ideck-command-result.txt","ideck-focus-status.txt","ideck-input-status.txt","ideck-control-build.txt"] { try? FileManager.default.removeItem(at:drive.appendingPathComponent(name)) }
        controlReady=false;controlBusy=false;requestID=nil;controlStatus=nil
    }
    func observeControl() {
        controlTimer?.invalidate()
        controlTimer=Timer.scheduledTimer(withTimeInterval:0.25,repeats:true) { [weak self] _ in
            MainActor.assumeIsolated { self?.pollControl() }
        }
    }
    func command(_ action: IDeckCommand) {
        guard Self.enabled, running, controlReady, !controlBusy else { return }
        let id=UUID().uuidString.lowercased()
        do {
            try Data("\(id) \(action.rawValue)\n".utf8).write(to:prefix.appendingPathComponent("drive_c/ideck-command.txt"),options:.atomic)
            requestID=id;requestedAt=Date();controlBusy=true;controlStatus="Sending to Steam…";menu=false
        } catch { controlStatus="Could not send the Steam action." }
    }
    private func pollControl() {
        defer { advanceLogin() }
        if controlBusy && Date().timeIntervalSince(requestedAt)>30 {
            controlBusy=false;requestID=nil;controlStatus="Steam did not confirm the action."
        }
        let file=prefix.appendingPathComponent("drive_c/ideck-command-result.txt")
        if let data=try? Data(contentsOf:file), data.count<=128 {
            let fields=String(decoding:data,as:UTF8.self).split(whereSeparator: { $0.isWhitespace })
            if fields.count==2 {
                if fields[0]=="ready" && fields[1]=="ready" { controlReady=true }
                if let id=requestID, fields[0]==id {
                    let result=String(fields[1])
                    switch result {
                    case "close-requested": controlStatus="Closing game. Confirm any save prompt in the game.";return
                    case "menu-requested", "big-picture-requested": controlStatus=nil
                    case "account-ui-requested": controlStatus="Choose your account in Steam. iDeck never enters credentials."
                    case "returned-to-steam": controlStatus=nil
                    case "steam-window-focused": controlStatus=nil
                    case "steam-focus-pending": controlStatus="Steam is open but could not take focus. Tap its window or open Steam menu."
                    case "steam-window-unresponsive": controlStatus="Steam’s window is not responding after the game closed. Check Runtime Diagnostics before restarting."
                    case "no-game": controlStatus="No running Steam game window was found."
                    case "multiple-games": controlStatus="Focus the game you want to close, then try again."
                    case "game-close-pending": controlStatus="The game is still open. Confirm its save/exit prompt."
                    case "steam-window-unavailable": controlStatus="Steam’s window is not ready yet."
                    case "busy": controlStatus="A game exit is already pending."
                    default: controlStatus="Steam could not complete this action."
                    }
                    controlBusy=false;requestID=nil
                }
            }
        }
        if controlBusy && Date().timeIntervalSince(requestedAt)>30 {
            controlBusy=false;requestID=nil;controlStatus="Steam did not confirm the action."
        }
    }
    func prepare() {
        guard Self.enabled, !preparing, !running, wine_process_is_running() == 0 else { return }
        preparing = true; error = nil
        let target = prefix
        Task {
            do {
                try await Task.detached(priority: .userInitiated) {
                    let fm = FileManager.default
                    if !fm.fileExists(atPath: target.appendingPathComponent("system.reg").path) {
                        guard let archive = Bundle.main.path(forResource: "prefix-template", ofType: "tar.gz") else {
                            throw NSError(domain: "iDeck", code: 1, userInfo: [NSLocalizedDescriptionKey: "The runtime template is missing from this build."])
                        }
                        // Never extract over an existing prefix with user data.
                        if fm.fileExists(atPath: target.path), !(try fm.contentsOfDirectory(atPath: target.path)).isEmpty {
                            throw NSError(domain: "iDeck", code: 2, userInfo: [NSLocalizedDescriptionKey: "An incomplete runtime exists. It has been preserved; use diagnostics before repairing it."])
                        }
                        try fm.createDirectory(at: target, withIntermediateDirectories: true)
                        guard madeira_extract_prefix_tgz(archive, target.path) == 0 else {
                            throw NSError(domain: "iDeck", code: 3, userInfo: [NSLocalizedDescriptionKey: "Runtime preparation failed. Your files have been preserved."])
                        }
                    }
                    if !IDeckRules.steamClientReady(prefix: target),
                       let source = Bundle.main.resourceURL?.appendingPathComponent("Steam32OfficialClient"), fm.fileExists(atPath: source.path) {
                        try SteamUIExperiment.importBundledX86(source: source, prefix: target,
                            flag: MadeiraConfig.get(SteamUIExperiment.flag) ?? "1", bundleID: Bundle.main.bundleIdentifier)
                    }
                }.value
                for (key, value) in [SteamUIExperiment.flag: "1", SteamUIExperiment.bigPictureFlag: "1",
                    "env.MADEIRA_GDI_SHARED_SECTION": "1", "env.MADEIRA_STEAM_UI_ALLOW_CRASHPAD": "1",
                    "env.MADEIRA_STEAM_UI_STRICT_RESERVATIONS": "1", "env.MADEIRA_FRONTEND": "0",
                    "env.MADEIRA_CONTROLS_XBOX_DEFAULT": "1", "pool-split": "1", "pool-low": "1"] {
                    guard MadeiraConfig.set(key, value) else {
                        throw NSError(domain: "iDeck", code: 5, userInfo: [NSLocalizedDescriptionKey: "Could not save runtime settings."])
                    }
                }
                refresh()
                if ready { UserDefaults.standard.set(true, forKey: "iDeckSetupComplete") }
            } catch { self.error = error.localizedDescription }
            preparing = false
            checkPrerequisites()
        }
    }
}

#endif

// Both runtimes use the same setup steps, permission gates, navigation and controls.
struct IDeckLauncher: View {
#if IDECK_NATIVE_STEAM
    @StateObject private var state = NativeLauncherState()
    @State private var showDiagnostics = false
    private var pairingActive: Bool { state.pairingActive }
    private var enablingJIT: Bool { state.enabling }
    private var busy: Bool { state.busy }
    private var commands: PassthroughSubject<String, Never> { state.commands }
    private func start() { state.launch() }
    private func diagnostics() { showDiagnostics = true }
#else
    let start: () -> Void
    let account: () -> Void
    let setupJIT: () -> Void
    let enableJIT: () -> Void
    let diagnostics: () -> Void
    @ObservedObject private var state = IDeckState.shared
    @ObservedObject private var jit = JITCoordinator.shared
    @ObservedObject private var pairing = OnDevicePairing.shared
    @Environment(\.scenePhase) private var scenePhase
    private var pairingActive: Bool { pairing.active }
    private var enablingJIT: Bool { jit.busy }
    private var commands: PassthroughSubject<String, Never> { LibraryController.shared.commands }
    private var busy: Bool { state.checkingPrerequisites || state.preparing || jit.busy || pairing.active }
#endif
    @State private var selection = 0
    @State private var showAdvanced = false

    private var flow: IDeckSetupFlow { .init(checks: state.prerequisites, restartRequired: state.repairRequiresRestart) }
    private var launchEnabled: Bool { state.prerequisitesPassed && flow.launchReady && !busy }
    private func canAct(_ step: IDeckSetupStep) -> Bool {
        guard !busy, flow.actionable(step) else { return false }
#if !IDECK_NATIVE_STEAM
        if step == .steam { return state.canManageEnvironment }
        if step == .jit { return !state.running && wine_process_is_running() == 0 && wineserver_is_running() == 0 && !StikJITHelper.poolTaken }
#endif
        return true
    }
    private func act(_ step: IDeckSetupStep) {
        guard canAct(step) else { return }
#if IDECK_NATIVE_STEAM
        state.perform(step)
#else
        switch step {
        case .steam: state.installSteam64()
        case .connection: LocalDevVPN.open()
        case .pairing:
            if OnDevicePairing.isSupported { pairing.start() }
            else { setupJIT() }
        case .jit: enableJIT()
        }
#endif
    }
    private func actionTitle(_ step: IDeckSetupStep) -> String {
        switch step {
#if IDECK_NATIVE_STEAM
        case .steam: return "Install Steam"
        case .connection: return "Set up local VPN"
        case .pairing: return "Pair in iDeck"
#else
        case .steam: return SteamUIExperiment.steam64 ? "Install / Repair Steam64" : "Install Steam64"
        case .connection: return LocalDevVPN.actionTitle
        case .pairing: return OnDevicePairing.isSupported ? "Pair in iDeck" : "Import pairing file"
#endif
        case .jit: return "Enable JIT"
        }
    }
    private func description(_ step: IDeckSetupStep) -> String {
        switch step {
        case .steam:
            if state.repairRequiresRestart { return "Steam is installed. Fully close iDeck in the app switcher, then reopen it to continue." }
            if flow.complete(step) { return "Steam and its browser are ready." }
            return "Downloads Steam and its browser from Valve and prepares the local runtime automatically. Keep iDeck open. Existing accounts, games and saves are preserved."
        case .connection:
            if flow.complete(step) { return "The device connection is ready." }
#if IDECK_NATIVE_STEAM
            return "Use WireGuard on Wi-Fi, Clash Mi, Clash Meta or an existing LocalDevVPN installation for pairing and JIT."
#else
            return "Open LocalDevVPN, tap Connect, then return here. This connection is needed to enable JIT."
#endif
        case .pairing:
            if flow.complete(step) { return "Pairing is ready. You normally only do this once." }
#if IDECK_NATIVE_STEAM
            return "Tap Pair in iDeck and allow local network access if asked. In Settings › Privacy & Security › Developer Mode, tap Pair with iDeck, then return here."
#else
            if OnDevicePairing.isSupported { return "Tap Pair in iDeck, then follow the instructions below. In iOS Settings, the pairing host is named Madeira." }
            return "On-device pairing needs iOS 27. Import this device’s pairing file through JIT setup."
#endif
        case .jit:
            return flow.complete(step) ? "JIT is active for this app session." : "Enable JIT, then return to iDeck. Repeat this after fully closing the app."
        }
    }
    private func accept() {
        switch selection {
        case 0: state.checkPrerequisites()
        case 1...4: act(IDeckSetupStep.allCases[selection - 1])
        case 5: if launchEnabled { start() }
        case 6: showAdvanced.toggle()
        default: break
        }
    }
    private func stepRow(_ step: IDeckSetupStep, number: Int) -> some View {
        let done = flow.complete(step)
        let current = flow.next == step
        return HStack(alignment: .top, spacing: 14) {
            VStack(spacing: 6) {
                Group {
                    if done { Image(systemName: "checkmark.circle.fill").foregroundStyle(.green) }
                    else if (step == .steam && state.preparing) || (step == .jit && enablingJIT) || (step == .pairing && pairingActive) { ProgressView() }
                    else { Text("\(number)").font(.headline).frame(width: 30, height: 30)
                            .background(current ? Color.accentColor.opacity(0.15) : Color.secondary.opacity(0.1), in: Circle()) }
                }.font(.title2).frame(width: 32, height: 32).accessibilityHidden(true)
                if number < IDeckSetupStep.allCases.count {
                    Rectangle().fill(done ? Color.green.opacity(0.4) : Color.secondary.opacity(0.2))
                        .frame(width: 2).frame(minHeight: done ? 22 : 52)
                }
            }
            VStack(alignment: .leading, spacing: 10) {
                HStack {
                    Text(step.title).font(.headline)
                    Spacer()
                    if done { Text("Done").font(.caption).foregroundStyle(.green) }
                    else if current { Text("Next").font(.caption).foregroundStyle(.tint) }
                }
                Text(description(step)).font(.subheadline).foregroundStyle(.secondary).fixedSize(horizontal: false, vertical: true)
#if IDECK_NATIVE_STEAM
                if step == .connection && (done || !current) {
                    Button("VPN profiles") { state.prepareVPNProfiles() }
                        .buttonStyle(.bordered).disabled(state.busy)
                }
                if step == .steam && state.preparing {
                    ProgressView(value: state.progress)
                    Button("Cancel installation") { state.cancelInstall() }.font(.caption)
                }
                if current, let status = state.status { Text(status).font(.caption).foregroundStyle(.secondary) }
                if current, let error = state.error {
                    Text(error).font(.subheadline).foregroundStyle(.orange).fixedSize(horizontal: false, vertical: true)
                }
#else
                if step == .steam && state.preparing, let progress = state.steam64Progress {
                    if let fraction = progress.fraction { ProgressView(value: fraction) }
                    Text(state.steam64Committing ? "Verifying Steam64 and saving selection…" : progress.phase.rawValue).font(.caption)
                    if !state.steam64Committing { Button("Cancel installation") { state.cancelSteam64Setup() }.font(.caption) }
                }
                if step == .pairing && (pairing.active || !done) { OnDevicePairingPanel() }
                if current && step == .jit {
                    if let message = jit.status { Text(message).font(.caption).foregroundStyle(.secondary) }
                    if let error = jit.error { Text(error).font(.caption).foregroundStyle(.orange) }
                }
#endif
                if current && !done && !state.repairRequiresRestart && !(step == .pairing && pairingActive) {
                    Button(actionTitle(step)) { act(step) }
                        .buttonStyle(.borderedProminent).disabled(!canAct(step))
                }
            }.padding(.bottom, done ? 12 : 24)
        }
        .padding(12)
        .background(selection == number ? Color.accentColor.opacity(0.08) : Color.clear, in: RoundedRectangle(cornerRadius: 14))
        .id(number)
        .accessibilityElement(children: .contain)
    }
    private var automaticChecks: some View {
        VStack(alignment: .leading, spacing: 8) {
            HStack {
                if state.checkingPrerequisites { ProgressView() }
                Image(systemName: flow.automaticallyReady ? "checkmark.shield.fill" : "shield.lefthalf.filled")
                    .foregroundStyle(flow.automaticallyReady ? Color.green : Color.secondary)
                Text(state.checkingPrerequisites ? "Checking this device…" : "Automatic device checks").font(.subheadline.weight(.semibold))
                Spacer()
                Button("Check again") { state.checkPrerequisites() }.font(.caption).disabled(busy)
            }
            ForEach(state.prerequisites.filter { [.signing, .addressSpace].contains($0.id) && $0.status == .needsAction }) { row in
                Text(row.detail).font(.caption).foregroundStyle(.orange).fixedSize(horizontal: false, vertical: true)
            }
        }.padding(14).background(.background, in: RoundedRectangle(cornerRadius: 14)).id(0)
    }
    private var advancedOptions: some View {
        DisclosureGroup("Advanced options", isExpanded: $showAdvanced) {
            VStack(alignment: .leading, spacing: 12) {
#if IDECK_NATIVE_STEAM
                Text("Sign in or change accounts inside Steam.").font(.caption).foregroundStyle(.secondary)
#else
                Text(SteamUIExperiment.steam64 ? "Steam 64-bit · experimental" : "Steam 32-bit · legacy").font(.caption).foregroundStyle(.secondary)
                Button("JIT settings / Import pairing file", action: setupJIT).disabled(busy)
                Button("Verify / Repair Steam64") { state.installSteam64() }.disabled(!state.canManageEnvironment || busy)
                if state.canRestoreEnvironment {
                    Button("Return to previous environment") { state.restorePreviousEnvironment() }.disabled(!state.canManageEnvironment || busy)
                }
                if !SteamUIExperiment.steam64 && state.ready {
                    Button("Repair legacy Steam32 files") { state.repairSteam() }.disabled(!state.canRepairSteam || busy)
                }
                Button("Sign in / Change Steam account", action: account).disabled(!launchEnabled)
#endif
                Toggle("Open Big Picture automatically next time", isOn: $state.autoStart)
                Button("Runtime diagnostics", action: diagnostics).disabled(busy)
            }.buttonStyle(.bordered).padding(.top, 12)
        }.id(6)
    }
    var body: some View {
        ScrollViewReader { proxy in
            ScrollView {
                VStack(alignment: .leading, spacing: 20) {
                    HStack(spacing: 14) {
                        Image(systemName: "gamecontroller.fill").font(.largeTitle).foregroundStyle(.cyan)
                        VStack(alignment: .leading, spacing: 4) {
                            Text("iDeck").font(.largeTitle.bold())
                            Text("Your Steam library. On your iPhone.").foregroundStyle(.secondary)
                        }
                    }
                    Text("Set up and play").font(.title2.bold())
                    Text("Follow the highlighted step. iDeck checks the rest automatically.").font(.subheadline).foregroundStyle(.secondary)
                    automaticChecks
                    VStack(spacing: 0) {
                        ForEach(Array(IDeckSetupStep.allCases.enumerated()), id: \.element.id) { index, step in stepRow(step, number: index + 1) }
                    }
#if IDECK_NATIVE_STEAM
                    if flow.next == nil, let error = state.error {
                        Text(error).foregroundStyle(.orange).font(.subheadline).fixedSize(horizontal: false, vertical: true)
                    }
                    if flow.next == nil, let status = state.status {
                        HStack {
                            if state.launching { ProgressView() }
                            Text(status).font(.subheadline)
                        }
                    }
#else
                    if let error = state.error { Text(error).foregroundStyle(.orange).font(.subheadline).fixedSize(horizontal: false, vertical: true) }
#endif
                    Button(action: start) {
                        Label("Launch Steam Big Picture", systemImage: "play.fill").font(.headline).frame(maxWidth: .infinity).padding(12)
                    }.buttonStyle(.borderedProminent).disabled(!launchEnabled).id(5)
#if IDECK_NATIVE_STEAM
                    Text("Sign in inside Steam when it opens. Use a controller or touch to navigate.")
                        .font(.caption).foregroundStyle(.secondary)
                    advancedOptions
#else
                    Text("Sign in inside Steam when it opens. A controller, direct touch and the floating menu are available after launch.")
                        .font(.caption).foregroundStyle(.secondary)
                    advancedOptions
                    Text("Powered by Madeira · Genuine Windows Steam · Experimental compatibility")
                        .font(.caption).foregroundStyle(.secondary)
#endif
                }.padding(24).padding(.bottom, 48).frame(maxWidth: 660).frame(maxWidth: .infinity)
            }.background(Color(.systemGroupedBackground))
            .onChange(of: selection) { _, value in withAnimation { proxy.scrollTo(value, anchor: .center) } }
        }
#if IDECK_NATIVE_STEAM
        .sheet(isPresented: $showDiagnostics) {
            NativeDiagnostics(state: state).presentationCompactAdaptation(.none)
        }
        .sheet(isPresented: $state.showingConnection) {
            NativeConnectionSetup(state: state).presentationCompactAdaptation(.none)
        }
        .onAppear { state.appear() }
        .onDisappear { state.disappear() }
#else
        .onAppear { state.checkPrerequisites(); LibraryController.shared.configure(enabled: true, ownsInput: true) }
        .onChange(of: scenePhase) { _, phase in if phase == .active { state.checkPrerequisites() } }
        .onChange(of: jit.busy) { _, busy in if !busy { state.checkPrerequisites() } }
#endif
        .onChange(of: state.lastChecked) { _, _ in
            // Scroll only after the complete scan; intermediate unchecked rows
            // must not pull the user back to the first card while pairing.
            selection = flow.next.flatMap { IDeckSetupStep.allCases.firstIndex(of: $0) }.map { $0 + 1 } ?? 5
        }
#if !IDECK_NATIVE_STEAM
        .onChange(of: pairing.phase) { _, phase in
            if case .paired = phase { state.checkPrerequisites() }
            else if pairing.active { selection = 3 }
        }
        .onDisappear { LibraryController.shared.configure(enabled: true, ownsInput: false) }
#endif
        .onReceive(commands) { command in
#if IDECK_NATIVE_STEAM
            guard !state.showingConnection else { return }
            if showDiagnostics {
                if command == "back" { showDiagnostics = false }
                return
            }
            guard !busy else { return }
            if command == "back" { showAdvanced = false }
#else
            guard !pairing.active, !jit.showSetup else { return }
#endif
            if command == "up" { selection = max(0, selection - 1) }
            if command == "down" { selection = min(6, selection + 1) }
            if command == "accept" { accept() }
        }
    }
}

#if !IDECK_NATIVE_STEAM
struct IDeckHUD: View {
    @ObservedObject private var state = IDeckState.shared
    @ObservedObject private var controls = TouchControlsModel.shared
    @State private var showSettings = false
    @State private var confirmExit = false
    @State private var selection = 0
    @State private var dragBase: CGPoint?
    @State private var drag = CGSize.zero
    @AppStorage("iDeckHUDx") private var savedX = -1.0
    @AppStorage("iDeckHUDy") private var savedY = -1.0
    private let labels=["Keyboard","Virtual controller","Arrange controls","Steam menu","Exit game → Steam","Auto-start","Settings","Done"]
    private func keyboard() { state.menu=false;MetalBackedView.toggleKeyboard() }
    private func activate() {
        switch selection {
        case 0: keyboard()
        case 1: controls.visible.toggle()
        case 2: controls.visible=true;controls.editing=true;state.menu=false
        case 3: state.command(state.accountSetup ? .bigPicture : .steamMenu)
        case 4: confirmExit=true
        case 5: state.autoStart.toggle()
        case 6: showSettings=true
        default: state.menu=false
        }
    }
    var body: some View {
        GeometryReader { geo in
            let insets=geo.safeAreaInsets
            let resting=IDeckOverlayPosition.center(size:geo.size,saved:CGPoint(x:savedX,y:savedY),left:insets.leading,top:insets.top,right:insets.trailing,bottom:insets.bottom)
            let current=dragBase.map { CGPoint(x:$0.x+drag.width,y:$0.y+drag.height) } ?? resting
            ZStack(alignment:.topTrailing) {
                if state.menu {
                    Color.black.opacity(0.65).ignoresSafeArea().onTapGesture { state.menu=false }
                    ScrollViewReader { reader in
                        ScrollView {
                            VStack(alignment:.leading,spacing:14) {
                                HStack { Text("iDeck").font(.title2.bold());Spacer();Button("Done") { state.menu=false } }
                                ForEach(Array(labels.enumerated()),id:\.offset) { index,label in
                                    Button {
                                        selection=index;activate()
                                    } label: {
                                        HStack { Text(index==3 && state.accountSetup ? "Enter Big Picture" : label);Spacer();
                                            if index==1 { Image(systemName:controls.visible ? "checkmark.circle.fill":"circle") }
                                            if index==5 { Image(systemName:state.autoStart ? "checkmark.circle.fill":"circle") }
                                        }.frame(maxWidth:.infinity,alignment:.leading).padding(9)
                                            .background(selection==index ? Color.cyan.opacity(0.18):Color.clear,in:RoundedRectangle(cornerRadius:8))
                                    }.id(index).disabled((3...4).contains(index) && (!state.controlReady || state.controlBusy))
                                }
                                if !state.controlReady { Text("Connecting Steam controls…").font(.caption) }
                                if let message=state.controlStatus { Text(message).font(.caption).foregroundStyle(.secondary) }
                                if let notice=state.runtimeNotice {
                                    VStack(alignment:.leading,spacing:5) {
                                        Label("Runtime diagnostics",systemImage:"info.circle").font(.caption.bold())
                                        Text(notice).font(.caption).foregroundStyle(.secondary)
                                    }.accessibilityElement(children:.combine)
                                }
                            }.padding(20)
                        }.frame(width:min(390,max(240,geo.size.width-32)),height:min(560,max(180,geo.size.height-insets.top-insets.bottom-24)))
                            .background(.regularMaterial,in:RoundedRectangle(cornerRadius:24))
                            .padding(.top,max(insets.top,12)).padding(.trailing,max(insets.trailing,12))
                            .onChange(of:selection) { _,value in reader.scrollTo(value,anchor:.center) }
                    }
                } else {
                    Button { state.menu=true } label: {
                        Image(systemName:"line.3.horizontal").font(.title3.bold()).frame(width:48,height:48)
                    }.buttonStyle(.plain).background(.regularMaterial,in:Circle())
                        .accessibilityLabel("iDeck options — drag to move")
                        .onGeometryChange(for:CGRect.self) { $0.frame(in:.global) } action: { state.menuRect=$0 }
                        .highPriorityGesture(DragGesture(minimumDistance:8).onChanged { value in
                            if dragBase==nil { dragBase=resting };drag=value.translation
                        }.onEnded { value in
                            let origin=dragBase ?? resting
                            let point=CGPoint(x:origin.x+value.translation.width,y:origin.y+value.translation.height)
                            let clamped=IDeckOverlayPosition.center(size:geo.size,saved:CGPoint(x:point.x/max(1,geo.size.width),y:point.y/max(1,geo.size.height)),left:insets.leading,top:insets.top,right:insets.trailing,bottom:insets.bottom)
                            savedX=clamped.x/max(1,geo.size.width);savedY=clamped.y/max(1,geo.size.height);dragBase=nil;drag = .zero
                        })
                        .position(current)
                }
            }.frame(width:geo.size.width,height:geo.size.height,alignment:.topTrailing)
        }.preferredColorScheme(.dark)
        .onAppear { LibraryController.shared.configure(enabled:true,ownsInput:state.menu) }
        .onChange(of:state.menu) { _,open in LibraryController.shared.configure(enabled:true,ownsInput:open) }
        .onChange(of:controls.visible) { _,visible in
            if visible && !controls.controls.contains(where: { $0.action.padName.map(TouchPadAction.supported) ?? false }) {
                ControlPresetsModel.shared.load(ControlPresetLayout.xboxID,screen:ControlPresetsModel.currentScreen(),reason:"ideck-controller-overlay")
            }
        }
        .confirmationDialog("Exit the running game and return to Steam?",isPresented:$confirmExit,titleVisibility:.visible) {
            Button("Exit game",role:.destructive) { state.command(.exitGame) }
        } message: { Text("The game receives a normal close request. Confirm any save prompt inside the game.") }
        .sheet(isPresented:$showSettings) { AllSettingsView() }
        .onReceive(LibraryController.shared.commands) { command in
            if command=="menu" { state.menu.toggle() }
            if command=="back" { state.menu=false }
            if state.menu && !showSettings {
                if command=="up" { selection=max(0,selection-1) }
                if command=="down" { selection=min(labels.count-1,selection+1) }
                if command=="accept" { activate() }
            }
        }
    }
}

#endif
#endif
