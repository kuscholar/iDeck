// SPDX-License-Identifier: GPL-3.0-or-later
// Native setup is single-flight. A helper stays alive while Steam is loading,
// so its completion may arrive after the launcher has been replaced.
#pragma once
#include <stdbool.h>
#include <stdint.h>

typedef enum {
    IDIdle, IDInstalling, IDPairing, IDEnabling, IDReady, IDLaunching, IDRunning, IDRestart
} IDPhase;
typedef struct { IDPhase phase; uint64_t generation; } IDSession;

static inline bool IDBegin(IDSession *s, IDPhase next) {
    if (next == IDLaunching) {
        if (s->phase != IDReady) return false;
    } else if (s->phase != IDIdle ||
               (next != IDInstalling && next != IDPairing && next != IDEnabling)) return false;
    // Starting Steam continues the current helper session.
    if (next != IDLaunching) ++s->generation;
    s->phase = next;
    return true;
}
static inline bool IDFinish(IDSession *s, uint64_t g, IDPhase from, IDPhase next) {
    if (s->generation != g || s->phase != from) return false;
    bool valid =
        ((from == IDInstalling || from == IDPairing) && next == IDIdle) ||
        (from == IDEnabling && (next == IDReady || next == IDIdle || next == IDRestart)) ||
        (from == IDReady && next == IDIdle) ||
        (from == IDLaunching && (next == IDRunning || next == IDRestart));
    if (valid) s->phase = next;
    return valid;
}
