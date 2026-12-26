#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception
"""Exercise retained-viewer log routing with Swift and private temporary files."""
from pathlib import Path
import subprocess
import sys
import tempfile

source = Path(sys.argv[1]).read_text()
docs = 'FileManager.default.urls(for: .documentDirectory, in: .userDomainMask).first!'
assert source.count(docs) == 1 and source.count('Bundle.main.bundleIdentifier') == 1
source = source.replace(docs, 'URL(fileURLWithPath: CommandLine.arguments[1])')
source = source.replace('Bundle.main.bundleIdentifier', 'CommandLine.arguments[2]')
harness = """
typealias Sink = (UnsafePointer<CChar>?) -> Void
var ui: Sink?, jit: Sink?
var parses = 0, tails = 0
func wine_set_ui_log_callback(_ f: @escaping Sink) { ui = f }
func jit_set_log_callback(_ f: @escaping Sink) { jit = f }
enum MadeiraConfig { static func flag(_ key: String) -> Bool { false } }
enum DeviceLoadDiagnostics { static func thermalName(_ s: ProcessInfo.ThermalState) -> String { "" } }
struct LogTail {
    init(path: String, callback: @escaping (String) -> Void) {}
    func start() { tails += 1 }
    func setDisplayPaused(_ b: Bool) {}
}
enum LogPattern {
    static func canonicalize(_ s: String) -> (String, LogStore.LogEntry.Level) {
        parses += 1
        return (s, .info)
    }
}
let display = CommandLine.arguments[3] == "yes"
let store = LogStore.shared
precondition((ui != nil) == display && tails == (display ? 1 : 0))
precondition(jit != nil)
store.setDisplayActive(true)
store.log("swift-file")
"jit-file".withCString { jit!($0) }
"wine-ui".withCString { ui?($0) }
let contents = try String(contentsOf: store.runtimeLogURL, encoding: .utf8)
precondition(contents.contains("swift-file") && contents.contains("jit-file"))
precondition(parses == (display ? 3 : 0))
"""
with tempfile.TemporaryDirectory(dir=sys.argv[2]) as tmp:
    root = Path(tmp)
    main = root / 'main.swift'
    main.write_text(source + '\n' + harness)
    flag = 'linux-steam-retained-frontend'
    lab = 'com.kuschqin.ideck.freshtest'
    variants = [
        ('normal', [], False),
        ('lookup', ['IDECK_LAB_WINE_LOOKUP'], True),
        ('sdk', ['IDECK_LAB_SDK_FIRST'], False),
        ('original', ['IDECK_LAB_ORIGINAL_TITLE'], False),
        ('title', ['IDECK_LAB_SDK_FIRST', 'IDECK_LAB_POOL_ADMISSION',
                   'IDECK_LAB_STEAM_CLIENT64_PATH', 'IDECK_LAB_ORIGINAL_TITLE',
                   'IDECK_LAB_TITLE_SPAN', 'IDECK_LAB_PLAY_RETIREMENT'], True),
    ]
    for name, flags, retained in variants:
        options = [arg for value in flags for arg in ('-D', value)]
        exe = root / name
        subprocess.run(['xcrun', 'swiftc', '-module-cache-path', root / 'cache', *options, main, '-o', exe], check=True, timeout=100)
        for bundle, args in [(lab, []), (lab, [flag]), ('other', [flag])]:
            hide = retained and bundle == lab and args == [flag]
            subprocess.run([exe, root, bundle, 'no' if hide else 'yes', *args], check=True, timeout=10)
print('15 log routing cases passed')
