// SPDX-License-Identifier: GPL-3.0-only
// iDeck additions to app/Controls.m from DroidDeck-iOS 59ea9b4, 2026-12-30.
// Maintains user touches separately from short, programmatic controller chords.
extern void IDeckBindControls(int (*context)(void), void (*rebuild)(void), void (*action)(int));
extern void IDeckAttachOverlay(void *window);
extern void IDeckOverlayChanged(void);
static int ideckContext(void) { return keyboard ? 2 : game_shown ? 1 : show_game ? 3 : 0; }
static void ideckRebuild(void) { [view rebuild]; }
static unsigned shortcutGeneration;
static void ideckAction(int action) {
    if (action == 4) {
        if (ideckContext() == 3) steam_page_run("steamPlay.resume()");
        return;
    }
    if (action < 1 || action > 3 || keyboard) return;
    unsigned generation = ++shortcutGeneration;
    shortcut = action == 3 ? (Pad){.high = PAD_HIGH_QUICK} : (Pad){.low = PAD_STEAM};
    publish();
    if (action == 2) {
        dispatch_after(dispatch_time(DISPATCH_TIME_NOW, 85 * NSEC_PER_MSEC), dispatch_get_main_queue(), ^{
            if (generation != shortcutGeneration) return;
            shortcut.low |= PAD_X;
            publish();
        });
        dispatch_after(dispatch_time(DISPATCH_TIME_NOW, 200 * NSEC_PER_MSEC), dispatch_get_main_queue(), ^{
            if (generation != shortcutGeneration) return;
            shortcut.low &= ~PAD_X;
            publish();
        });
    }
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW, (action == 2 ? 260 : 120) * NSEC_PER_MSEC),
                   dispatch_get_main_queue(), ^{
        if (generation != shortcutGeneration) return;
        shortcut = (Pad){0};
        publish();
    });
}
static void ideckStartPad(UIWindow *w) {
    IDeckBindControls(ideckContext, ideckRebuild, ideckAction);
    IDeckAttachOverlay((__bridge void *)w);
    [NSNotificationCenter.defaultCenter addObserverForName:UIApplicationWillResignActiveNotification
        object:nil queue:NSOperationQueue.mainQueue usingBlock:^(NSNotification *note) {
        shortcutGeneration++;
        shortcut = (Pad){0};
        [view rebuild];
    }];
}
