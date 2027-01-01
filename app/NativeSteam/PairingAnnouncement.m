// SPDX-License-Identifier: GPL-3.0-or-later
#import "PairingAnnouncement.h"

extern void shell_note(const char *, ...);

@interface IDPairingAnnouncement ()
@property (atomic, readwrite) BOOL failed;
@end

@implementation IDPairingAnnouncement {
    NSNetService *(^_makeService)(void);
    BOOL (^_active)(void);
    void (^_ready)(void);
    NSNetService *_service;
    NSUInteger _attempt;
    BOOL _started;
    BOOL _stopped;
    BOOL _interrupted;
    BOOL _handoffScheduled;
}

- (instancetype)initWithService:(NSNetService *(^)(void))makeService
                         active:(BOOL (^)(void))active
                          ready:(void (^)(void))ready {
    if ((self = [super init])) {
        _makeService = [makeService copy];
        _active = [active copy];
        _ready = [ready copy];
    }
    return self;
}

// A privacy prompt can interrupt the first publication. Give late failure
// callbacks time to arrive before opening Settings, and wait for foreground
// before retrying. The outer listener's deadline also bounds this wait.
- (void)afterDelay:(NSTimeInterval)delay forService:(NSNetService *)service {
    __weak IDPairingAnnouncement *weak = self;
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW, (int64_t)(delay * NSEC_PER_SEC)),
                   dispatch_get_main_queue(), ^{
        [weak advance:service];
    });
}

- (void)advance:(NSNetService *)published {
    if (_stopped || _service != published) return;
    if (_ready && !_active()) {
        _interrupted = YES;
        [self afterDelay:0.25 forService:published];
        return;
    }
    if (_interrupted) {
        // Count the settling interval from foregrounding, not from the
        // initial callback while the system alert covered the app.
        _interrupted = NO;
        [self afterDelay:0.6 forService:published];
        return;
    }
    if (!published) {
        _attempt++;
        _service = _makeService();
        _service.delegate = self;
        shell_note("pairing: publishing attempt %lu", (unsigned long)_attempt);
        [_service publish];
    } else if (_ready) {
        void (^ready)(void) = _ready;
        _ready = nil; // Never reopen Settings on a later callback.
        ready();
    }
}

- (void)start {
    if (_started) return;
    _started = YES;
    [self advance:nil];
}

- (void)detach {
    _service.delegate = nil;
    [_service stop];
    _service = nil;
    _handoffScheduled = NO;
}

- (void)stop {
    _stopped = YES;
    [self detach];
    _ready = nil;
}

- (void)netServiceDidPublish:(NSNetService *)service {
    if (service != _service || _stopped || !_ready) return;
    if (!_active()) _interrupted = YES;
    // Parallel timers could let the second callback skip the foreground delay.
    if (_handoffScheduled) return;
    _handoffScheduled = YES;
    shell_note("pairing: published attempt %lu", (unsigned long)_attempt);
    [self afterDelay:0.6 forService:service];
}

- (void)netService:(NSNetService *)service didNotPublish:(NSDictionary *)error {
    if (service != _service || _stopped) return;
    NSInteger code = [error[NSNetServicesErrorCode] integerValue];
    shell_note("pairing: publish failed attempt %lu domain=%ld code=%ld",
               (unsigned long)_attempt, (long)[error[NSNetServicesErrorDomain] integerValue], (long)code);
    [self detach];
    if (_attempt < 3 && (code == NSNetServicesUnknownError || code == NSNetServicesTimeoutError)) {
        [self afterDelay:0.5 * _attempt forService:nil];
        return;
    }
    [self stop];
    self.failed = YES;
}
@end
