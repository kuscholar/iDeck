// SPDX-License-Identifier: GPL-3.0-or-later
// Narrow interface to DroidDeck-iOS v0.3.22 (59ea9b4). See PROVENANCE.md.
#pragma once
#import <Foundation/Foundation.h>
#import <UIKit/UIKit.h>
#import "Unlock.h"
extern bool valve_here(void), windows_here(void);
extern bool windows_needs_verification(void);
extern NSString *ideck_verify_windows(bool (^cancelled)(void));
extern NSString *valve_use(NSString *steam);
extern NSString *ideck_install_runtime(void (^progress)(double), bool (^cancelled)(void));
extern bool shell_unlocked(void);
extern NSString *shell_start(UIWindow *, NSString *valve);
extern void shell_leave_debugger(void), shell_note(const char *format,...);
extern size_t fixed_place(uint64_t *base);
