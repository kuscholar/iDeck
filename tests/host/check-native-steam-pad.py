#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
# Madeira Converter Exception: see LICENSE-EXCEPTION.md
"""Exercise the patched native pad's actual Steam HID and direct-game routes on macOS.

Provide a local DroidDeck-iOS checkout with the pinned revision via --upstream.
No device, simulator launch, Steam process or network connection is needed.
"""
import argparse
import os
from pathlib import Path
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[2]
NATIVE = ROOT / 'app' / 'NativeSteam'
PIN = '59ea9b4ab5e0a7c77fd4dde6e756d020215ee4fb'

# Use deterministic callbacks instead of sleeping between simulated key presses.
PREAMBLE = r'''
#import <Foundation/Foundation.h>
#include <assert.h>
#include <pthread.h>
#include <wchar.h>
#include "wine/Pads.h"
#include "native-steam-pad-layout.inc"
static int steamMode;
static int mockPad(int slot, uint8_t *report) { return steamMode; }
#define dlsym(...) (&mockPad)
'''
STUBS = r'''
static unsigned resumes;
void steam_page_run(const char *s) { assert(!strcmp(s, "steamPlay.resume()")); resumes++; }
static bool keyboard;
static void (^pending[301])(void);
#define dispatch_time(base, offset) (offset)
#define dispatch_after(delay, queue, action) pending[(delay) / NSEC_PER_MSEC] = (action)
'''
CHECKS = r'''
static void check(uint32_t low, uint32_t high, uint32_t gameLow) {
    Device device = {0};
    uint8_t bytes[64];
    assert(SDL_hid_read_timeout(&device, bytes, sizeof bytes, 0) == 64);
    uint32_t hid[2];
    memcpy(hid, bytes + 8, sizeof hid);
    assert(hid[0] == low && hid[1] == high);
    Pad direct;
    pad_read(&direct);
    assert(direct.low == gameLow && direct.high == 0);
}
static void fire(int ms) {
    void (^callback)(void) = pending[ms];
    assert(callback);
    pending[ms] = nil;
    callback();
}
static void finger(bool down) {
    on_screen.low = down ? PAD_X : 0;
    publish();
}
static void activeGame(int state) {}
static void testMode(int mode) {
    steamMode = mode;
    transfer_input(true);
    ideckAction(2);
    check(PAD_STEAM, 0, 0);
    fire(85); check(PAD_STEAM | PAD_X, 0, 0);
    fire(200); check(PAD_STEAM, 0, 0);
    fire(260); check(0, 0, 0);

    // A continuous real touch must not become a game release followed by a press.
    finger(true);
    ideckAction(2);
    check(PAD_STEAM | (mode < 0 ? 0 : PAD_X), 0, PAD_X);
    fire(85); check(PAD_STEAM | PAD_X, 0, PAD_X);
    fire(200); check(PAD_STEAM | (mode < 0 ? 0 : PAD_X), 0, PAD_X);
    fire(260);
    finger(false);

    // At handoff Steam inherits the chord, never the held game button.
    // Releasing the real touch must not clear the independently timed chord.
    ideckAction(2);
    fire(85);
    finger(true);
    transfer_input(false);
    check(PAD_STEAM | PAD_X, 0, 0);
    finger(false);
    check(PAD_STEAM | PAD_X, 0, 0);
    fire(200); check(PAD_STEAM, 0, 0);
    fire(260); check(0, 0, 0);

    // Stale timers from a keyboard request may not change a newer quick menu press.
    ideckAction(2);
    ideckAction(3);
    fire(85); check(0, PAD_HIGH_QUICK, 0);
    fire(120); check(0, 0, 0);
    fire(200); fire(260); check(0, 0, 0);
    keyboard = true;
    ideckAction(2);
    check(0, 0, 0);
    keyboard = false;
}
int main(void) {
    @autoreleasepool {
        checkPadLayout();
        for (int mode = -1; mode <= 1; mode++) testMode(mode);
        ideckAction(4);
        assert(!resumes);
        show_game = activeGame;
        game_shown = true;
        ideckAction(4);
        assert(!resumes);
        game_shown = false;
        ideckAction(4);
        assert(resumes == 1);
        puts("PASS Steam HID chord, direct game isolation, overlapping X, handoff, stale callbacks and resume");
    }
}
'''


def section(text, start, end):
    return text[text.index(start):text.index(end, text.index(start))]


def run(work, upstream, simulator):
    env = dict(os.environ, TMPDIR=str(work), CLANG_MODULE_CACHE_PATH=str(work / 'modules'))
    for name in ['app/Controls.m', 'app/DeckPad.m', 'wine/Pads.h']:
        dst = work / name
        dst.parent.mkdir(exist_ok=True)
        dst.write_bytes(subprocess.check_output(['git', '-C', str(upstream), 'show', f'{PIN}:{name}']))
    subprocess.run(['git', 'apply', '--no-index', '--whitespace=error', '--include=app/Controls.m',
                    str(NATIVE / 'Presentation.patch')], cwd=work, env=env, check=True)
    flags = ['-fobjc-arc', '-Wall', '-Werror', '-O1']
    if simulator:
        subprocess.run(['xcrun', '--sdk', 'iphonesimulator', 'clang', '--target=arm64-apple-ios17.0-simulator',
                        *flags, '-I', str(NATIVE), '-c', 'app/Controls.m', '-o', 'Controls.o'],
                       cwd=work, env=env, check=True)
    controls = (work / 'app/Controls.m').read_text()
    deck = (work / 'app/DeckPad.m').read_text()
    pad = (NATIVE / 'NativePad.inc').read_text()
    code = (PREAMBLE + section(controls, '#define EX ', '// Real controllers.') + STUBS
            + section(pad, 'static int ideckContext(', 'static void ideckRebuild(')
            + section(pad, 'static unsigned shortcutGeneration', 'static void ideckStartPad')
            + section(deck, 'enum { REPORT', 'static const char SERIAL')
            + section(deck, 'typedef struct { unsigned seen;', 'EX int SDL_hid_init')
            + section(deck, 'static void put16(', 'EX int SDL_hid_write') + CHECKS)
    (work / 'PadTest.m').write_text(code)
    subprocess.run(['xcrun', '--sdk', 'macosx', 'clang', *flags, '-framework', 'Foundation', '-framework', 'CoreGraphics',
                    '-I', str(NATIVE), '-I', str(Path(__file__).resolve().parent),
                    'PadTest.m', '-o', 'PadTest'], cwd=work, env=env, check=True)
    subprocess.run([str(work / 'PadTest')], cwd=work, env=env, check=True, timeout=10)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--workdir', type=Path)
    parser.add_argument('--upstream', type=Path, default=ROOT.parent / 'DroidDeck-iOS')
    parser.add_argument('--compile-simulator', action='store_true', help='Also compile the full patched Controls.m without launching a simulator.')
    args = parser.parse_args()
    if args.workdir:
        args.workdir.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=args.workdir, prefix='ideck-pad-') as tmp:
        run(Path(tmp).resolve(), args.upstream.resolve(), args.compile_simulator)
