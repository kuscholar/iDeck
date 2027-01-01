// SPDX-License-Identifier: GPL-3.0-or-later
#import <Foundation/Foundation.h>

// Called on the main thread. The listener polls only the atomic failure flag.
@interface IDPairingAnnouncement : NSObject <NSNetServiceDelegate>
@property (atomic, readonly) BOOL failed;
- (instancetype)initWithService:(NSNetService *(^)(void))makeService
                         active:(BOOL (^)(void))active
                          ready:(void (^)(void))ready;
- (void)start;
- (void)stop;
@end
