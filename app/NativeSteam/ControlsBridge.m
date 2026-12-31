// SPDX-License-Identifier: GPL-3.0-or-later
// The Swift host and the Steam presentation library have different load times.
// Install the callbacks once, on the UIKit thread, before presenting the HUD.
#import "Runtime.h"
static int (*contextCallback)(void);
static void (*rebuildCallback)(void);
static void (*actionCallback)(int);

__attribute__((visibility("default")))
void IDeckBindControls(int (*context)(void), void (*rebuild)(void), void (*action)(int)) {
    NSCAssert(NSThread.isMainThread, @"Bind controls on main thread");
    contextCallback = context;
    rebuildCallback = rebuild;
    actionCallback = action;
}
int IDeckControlContext(void) { return contextCallback ? contextCallback() : 0; }
void IDeckRebuildControls(void) { if (rebuildCallback) rebuildCallback(); }
void IDeckOverlayAction(int action) { if (actionCallback) actionCallback(action); }
