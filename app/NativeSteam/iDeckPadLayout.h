// SPDX-License-Identifier: GPL-3.0-or-later
// Madeira Converter Exception: see LICENSE-EXCEPTION.md
// Native version of iDeck's ControlPresetLayout.xbox and ControlAction.controlSize
// (app/Madeira/TouchControlPresets.swift and ContentView.swift). Include after
// the runtime's Pads.h. Coordinates are UIKit points, independent of Steam's
// render resolution and the display's pixel density.
#pragma once
#include <CoreGraphics/CoreGraphics.h>
#include <math.h>
#include <stdbool.h>
#include <stdint.h>

typedef enum {
    IDShoulder, IDSystem, IDClick, IDArrow, IDLetter, IDStick, IDTrackpad
} IDPadFace;
typedef struct {
    IDPadFace face;
    const char *label;
    uint32_t low, high;
    CGPoint center;
    CGSize size;
} IDPadKey;
typedef struct {
    IDPadKey keys[22];
    unsigned count;
    CGPoint cross;
    CGFloat arm;
} IDPadLayout;

static inline void idPadAdd(IDPadLayout *pad, IDPadFace face, const char *label,
                            uint32_t low, uint32_t high, CGFloat x, CGFloat y, CGFloat diameter) {
    CGSize size = {diameter, diameter};
    if (face == IDShoulder) size = CGSizeMake(1.6 * diameter, .74 * diameter);
    if (face == IDSystem) size = CGSizeMake(1.2 * diameter, .5 * diameter);
    if (face == IDClick) size = CGSizeMake(.8 * diameter, .8 * diameter);
    pad->keys[pad->count++] = (IDPadKey){face, label, low, high, {x, y}, size};
}

static inline IDPadLayout idPadLayout(CGSize size, CGFloat left, CGFloat right, CGFloat top,
                                      CGFloat bottom, CGFloat zoom, bool trackpad, bool rear) {
    IDPadLayout pad = {0};
    CGFloat L = fmax(left, 16), R = size.width - fmax(right, 16);
    CGFloat T = fmax(top, 8), B = size.height - fmax(bottom, 8);
    if (L >= R || T >= B) return pad;
    // At oversized settings, fit both inboard diamonds and the bottom row.
    // Back keys have their own column next to the shoulders when requested.
    CGFloat scale = fmin(1.3, fmax(1, size.height / 400.)) * fmax(.85, fmin(1.15, zoom));
    CGFloat k = fmin(scale, fmin((R - L) / (rear ? 620 : 528), (B - T) / 285));
    CGFloat d = 64 * k, stick = 1.45 * d, shoulder = .88 * d, click = .62 * d;
    CGFloat face = .78 * d, arrow = .70 * d, system = .75 * d;
    CGFloat stickY = B - 12 * k - stick / 2, stickTop = stickY - stick / 2;
    CGFloat clickY = B - 12 * k - click / 2;
    CGFloat trigger = T + 6 * k + .37 * shoulder;
    CGFloat bumper = trigger + .74 * shoulder + 8 * k;
    CGFloat firstRow = bumper + .37 * shoulder + 8 * k;
    CGFloat arm = arrow + 6 * k, offset = face / 2 + 22 * k;
    bool stack = firstRow + 2 * arm + arrow <= stickTop - 8 * k;
    CGFloat inset = stack ? 6 * k : 1.6 * shoulder + (rear ? 62 : 16) * k;

    for (int side = 0; side <= 1; ++side) {
        CGFloat edge = side ? R : L, inward = side ? -1 : 1;
        CGFloat column = edge + inward * (.8 * shoulder + 6 * k);
        CGFloat axis = edge + inward * 76 * k;
        bool touch = side && trackpad;
        idPadAdd(&pad, IDShoulder, side ? "RT" : "LT", side ? PAD_R2 : PAD_L2, 0, column, trigger, shoulder);
        idPadAdd(&pad, IDShoulder, side ? "RB" : "LB", side ? PAD_R1 : PAD_L1, 0, column, bumper, shoulder);
        idPadAdd(&pad, touch ? IDTrackpad : IDStick, touch ? "PAD" : side ? "RS" : "LS",
                 touch ? PAD_RIGHT_CLICK : side ? PAD_R3 : PAD_L3, 0, axis, stickY, stick);
        idPadAdd(&pad, IDClick, side ? "R3" : "L3", side ? PAD_R3 : PAD_L3, 0,
                 axis + inward * (stick / 2 + 20 * k + click / 2), clickY, click);
        idPadAdd(&pad, IDSystem, side ? "START" : "SELECT", side ? PAD_MENU : PAD_VIEW, 0,
                 (L + R) / 2 - inward * 46 * k, B - 20 * k - system / 2, system);
        if (rear) {
            CGFloat x = edge + inward * 126 * k;
            idPadAdd(&pad, IDClick, side ? "R4" : "L4", 0, side ? PAD_HIGH_R4 : PAD_HIGH_L4, x, trigger, click);
            idPadAdd(&pad, IDClick, side ? "R5" : "L5", side ? PAD_R5 : PAD_L5, 0, x, bumper, click);
        }
    }

    CGFloat span = arm + arrow / 2, x = L + inset + span;
    CGFloat y = stack ? firstRow + span : fmax(T + 6 * k + span, stickTop - 22 * k - span);
    pad.cross = CGPointMake(x, y);
    pad.arm = arm;
    idPadAdd(&pad, IDArrow, "arrowtriangle.up.fill", PAD_UP, 0, x, y - arm, arrow);
    idPadAdd(&pad, IDArrow, "arrowtriangle.down.fill", PAD_DOWN, 0, x, y + arm, arrow);
    idPadAdd(&pad, IDArrow, "arrowtriangle.left.fill", PAD_LEFT, 0, x - arm, y, arrow);
    idPadAdd(&pad, IDArrow, "arrowtriangle.right.fill", PAD_RIGHT, 0, x + arm, y, arrow);

    span = offset + face / 2;
    x = R - inset - span;
    y = stack ? firstRow + span : fmax(T + 6 * k + span, stickTop - 22 * k - span);
    idPadAdd(&pad, IDLetter, "Y", PAD_Y, 0, x, y - offset, face);
    idPadAdd(&pad, IDLetter, "A", PAD_A, 0, x, y + offset, face);
    idPadAdd(&pad, IDLetter, "X", PAD_X, 0, x - offset, y, face);
    idPadAdd(&pad, IDLetter, "B", PAD_B, 0, x + offset, y, face);
    return pad;
}

