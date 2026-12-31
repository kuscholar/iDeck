// SPDX-License-Identifier: GPL-3.0-or-later
// Madeira Converter Exception: see LICENSE-EXCEPTION.md
// Exercise serialized requests and callbacks against the actual launcher header.
#include "Lifecycle.h"
#include <assert.h>
#include <stdio.h>

enum { phase_count = IDRestart + 1 };

static void check_transitions(void) {
    // All unspecified transitions must fail without changing either field.
    static const bool starts[phase_count][phase_count] = {
        [IDIdle] = {[IDInstalling] = true, [IDPairing] = true, [IDEnabling] = true},
        [IDReady] = {[IDLaunching] = true},
    };
    static const bool completions[phase_count][phase_count] = {
        [IDInstalling] = {[IDIdle] = true},
        [IDPairing] = {[IDIdle] = true},
        [IDEnabling] = {[IDIdle] = true, [IDReady] = true, [IDRestart] = true},
        [IDReady] = {[IDIdle] = true},
        [IDLaunching] = {[IDRunning] = true, [IDRestart] = true},
    };
    const uint64_t g = UINT64_C(0x100000007);
    unsigned cases = 0;
    for (unsigned state = 0; state < phase_count; ++state) {
        for (unsigned next = 0; next < phase_count; ++next) {
            IDSession s = {(IDPhase)state, g};
            bool accepted = starts[state][next];
            assert(IDBegin(&s, (IDPhase)next) == accepted);
            assert(s.phase == (IDPhase)(accepted ? next : state));
            assert(s.generation == g + (accepted && state == IDIdle));
            ++cases;
            for (unsigned from = 0; from < phase_count; ++from) {
                for (uint64_t stamp = g - 1; stamp <= g + 1; ++stamp) {
                    s = (IDSession){(IDPhase)state, g};
                    accepted = stamp == g && state == from && completions[from][next];
                    assert(IDFinish(&s, stamp, (IDPhase)from, (IDPhase)next) == accepted);
                    assert(s.phase == (IDPhase)(accepted ? next : state));
                    assert(s.generation == g);
                    ++cases;
                }
            }
        }
    }
    printf("PASS: %u start and completion cases\n", cases);
}

static void check_retry(void) {
    IDSession s = {0};
    const IDPhase jobs[] = {IDInstalling, IDPairing, IDEnabling};
    for (unsigned i = 0; i < sizeof jobs / sizeof jobs[0]; ++i) {
        const IDPhase job = jobs[i];
        assert(IDBegin(&s, job));
        const uint64_t old = s.generation;
        assert(!IDBegin(&s, job));
        assert(IDFinish(&s, old, job, IDIdle));
        assert(IDBegin(&s, job));
        assert(s.generation == old + 1);
        assert(!IDFinish(&s, old, job, IDIdle));
        assert(s.phase == job);
        assert(IDFinish(&s, old + 1, job, IDIdle));
    }
    puts("PASS: single flight, retry and stale completions");
}

static void check_handoff(void) {
    IDSession s = {0};
    assert(IDBegin(&s, IDEnabling));
    const uint64_t old = s.generation;
    assert(IDFinish(&s, old, IDEnabling, IDReady));
    assert(IDFinish(&s, old, IDReady, IDIdle));  // helper disconnected before launch
    assert(!IDBegin(&s, IDLaunching));
    assert(IDBegin(&s, IDEnabling));
    const uint64_t g = s.generation;
    assert(!IDFinish(&s, old, IDEnabling, IDReady));
    assert(IDFinish(&s, g, IDEnabling, IDReady));
    assert(IDBegin(&s, IDLaunching));
    assert(s.generation == g);
    assert(!IDFinish(&s, g, IDReady, IDIdle));
    assert(!IDFinish(&s, g, IDEnabling, IDIdle));
    assert(IDFinish(&s, g, IDLaunching, IDRunning));
    assert(!IDFinish(&s, g, IDLaunching, IDRestart));
    assert(s.phase == IDRunning && s.generation == g);
    puts("PASS: delayed helper and launch callbacks cannot undo a handoff");
}

static void check_restart(void) {
    IDSession s = {0};
    assert(IDBegin(&s, IDEnabling));
    assert(IDFinish(&s, s.generation, IDEnabling, IDReady));
    assert(IDBegin(&s, IDLaunching));
    assert(IDFinish(&s, s.generation, IDLaunching, IDRestart));
    assert(!IDBegin(&s, IDEnabling));
    assert(!IDBegin(&s, IDLaunching));
    assert(!IDFinish(&s, s.generation, IDLaunching, IDRunning));
    assert(s.phase == IDRestart);

    // A fresh process gets a zero-initialized session and its own helper.
    IDSession fresh = {0};
    assert(IDBegin(&fresh, IDEnabling));
    assert(IDFinish(&fresh, fresh.generation, IDEnabling, IDReady));
    assert(IDBegin(&fresh, IDLaunching));
    assert(IDFinish(&fresh, fresh.generation, IDLaunching, IDRunning));
    puts("PASS: a partial launch failure requires a fresh session");
}

int main(void) {
    check_transitions();
    check_retry();
    check_handoff();
    check_restart();
    return 0;
}
