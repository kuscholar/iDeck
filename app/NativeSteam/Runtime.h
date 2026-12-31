// SPDX-License-Identifier: GPL-3.0-or-later
// iDeck launcher contract. All UI state and changed callbacks are main-thread only.
#import <UIKit/UIKit.h>

NS_ASSUME_NONNULL_BEGIN
@interface IDNativeRuntime : NSObject
@property(class, nonatomic, readonly) IDNativeRuntime *shared;
@property(nonatomic, readonly) BOOL steamReady, paired, jitReady, signingOK, layoutOK;
@property(nonatomic, readonly) BOOL installing, pairingActive, enabling, launching, restartRequired;
@property(nonatomic, readonly) double progress;
@property(nonatomic, readonly, nullable) NSString *error, *status;
@property(nonatomic, readonly) NSString *diagnostics;
@property(nonatomic) BOOL autoStart;
@property(nonatomic, copy, nullable) void (^changed)(void);
- (void)install;
- (void)cancelInstall;
- (void)pair;
- (void)enableJIT;
- (void)launch;
- (void)refresh;
@end
NS_ASSUME_NONNULL_END

// Main-thread only, after the native controls window is attached.
// 0 Steam, 1 game, 2 keyboard, 3 Steam over a running game.
int IDeckControlContext(void);
void IDeckRebuildControls(void);
// 1 Steam, 2 keyboard, 3 Quick Access, 4 resume the game.
void IDeckOverlayAction(int action);
