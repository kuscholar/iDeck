// SPDX-License-Identifier: GPL-3.0-only
// Adapted from DroidDeck-iOS app/Unlock.m (Kurt Himebauch and contributors).
// https://github.com/Droid-Deck/DroidDeck-iOS/tree/59ea9b4ab5e0a7c77fd4dde6e756d020215ee4fb
// iDeck, 2026-12-30: local-only discovery, no address overrides, preserve pairing.
// Pairs the app with the iPhone it runs on, starts the helper that unlocks the app, and hears from it how it went.
#import "Unlock.h"
#import "rsd_local_port.h"
#include <arpa/inet.h>
#include <unistd.h>
#include <poll.h>

extern void shell_note(const char *, ...);

@interface NSExtension : NSObject
+ (instancetype)extensionWithIdentifier:(NSString *)identifier error:(NSError **)error;
- (void)beginExtensionRequestWithInputItems:(NSArray *)items completion:(void (^)(NSUUID *))done;
@end

static NSString *pairing_file(void) {
    return [NSSearchPathForDirectoriesInDomains(NSApplicationSupportDirectory, NSUserDomainMask, YES)[0] stringByAppendingPathComponent:@"pairing.plist"];
}
static NSBundle *helper(void) { return [NSBundle bundleWithPath:[NSBundle.mainBundle.builtInPlugInsPath stringByAppendingPathComponent:@"Unlock.appex"]]; }
bool in_livecontainer(void) { return getenv("LC_HOME_PATH"); }
bool unlock_possible(void) {
    if (in_livecontainer()) return false;  // iOS does not know the helper of an app that LiveContainer runs
    if (@available(iOS 27, *)) return helper().bundleIdentifier && NSClassFromString(@"NSExtension");
    return false;
}
bool unlock_paired(void) { return [NSFileManager.defaultManager fileExistsAtPath:pairing_file()]; }

// Pairing. iOS 27 finds the announced service, and asks for the passcode once "Pair with DroidDeck" is tapped in its Settings.

static NSNetService *service;
static NSMutableDictionary *record;
static NSString *service_name;
static void on_record(const char *key, const char *value) {
    if (value) record[@(key)] = [@(value) dataUsingEncoding:NSUTF8StringEncoding];
    else service_name = @(key);
}
static void say(const char *text) { shell_note("pairing: %s", text); }

@interface Announced : NSObject <NSNetServiceDelegate>
@property(nonatomic, copy) void (^ready)(void), (^failed)(void);
@end
@implementation Announced
- (void)netServiceDidPublish:(NSNetService *)s { self.ready(); }
- (void)netService:(NSNetService *)s didNotPublish:(NSDictionary *)error { shell_note("pairing: %s", error.description.UTF8String); self.failed(); }
@end

void pair_begin(void (^ready)(void), void (^done)(NSString *)) {
    static Announced *announced;
    if (service) { ready(); return; }
    struct sockaddr_in a = {.sin_len = sizeof a, .sin_family = AF_INET};
    socklen_t n = sizeof a;
    int s = socket(AF_INET, SOCK_STREAM, 0);
    if (bind(s, (void *)&a, n) || listen(s, 1) || getsockname(s, (void *)&a, &n)) { close(s); done(@"This app could not open a connection."); return; }
    record = [NSMutableDictionary new];
    void *host = unlock_host(on_record);
    service = [[NSNetService alloc] initWithDomain:@"" type:@"_remotepairing-pairable-host._tcp." name:service_name port:ntohs(a.sin_port)];
    service.TXTRecordData = [NSNetService dataFromTXTRecordDictionary:record];
    announced = [Announced new];
    announced.ready = ready;
    // The worker owns the descriptor. Do not close a descriptor that the
    // worker may already have returned to the system.
    dispatch_queue_t state = dispatch_queue_create("org.ideck.pairing", DISPATCH_QUEUE_SERIAL);
    __block bool failed = false;
    announced.failed = ^{ dispatch_sync(state, ^{ failed = true; }); };
    service.delegate = announced;
    [service publish];
    // iOS stops an app soon after another one is in front. This gives it half a minute; after that, pairing goes on when the player is back.
    __block UIBackgroundTaskIdentifier more = [UIApplication.sharedApplication beginBackgroundTaskWithExpirationHandler:^{
        [UIApplication.sharedApplication endBackgroundTask:more]; more = UIBackgroundTaskInvalid;
    }];
    dispatch_async(dispatch_get_global_queue(QOS_CLASS_USER_INITIATED, 0), ^{
        int c = -1;
        NSTimeInterval deadline = NSProcessInfo.processInfo.systemUptime + 120;
        while (NSProcessInfo.processInfo.systemUptime < deadline) {
            __block bool stop;
            dispatch_sync(state, ^{ stop = failed; });
            if (stop) break;
            struct pollfd fd = {s, POLLIN, 0};
            int count = poll(&fd, 1, 250);
            if (!count || (count < 0 && errno == EINTR)) continue;
            if (count > 0 && (fd.revents & POLLIN)) c = accept(s, NULL, NULL);
            break;
        }
        close(s);
        shell_note("pairing: %s", c < 0 ? "stopped" : "device connected");
        [NSFileManager.defaultManager createDirectoryAtPath:pairing_file().stringByDeletingLastPathComponent withIntermediateDirectories:YES attributes:nil error:nil];
        bool ok = c >= 0 && unlock_pair(host, c, pairing_file().fileSystemRepresentation, say);
        dispatch_async(dispatch_get_main_queue(), ^{
            service.delegate = nil;
            [service stop]; service = nil;
            announced = nil;
            if (ok) [[NSURL fileURLWithPath:pairing_file()] setResourceValue:@YES forKey:NSURLIsExcludedFromBackupKey error:nil];
            done(ok ? nil : failed ? @"iDeck needs the Local Network permission for this. Allow it in Settings, Apps, iDeck, and try again."
                                  : c < 0 ? @"Pairing timed out. Tap Pair in iDeck to try again."
                                  : @"The iPhone did not finish pairing. Try again.");
            if (more != UIBackgroundTaskInvalid) [UIApplication.sharedApplication endBackgroundTask:more];
            more = UIBackgroundTaskInvalid;
        });
    });
}

