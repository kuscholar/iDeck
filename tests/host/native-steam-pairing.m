// SPDX-License-Identifier: GPL-3.0-or-later
// Exercise the real delegate and delayed callbacks without advertising on a LAN.
#import "PairingAnnouncement.h"
#include <assert.h>

void shell_note(const char *format, ...) { (void)format; }

@interface TestService : NSNetService
@property BOOL published, stopped;
@end
@implementation TestService
- (void)publish { assert(!self.published); self.published = YES; }
- (void)stop { self.stopped = YES; }
@end

static void runFor(double seconds) {
    [NSRunLoop.mainRunLoop runUntilDate:[NSDate dateWithTimeIntervalSinceNow:seconds]];
}

int main(void) {
    @autoreleasepool {
        NSMutableArray<TestService *> *all = [NSMutableArray array];
        __block BOOL active = YES;
        __block int opens = 0;
        IDPairingAnnouncement *(^begin)(void) = ^{
            [all removeAllObjects];
            opens = 0;
            IDPairingAnnouncement *a = [[IDPairingAnnouncement alloc] initWithService:^{
                TestService *service = [[TestService alloc] initWithDomain:@"local."
                    type:@"_test._tcp." name:@"iDeck" port:12345];
                [all addObject:service];
                return (NSNetService *)service;
            } active:^BOOL{ return active; } ready:^{ opens++; }];
            [a start];
            return a;
        };
        NSDictionary *unknown = @{NSNetServicesErrorCode: @(-72000), NSNetServicesErrorDomain: @10};
        IDPairingAnnouncement *a = begin();
        [a start];
        TestService *first = all.firstObject;
        assert(first.published && all.count == 1);
        // Publication appears to succeed, then fails during the permission alert.
        [a netServiceDidPublish:first];
        active = NO;
        [a netService:first didNotPublish:unknown];
        runFor(0.9);
        assert(first.stopped && !first.delegate && opens == 0 && all.count == 1);
        active = YES;
        runFor(1.1);
        assert(all.count == 2 && all.lastObject.published);
        [a netServiceDidPublish:first];
        [a netService:first didNotPublish:unknown];
        runFor(0.8);
        assert(!a.failed && !all.lastObject.stopped && opens == 0);
        [a netServiceDidPublish:all.lastObject];
        [a netServiceDidPublish:all.lastObject];
        runFor(0.8);
        assert(opens == 1);
        [a stop];

        // A failure arriving after Settings opens must not open it twice.
        a = begin();
        [a netServiceDidPublish:all.lastObject];
        runFor(0.8);
        assert(opens == 1);
        [a netService:all.lastObject didNotPublish:unknown];
        runFor(0.7);
        assert(all.count == 2 && !a.failed);
        [a netServiceDidPublish:all.lastObject];
        runFor(0.8);
        assert(opens == 1);
        [a stop];

        // Duplicate callbacks behind the alert must share one foreground delay.
        a = begin();
        active = NO;
        [a netServiceDidPublish:all.lastObject];
        [a netServiceDidPublish:all.lastObject];
        runFor(0.9);
        assert(!opens);
        active = YES;
        runFor(0.3);
        assert(!opens);
        runFor(0.8);
        assert(opens == 1);
        [a stop];

        // Persistent errors terminate, without an infinite permission loop.
        a = begin();
        [a netService:all.lastObject didNotPublish:@{NSNetServicesErrorCode:@(NSNetServicesTimeoutError)}];
        runFor(0.7);
        [a netService:all.lastObject didNotPublish:unknown];
        runFor(1.2);
        [a netService:all.lastObject didNotPublish:unknown];
        assert(all.count == 3 && a.failed && !opens && all.lastObject.stopped);

        a = begin();
        [a netService:all.lastObject didNotPublish:@{NSNetServicesErrorCode:@(NSNetServicesCollisionError)}];
        assert(a.failed && !opens && all.count == 1);

        a = begin();
        [a netService:all.lastObject didNotPublish:unknown];
        [a stop];
        runFor(0.7);
        assert(!opens && all.count == 1);

        a = begin();
        [a netServiceDidPublish:all.lastObject];
        [a stop];
        runFor(0.8);
        assert(!opens && all.count == 1);
        puts("Native pairing announcement checks passed");
    }
}
