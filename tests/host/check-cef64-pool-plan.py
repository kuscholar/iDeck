#!/usr/bin/env python3
"""Compile production Swift pair selection with actual failed-launch geometry."""
from pathlib import Path
import subprocess
import tempfile

source = (Path(__file__).resolve().parents[2] / 'app/Madeira/StikJITHelper.swift').read_text()


def function(name):
    start = source.index('    private static func ' + name)
    end = source.index('\n    }', start) + len('\n    }')
    return source[start:end].replace('private static func', 'static func')


start = source.index('            let ceiling: vm_address_t = 0x180000000')
end = source.index('                    if let pa = pairA {', start)
selection = source[start:end]
assert 'var best = keepLowForC ? 0 : singleFit' in selection
assert '(singleFit < vm_address_t(poolSize) || keepLowForC)' in selection
assert 'aFit >= 256 << 20' in selection and 'bFit >= 64 << 20' in selection
assert 'min(run.size, ceiling - run.base)' in selection

program = r'''
import Foundation
typealias vm_address_t = UInt
enum Test {
''' + function('poolDividers(') + '\n' + function('fragmentedKeep(') + '\n' + function('poolRunSize(') + '\n' + function('firstFitOutsideWindow(') + '\n' + function('cef64KeepsLowPoolFree(') + r'''
static func plan(_ holes: [(base: UInt, size: UInt)], _ wanted: Int,
                 _ env: [String: String], _ splitValue: String = "1",
                 _ windowHeld: Bool = true, _ pairOff: Bool = false)
    -> (a: (base: UInt, size: UInt), b: (base: UInt, size: UInt))? {
    let poolSize = wanted, pageFit = false
    let exeWinBase: UInt = 0x140000000, exeWinSize: UInt = 128 << 20
    let earlyPoolBase: UInt = 0x148000000
    let largest = holes.map { $0.size }.max() ?? 0
    var pairA: (base: UInt, size: UInt)?
    var selectedB: (base: UInt, size: UInt) = (0,0)
    for key in ["MADEIRA_CEF64_KEEP_LOW_POOL", "MADEIRA_STEAM_UI_SESSION", "MADEIRA_CEF64_SOURCE_LAYOUT"] {
        if let value = env[key] { setenv(key,value,1) } else { unsetenv(key) }
    }
''' + selection + r'''
                    selectedB = bestB
                }
            }
    guard let a = pairA else { return nil }
    return (a,selectedB)
}
}
let M: UInt = 1 << 20
let keys = ["MADEIRA_CEF64_KEEP_LOW_POOL", "MADEIRA_STEAM_UI_SESSION", "MADEIRA_CEF64_SOURCE_LAYOUT"]
var enabled = Dictionary(uniqueKeysWithValues: keys.map { ($0,"1") })
assert(Test.cef64KeepsLowPoolFree(enabled))
for key in keys {
    var e = enabled
    for bad in ["", "0", "true", "11"] { e[key]=bad; assert(!Test.cef64KeepsLowPoolFree(e)) }
    e.removeValue(forKey:key);assert(!Test.cef64KeepsLowPoolFree(e))
}
// Actual117 launch: a larger lower run wins in the ordinary algorithm and
// eliminates C. The opt-in permits existing A/B/mid allocation above it.
let holes: [(base:UInt,size:UInt)] = [(0x119ccc000,611*M),(0x148000000,285*M),
                                    (0x15bc00000,276*M),(0x16d67c000,297*M)]
assert(Test.plan(holes,704*Int(M),[:]) == nil)
assert(Test.plan(holes,544*Int(M),[:]) == nil)
for wanted in [544,704] {
    let p = Test.plan(holes,wanted*Int(M),enabled)!
    assert(p.a.base == 0x148000000 && p.a.size == 272*M)
    assert(p.b.base == 0x16d67c000 && p.b.size >= 64*M)
    assert(p.a.base+p.a.size <= p.b.base)
    assert(p.b.base+p.b.size <= 0x180000000)
    assert(p.a.size+p.b.size <= UInt(wanted)*M)
}
assert(Test.plan(holes,704*Int(M),enabled,"0") == nil)
assert(Test.plan(holes,704*Int(M),enabled,"1",false) == nil)
assert(Test.plan(holes,704*Int(M),enabled,"1",true,true) == nil)
assert(Test.plan([(0x119000000,611*M),(0x148000000,240*M)],704*Int(M),enabled) == nil)
// Existing single-above fit retains its ordinary steering, not a forced pair.
assert(Test.plan([(0x119000000,611*M),(0x148000000,592*M)],592*Int(M),enabled) == nil)
// A partial collision on 749 left two large holes straddling the window.
let win: Range<UInt> = 0x140000000..<0x148000000
let failed: [(UInt, UInt)] = [(0x11bf08000,605*M),(0x143c00000,702*M),(0x16ff00000,257*M)]
func fallback(_ holes: [(UInt, UInt)], _ wanted: UInt = 688*M, _ pages: Bool = false) -> UInt {
    Test.firstFitOutsideWindow(holes, wanted: wanted, window: win, pageFit: pages)
}
assert(fallback(failed) == 576*M)
assert(fallback(failed,688*M,true) == win.lowerBound-0x11bf08000)
assert(fallback(failed,512*M) == 512*M)
assert(fallback([(0x143c00000,702*M),(win.upperBound+1024*M,592*M)]) == 688*M)
assert(fallback([(0x130000000,640*M),(win.upperBound+1024*M,656*M)]) == 656*M)
assert(fallback([(0x131000000,688*M)]) == 688*M)
assert(fallback([(win.upperBound,688*M)]) == 688*M)
assert(fallback([]) == 688*M)
let page: UInt = 16384
for request: UInt in [page, 64<<20, 112<<20, 256<<20] {
    for count: UInt in 0...8 {
        for extra in [UInt(0), page/2, request-page] {
            let base: UInt = 0x120000000
            let n = count*request + extra
            let dividers = Test.poolDividers(base:base, length:n, request:request, page:page)
            assert(dividers.count == Int(n/request))
            var cursor = base
            for address in dividers {
                assert(address >= cursor && address-cursor < request && address%page == 0)
                cursor = address + page
            }
            assert(cursor <= base+n && base+n-cursor < request)
        }
    }
}
assert(Test.poolDividers(base: UInt.max-page+1, length: page, request: page, page: page).isEmpty)
assert(Test.poolDividers(base: 0, length:page, request:0, page:0).isEmpty)
func choice(_ lo:UInt,_ hi:UInt,_ m:UInt=256,_ n:UInt=0,_ on:Bool=true)->UInt?{
 Test.fragmentedKeep(lower:lo<<20,margin:m<<20,upper:hi<<20,normal:n<<20,enabled:on)
}
assert(choice(244,241)==32<<20)
assert(choice(224,96)==32<<20)
assert(choice(223,241)==nil && choice(224,95)==nil && choice(256,320)==nil)
assert(choice(244,241,255)==nil && choice(244,241,256,64)==nil && choice(244,241,256,0,false)==nil)
for a:UInt in 0...320 {
 for b:UInt in 0...512 {
   if let keep = choice(a,b) {assert(a>=224 && (a<<20)+keep>=256<<20 && b<<20>=keep+(64<<20))}
 }
}
print("PASS fragmented C eligibility and retained margin")
print("PASS actual Swift full64 gates and pair selection: failed-launch holes, budget/bounds, minima, default/disabled/single-fit paths; no device proof")
'''
with tempfile.TemporaryDirectory() as directory:
    directory = Path(directory)
    p = directory / 'plan.swift'
    p.write_text(program)
    subprocess.run(['swiftc', '-module-cache-path', str(directory / 'modules'),
                    str(p), '-o', str(directory / 'test')], check=True)
    subprocess.run([str(directory / 'test')], check=True)