// Unlocking

static void hear(int s, void (^said)(int)) {
    int c = poll(&(struct pollfd){s, POLLIN}, 1, 10000) > 0 ? accept(s, NULL, NULL) : -1, outcome = UNLOCK_FAILED;
    close(s);
    FILE *f = c < 0 ? NULL : fdopen(c, "r");
    char *line = NULL;
    size_t room = 0;
    while (f && getdelim(&line, &room, 0, f) > 0) {
        if (*line == 'E') outcome = atoi(line + 1);
        else if (*line == 'I') dispatch_async(dispatch_get_main_queue(), ^{ said(-1); });
        else shell_note("unlock: %s", line + 1);
    }
    free(line);
    if (f) fclose(f); else if (c >= 0) close(c);
    dispatch_async(dispatch_get_main_queue(), ^{ said(outcome); });
}
// Resolve the service registered by this device only. Do not cache its port
// across launches or assume that it lies in a particular dynamic range.
static NSArray<NSString *> *place(void) {
    uint16_t port = 0;
    int status = ideck_rsd_local_port(2500, &port);
    if (status != IDECK_RSD_FOUND || port < 1024) return nil;
    return @[@"10.7.0.1", @(port).stringValue];
}

static void start_helper(NSArray<NSString *> *part, void (^said)(int));
void unlock_ask(void (^said)(int)) {
    // Automatic start can run before the first preflight. Resolve here too.
    dispatch_async(dispatch_get_global_queue(QOS_CLASS_USER_INITIATED, 0), ^{
        NSArray<NSString *> *part = place();
        dispatch_async(dispatch_get_main_queue(), ^{
            if (!part || UIApplication.sharedApplication.applicationState != UIApplicationStateActive) {
                said(UNLOCK_NO_LOCAL_SERVICE);
                return;
            }
            start_helper(part, said);
        });
    });
}
static void start_helper(NSArray<NSString *> *part, void (^said)(int)) {
    struct sockaddr_in a = {.sin_len = sizeof a, .sin_family = AF_INET, .sin_addr = {htonl(INADDR_LOOPBACK)}};
    socklen_t n = sizeof a;
    int s = socket(AF_INET, SOCK_STREAM, 0);
    NSData *pairing = [NSData dataWithContentsOfFile:pairing_file()];
    if (!pairing.length) { close(s); said(UNLOCK_NOT_PAIRED); return; }
    if (bind(s, (void *)&a, n) || listen(s, 1) || getsockname(s, (void *)&a, &n)) { close(s); said(UNLOCK_FAILED); return; }
    NSExtensionItem *item = [NSExtensionItem new];
    item.userInfo = @{@"answer": @(ntohs(a.sin_port)), @"address": part[0], @"port": @([part[1] intValue]), @"pairing": pairing, @"pid": @(getpid())};
    NSError *e = nil;
    static NSExtension *running;
    running = [NSClassFromString(@"NSExtension") extensionWithIdentifier:helper().bundleIdentifier error:&e];
    if (!running) { shell_note("no helper: %s", e.localizedDescription.UTF8String); close(s); said(UNLOCK_FAILED); return; }
    [running beginExtensionRequestWithInputItems:@[item] completion:^(NSUUID *request) { shell_note("helper: %s", request ? "started" : "did not start"); }];
    dispatch_async(dispatch_get_global_queue(QOS_CLASS_USER_INITIATED, 0), ^{ hear(s, said); });
}
