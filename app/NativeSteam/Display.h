// SPDX-License-Identifier: GPL-3.0-or-later
// iDeck's native windows use the entire content view. Only buttons need safe insets.
#pragma once
#include <math.h>
#include <stdbool.h>

typedef struct { int width, height; } IDeckSize;
typedef struct { double sx, sy; } IDeckScale;

static inline bool IDeckLandscape(double w, double h) {
    return isfinite(w) && isfinite(h) && w >= h && h >= 120 && w < 16384 && w / h <= 4;
}
static inline int IDeckEven(double n) { return (int)(2 * round(n * .5)); }

// Keep text legible at the original logical height. A narrow unfolded display
// gets more rows instead of losing the left and right edges to a safe-area inset.
static inline IDeckSize IDeckSteamSize(double w, double h) {
    if (!IDeckLandscape(w,h)) return (IDeckSize){1280,800};
    double aspect = w / h;
    double wide = fmax(1280, fmin(1920, 800 * aspect));
    return (IDeckSize){IDeckEven(wide), IDeckEven(wide / aspect)};
}
static inline IDeckScale IDeckSteamScale(double w, double h, IDeckSize source) {
    if (source.width <= 0 || source.height <= 0 || !(w > 0 && h > 0)) return (IDeckScale){1,1};
    return (IDeckScale){w/source.width, h/source.height};
}

// Match the active window without silently increasing the old 720p pixel budget.
// Search nearby even sizes to minimize the remaining gap in the guest's fit scaler.
static inline IDeckSize IDeckGameSize(double w, double h) {
    IDeckSize best = {1280,720};
    if (!IDeckLandscape(w,h)) return best;
    const double aspect = w/h, budget = 1280. * 720.;
    int first = IDeckEven(sqrt(budget/aspect));
    double bestScore = 1e9;
    for (int y = first; y >= first - 48; y -= 2) {
        int x = IDeckEven(y * aspect);
        if (x * y > budget) continue;
        double score = fabs((double)x/y / aspect - 1) + .0008 * (1 - x*y/budget);
        if (score < bestScore) {
            bestScore = score;
            best = (IDeckSize){x,y};
        }
    }
    return best;
}
