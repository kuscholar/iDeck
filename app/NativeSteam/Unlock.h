// SPDX-License-Identifier: GPL-3.0-only
// Adapted from DroidDeck-iOS app/Unlock.h (Kurt Himebauch and contributors).
// https://github.com/Droid-Deck/DroidDeck-iOS/tree/59ea9b4ab5e0a7c77fd4dde6e756d020215ee4fb
// iDeck, 2026-12-30: local-only discovery, no address overrides, preserve pairing.
// Unlocking the app without StikDebug, on iOS 27 and later: Unlock.m, with the helper in unlock/.
#import <UIKit/UIKit.h>
#include <unlock/unlock.h>
// App-only status. The helper extension does not use this status.
enum { UNLOCK_NO_LOCAL_SERVICE = 100 };
bool in_livecontainer(void);
bool unlock_possible(void);  // this iOS can do it, and the helper came along when the app was installed
bool unlock_paired(void);
// said comes on the main thread, with an UNLOCK_ number or -1 while the developer image is being downloaded
void unlock_ask(void (^said)(int outcome));
// Announces the app as a computer that this iPhone can pair with: ready once that is so, and done after pairing (nil) or when it can't be done.
void pair_begin(void (^ready)(void), void (^done)(NSString *problem));
