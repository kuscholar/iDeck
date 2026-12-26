#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception
"""Run the original-title preparation method with controlled Mach results."""
import subprocess
import sys
from pathlib import Path

out = Path(sys.argv[1])
out.mkdir(mode=0o700)
source = (Path(__file__).resolve().parents[1] / "tests/LabTitleClient.swift").read_text()
start = source.index("    private enum WindowStatus:")
body = source[start:source.index("    #endif", start)]
assert source.index("let state = prepareExecutableWindow()") < source.index("attempted = true")
assert source.index("guard state == .held || state == .reserved else") < source.index("control.prepare()")
assert "held && request == poolRequest(original: original) && largest >= UInt(request)" in source
swift = out / "main.swift"
swift.write_text("""
import Foundation
import Darwin
@MainActor enum Probe {
    enum StikJITHelper { static var poolTaken = false }
    static var madeira_early_window_base: UInt = 0
    static var madeira_early_window_size: UInt = 0
    static let base: UInt = 0x140000000, size: UInt = 128 << 20
    static var mode = 0
    static var actions = ""
    static func vm_allocate(_ task: mach_port_t, _ address: inout UInt, _ bytes: UInt, _ flags: Int32) -> kern_return_t {
        precondition(task == mach_task_self_ && address == base && bytes == size && flags == 0)
        actions += "a"
        if mode == 2 { address += size }
        return mode == 1 ? KERN_NO_SPACE : KERN_SUCCESS
    }
    static func vm_protect(_ task: mach_port_t, _ address: UInt, _ bytes: UInt, _ max: Int32, _ prot: vm_prot_t) -> kern_return_t {
        precondition(task == mach_task_self_ && address == base && bytes == size && max == 0 && prot == VM_PROT_NONE)
        actions += "p"
        return mode >= 3 ? KERN_PROTECTION_FAILURE : KERN_SUCCESS
    }
    static func vm_deallocate(_ task: mach_port_t, _ address: UInt, _ bytes: UInt) -> kern_return_t {
        precondition(task == mach_task_self_ && address == (mode == 2 ? base + size : base) && bytes == size)
        actions += "d"
        return mode == 4 ? KERN_FAILURE : KERN_SUCCESS
    }
""" + body + """
    static func run() {
        unsetenv("MADEIRA_NO_EXE_WINDOW")
        let results: [WindowStatus] = [.reserved, .occupied, .protectionFailed, .protectionFailed, .releaseFailed]
        for i in results.indices {
            mode = i
            actions = ""
            madeira_early_window_base = 0
            madeira_early_window_size = 0
            precondition(prepareExecutableWindow() == results[i])
            precondition(madeira_early_window_base == (i == 0 ? base : 0))
            precondition(madeira_early_window_size == (i == 0 ? size : 0))
            if i == 0 { precondition(prepareExecutableWindow() == .held) }
            precondition(actions == ["ap","a","ad","apd","apd"][i])
        }
        actions = ""
        madeira_early_window_size = size
        precondition(prepareExecutableWindow() == .inconsistent)
        madeira_early_window_base = base
        precondition(prepareExecutableWindow() == .held)
        StikJITHelper.poolTaken = true
        precondition(prepareExecutableWindow() == .unavailable)
        StikJITHelper.poolTaken = false
        setenv("MADEIRA_NO_EXE_WINDOW","1",1)
        precondition(prepareExecutableWindow() == .unavailable)
        precondition(actions.isEmpty)
        print("10 window cases passed")
    }
}
MainActor.assumeIsolated { Probe.run() }
""")
subprocess.run(["xcrun", "swiftc", "-module-cache-path", out / "cache", swift,
                "-o", out / "test"], check=True, timeout=180)
subprocess.run([out / "test"], check=True, timeout=15)