// Exact circular faces, a little extra room for the small stick clicks, and
// a rounded hit region across the *whole* width of a shoulder or system pill.
static inline CGFloat idPadCorner(IDPadKey key) {
    return key.size.height * (key.face == IDShoulder ? .30 : key.face == IDTrackpad ? .22 : .50);
}
static inline bool idPadHit(IDPadKey key, CGPoint p) {
    CGFloat extra = key.face == IDClick ? key.size.height * .125 : key.face == IDSystem ? 4 : 0;
    CGFloat radius = idPadCorner(key);
    CGFloat x = fmax(0, fabs(p.x - key.center.x) - key.size.width / 2 + radius);
    CGFloat y = fmax(0, fabs(p.y - key.center.y) - key.size.height / 2 + radius);
    return x * x + y * y <= (radius + extra) * (radius + extra);
}

// As in TouchPadView, a stick starts at the initial contact, with a circular
// limit at 35% of its width. A Steam trackpad instead uses absolute coordinates.
static inline CGPoint idPadAxis(IDPadKey key, CGPoint start, CGPoint p) {
    bool absolute = key.face == IDTrackpad;
    CGPoint origin = absolute ? key.center : start;
    CGFloat radius = key.size.width * (absolute ? .5 : .35);
    CGFloat x = (p.x - origin.x) / radius, y = (origin.y - p.y) / radius;
    if (absolute) return CGPointMake(fmin(1, fmax(-1, x)), fmin(1, fmax(-1, y)));
    CGFloat length = fmax(1, hypot(x, y));
    return CGPointMake(x / length, y / length);
}

// Four independent arrow targets retain two-finger operation. A rolling thumb
// can reach diagonals after landing on an arrow. The unmarked centre is neutral.
static inline uint32_t idPadDirection(CGPoint center, CGFloat arm, CGPoint p) {
    CGFloat x = p.x - center.x, y = p.y - center.y;
    if (hypot(x, y) < arm * .3) return 0;
    uint32_t bits = 0;
    if (fabs(x) > fabs(y) * .414214) bits |= x < 0 ? PAD_LEFT : PAD_RIGHT;
    if (fabs(y) > fabs(x) * .414214) bits |= y < 0 ? PAD_UP : PAD_DOWN;
    return bits;
}
