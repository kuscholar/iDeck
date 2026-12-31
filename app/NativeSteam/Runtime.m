// SPDX-License-Identifier: GPL-3.0-only
// iDeck native runtime adapter, 2026-12-30. Adapted from DroidDeck-iOS
// 59ea9b4 app/Setup.m (landscape hand-off) and app/App.m (address test).
// Thanks to the DroidDeck authors. See PROVENANCE.md for license boundaries.
#import "Runtime.h"
#import "Lifecycle.h"
#import "Engine.h"
#import <sys/mman.h>
#include <unistd.h>

extern int csops(pid_t, unsigned, void *, size_t);
extern CFTypeRef SecTaskCreateFromSelf(CFAllocatorRef);
extern CFTypeRef SecTaskCopyValueForEntitlement(CFTypeRef, CFStringRef, CFErrorRef *);

static BOOL signedForRuntime(void) {
    unsigned flags = 0;
    if (csops(getpid(), 0, &flags, sizeof flags) || !(flags & 0x4)) return NO;
    CFTypeRef task = SecTaskCreateFromSelf(NULL);
    if (!task) return NO;
    CFTypeRef value = SecTaskCopyValueForEntitlement(task,
        CFSTR("com.apple.developer.kernel.increased-memory-limit"), NULL);
    BOOL allowed = value && CFEqual(value, kCFBooleanTrue);
    if (value) CFRelease(value);
    CFRelease(task);
    return allowed;
}

// Match the native browser's two simultaneous VA windows. These are not RSS.
static BOOL browserLayout(void) {
    const size_t bytes = (size_t)16 << 30;
    void *a = mmap(NULL, bytes, PROT_NONE, MAP_ANON | MAP_PRIVATE, -1, 0);
    if (a == MAP_FAILED) return NO;
    void *b = mmap(NULL, bytes, PROT_NONE, MAP_ANON | MAP_PRIVATE, -1, 0);
    if (b != MAP_FAILED) munmap(b, bytes);
    munmap(a, bytes);
    return b != MAP_FAILED;
}

@interface IDSteamScreen : UIViewController
@end
@implementation IDSteamScreen
- (UIInterfaceOrientationMask)supportedInterfaceOrientations { return UIInterfaceOrientationMaskLandscape; }
- (BOOL)prefersStatusBarHidden { return YES; }
- (BOOL)prefersHomeIndicatorAutoHidden { return YES; }
@end

@interface IDNativeRuntime () {
    IDSession _session;
    BOOL _pairRejected;
}
@property(nonatomic,weak) UIWindow *window;
@property(nonatomic,readwrite) BOOL steamReady, paired, signingOK, layoutOK;
@property(nonatomic,readwrite) double progress;
@property(nonatomic,copy,readwrite) NSString *error, *status;
@property(nonatomic,strong) NSProgress *operation;
@property(nonatomic,strong) NSTimer *poll;
@property(nonatomic,assign) BOOL previousIdle;
@end

@implementation IDNativeRuntime
+ (IDNativeRuntime *)shared {
    static IDNativeRuntime *r;
    static dispatch_once_t once;
    dispatch_once(&once, ^{ r = [IDNativeRuntime new]; });
    return r;
}
- (void)attachWindow:(UIWindow *)window {
    self.window = window;
    self.signingOK = signedForRuntime() && unlock_possible();
    self.layoutOK = browserLayout();
    self.paired = unlock_paired();
    self.steamReady = windows_here() && valve_here();
    shell_note("iDeck native setup: signing=%d layout=%d installed=%d paired=%d",
               self.signingOK, self.layoutOK, self.steamReady, self.paired);
    // A signed repack has a different ZIP digest. Reuse an original tree only
    // after reading every entry off the main thread. Never install at startup.
    if (!self.steamReady && windows_needs_verification() && valve_here())
        [self prepareRuntimeReadOnly:YES];
}
- (BOOL)restartRequired { return _session.phase == IDRestart; }
- (BOOL)installing { return _session.phase == IDInstalling; }
- (BOOL)pairingActive { return _session.phase == IDPairing; }
- (BOOL)enabling { return _session.phase == IDEnabling; }
- (BOOL)jitReady { return _session.phase == IDReady && shell_unlocked(); }
- (BOOL)launching { return _session.phase == IDLaunching || _session.phase == IDRunning; }
- (BOOL)autoStart { return [NSUserDefaults.standardUserDefaults boolForKey:@"ideck.native.autoStart"]; }
- (void)setAutoStart:(BOOL)value {
    [NSUserDefaults.standardUserDefaults setBool:value forKey:@"ideck.native.autoStart"];
}
- (NSString *)diagnostics {
    uint64_t base = 0;
    size_t fixed = fixed_place(&base);
    NSString *build = NSBundle.mainBundle.infoDictionary[@"CFBundleVersion"];
    return [NSString stringWithFormat:
        @"iDeck %@ · Native Steam\niOS %@\nSigning: %@\nBrowser address space: %@\nGame image reservation: %zu MiB\nSteam and Windows runtime: %@\nPairing record: %@\nJIT: %@\n\nSteam compatibility by the DroidDeck-iOS team (0.3.22, 59ea9b4).",
        build, UIDevice.currentDevice.systemVersion,
        self.signingOK ? @"OK" : @"check profile and extension", self.layoutOK ? @"OK" : @"unavailable",
        fixed >> 20, self.steamReady ? @"installed" : @"incomplete", self.paired ? @"present" : @"missing",
        self.jitReady ? @"ready" : @"inactive"];
}
- (void)publish {
    NSAssert(NSThread.isMainThread, @"UI update off main thread");
    if (self.changed) self.changed();
}
- (void)refresh {
    if (_session.phase == IDReady && !shell_unlocked()) {
        IDFinish(&_session, _session.generation, IDReady, IDIdle);
        self.error = @"JIT disconnected. Enable it again to start Steam.";
        [self publish];
    }
    if (_session.phase != IDIdle) return;
    BOOL paired = !_pairRejected && unlock_paired();
    BOOL installed = windows_here() && valve_here();
    if (paired != self.paired || installed != self.steamReady) {
        self.paired = paired;
        self.steamReady = installed;
        [self publish];
    }
}

- (void)install { [self prepareRuntimeReadOnly:NO]; }
- (void)prepareRuntimeReadOnly:(BOOL)verifyOnly {
    if (!IDBegin(&_session, IDInstalling)) return;
    const uint64_t g = _session.generation;
    NSProgress *op = [NSProgress progressWithTotalUnitCount:1000];
    self.operation = op;
    self.error = nil;
    self.status = verifyOnly ? @"Verifying installed runtime…" : @"Checking Steam components…";
    self.progress = 0;
    self.previousIdle = UIApplication.sharedApplication.idleTimerDisabled;
    UIApplication.sharedApplication.idleTimerDisabled = YES;
    [self publish];
    dispatch_async(dispatch_get_global_queue(QOS_CLASS_USER_INITIATED, 0), ^{
        __block double sent = -1;
        bool (^cancelledBlock)(void) = ^bool{ return op.cancelled; };
        NSString *result = verifyOnly ? ideck_verify_windows(cancelledBlock) : ideck_install_runtime(^(double fraction) {
            if (fraction < sent + .002 && fraction < 1) return;
            sent = fraction;
            dispatch_async(dispatch_get_main_queue(), ^{
                if (!self.installing || g != self->_session.generation || op.cancelled) return;
                self.progress = MAX(self.progress, MIN(1., fraction));
                self.status = fraction < .15 ? @"Preparing Windows compatibility files…" : @"Installing Steam from Valve…";
                [self publish];
            });
        }, cancelledBlock);
        BOOL ready = windows_here() && valve_here();
        dispatch_async(dispatch_get_main_queue(), ^{
            if (!IDFinish(&self->_session, g, IDInstalling, IDIdle)) return;
            UIApplication.sharedApplication.idleTimerDisabled = self.previousIdle;
            self.operation = nil;
            self.steamReady = ready;
            BOOL cancelled = [result isEqual:@"cancelled"];
            self.status = cancelled ? @"Installation cancelled." : nil;
            self.error = cancelled ? nil : result;
            if (!ready && !result) self.error = @"Steam installation is incomplete. Please retry.";
            shell_note("iDeck install: readOnly=%d ready=%d cancelled=%d", verifyOnly, ready, cancelled);
            [self publish];
        });
    });
}
- (void)cancelInstall {
    if (!self.installing) return;
    [self.operation cancel];
    self.status = @"Stopping installation…";
    [self publish];
}

- (void)pair {
    if (!self.steamReady || self.paired || !IDBegin(&_session, IDPairing)) return;
    const uint64_t g = _session.generation;
    self.status = @"Waiting for device confirmation…";
    self.error = nil;
    [self publish];
    pair_begin(^{
        if (g != self->_session.generation || !self.pairingActive) return;
        [UIApplication.sharedApplication openURL:[NSURL URLWithString:@"App-prefs:"] options:@{} completionHandler:nil];
    }, ^(NSString *failure) {
        if (!IDFinish(&self->_session, g, IDPairing, IDIdle)) return;
        self.status = nil;
        if (!failure) self->_pairRejected = NO;
        self.paired = !self->_pairRejected && unlock_paired();
        self.error = failure;
        [self publish];
    });
}

- (void)observeHelper {
    if (self.enabling && shell_unlocked()) {
        IDFinish(&_session, _session.generation, IDEnabling, IDReady);
        self.status = @"JIT is ready.";
        shell_note("iDeck setup: JIT ready");
        [self publish];
    } else if (_session.phase == IDReady && !shell_unlocked()) {
        [self refresh];
    }
    if (!self.enabling && _session.phase != IDReady) {
        [self.poll invalidate];
        self.poll = nil;
    }
}

- (void)enableJIT {
    if (!self.steamReady || !self.paired || !self.signingOK || !self.layoutOK ||
        UIApplication.sharedApplication.applicationState != UIApplicationStateActive ||
        !IDBegin(&_session, IDEnabling)) return;
    uint64_t g = _session.generation;
    self.status = @"Checking this device…";
    self.error = nil;
    [self publish];
    self.poll = [NSTimer scheduledTimerWithTimeInterval:.2 repeats:YES block:^(NSTimer *timer) {
        if (g != self->_session.generation) { [timer invalidate]; return; }
        [self observeHelper];
    }];
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW, 120 * NSEC_PER_SEC), dispatch_get_main_queue(), ^{
        if (!IDFinish(&self->_session, g, IDEnabling, IDRestart)) return;
        [self.poll invalidate];
        self.poll = nil;
        self.status = nil;
        self.error = @"The helper timed out. Close and reopen iDeck before retrying.";
        [self publish];
    });
    unlock_ask(^(int outcome) {
        if (g != self->_session.generation) return;
        shell_note("iDeck setup: helper result=%d", outcome);
        if (self.launching || self->_session.phase == IDRestart) return;
        if (outcome < 0) {
            self.status = @"Preparing the Apple developer image…";
            [self publish];
            return;
        }
        if (!IDFinish(&self->_session, g, IDEnabling, IDIdle) &&
            !IDFinish(&self->_session, g, IDReady, IDIdle)) return;
        [self.poll invalidate]; self.poll = nil;
        self.status = nil;
        switch (outcome) {
            case UNLOCK_NO_LOCAL_SERVICE:
                self.error = @"Open iDeck in the foreground. Check Local Network permission and try again."; break;
            case UNLOCK_NOT_REACHED:
                self.error = @"Could not reach this iPhone. Check LocalDevVPN and retry."; break;
            case UNLOCK_NOT_PAIRED:
                self->_pairRejected = YES;
                self.paired = NO;
                self.error = @"This device did not accept its pairing. The saved record was kept."; break;
            case UNLOCK_NEEDS_IMAGE:
                self.error = @"Apple’s developer image is unavailable. Check the network and retry."; break;
            default:
                self.error = @"JIT stopped before Steam started. Try enabling it again."; break;
        }
        [self publish];
    });
}

// Steam sizes its first surface using the window. Wait for landscape before
// entering the guest, and keep setup reachable if the scene cannot rotate.
- (void)launch {
    if (!self.jitReady || !self.steamReady || !self.window || !IDBegin(&_session, IDLaunching)) return;
    [self.poll invalidate]; self.poll = nil;
    self.error = nil;
    self.status = @"Opening Steam Big Picture…";
    [self publish];
    uint64_t g = _session.generation;
    UIViewController *launcher = self.window.rootViewController;
    IDSteamScreen *screen = [IDSteamScreen new];
    screen.view.backgroundColor = UIColor.systemBackgroundColor;
    UIActivityIndicatorView *spinner = [[UIActivityIndicatorView alloc] initWithActivityIndicatorStyle:UIActivityIndicatorViewStyleLarge];
    spinner.center = CGPointMake(CGRectGetMidX(screen.view.bounds), CGRectGetMidY(screen.view.bounds));
    spinner.autoresizingMask = UIViewAutoresizingFlexibleLeftMargin | UIViewAutoresizingFlexibleRightMargin |
                               UIViewAutoresizingFlexibleTopMargin | UIViewAutoresizingFlexibleBottomMargin;
    [screen.view addSubview:spinner];
    [spinner startAnimating];
    self.window.rootViewController = screen;
    [screen setNeedsUpdateOfSupportedInterfaceOrientations];
    UIWindowSceneGeometryPreferencesIOS *prefs = [[UIWindowSceneGeometryPreferencesIOS alloc]
        initWithInterfaceOrientations:UIInterfaceOrientationMaskLandscape];
    [self.window.windowScene requestGeometryUpdateWithPreferences:prefs errorHandler:^(NSError *e) {
        shell_note("iDeck orientation request result=%ld", (long)e.code);
    }];
    // Preparing thousands of shared files can take seconds on a cold install.
    // Rotation and the activity indicator must remain responsive during I/O.
    dispatch_async(dispatch_get_global_queue(QOS_CLASS_USER_INITIATED, 0), ^{
        NSString *home = [NSSearchPathForDirectoriesInDomains(NSApplicationSupportDirectory, NSUserDomainMask, YES)[0]
            stringByAppendingPathComponent:@"home/Steam"];
        NSString *path = valve_use(home);
        dispatch_async(dispatch_get_main_queue(), ^{
            [self startInLandscape:launcher path:path session:g remaining:30];
        });
    });
}
- (void)startInLandscape:(UIViewController *)launcher path:(NSString *)path session:(uint64_t)g remaining:(int)remaining {
    if (_session.generation != g || _session.phase != IDLaunching) return;
    UIWindow *window = self.window;
    if (window && window.bounds.size.height > window.bounds.size.width && remaining) {
        dispatch_after(dispatch_time(DISPATCH_TIME_NOW, NSEC_PER_SEC / 10), dispatch_get_main_queue(), ^{
            [self startInLandscape:launcher path:path session:g remaining:remaining-1];
        });
        return;
    }
    NSString *problem = nil;
    if (!window || window.bounds.size.height > window.bounds.size.width)
        problem = @"Steam needs a landscape window. Rotate the device and reopen iDeck.";
    else if (!shell_unlocked()) problem = @"JIT disconnected before Steam could start.";
    else if (!path) problem = @"Steam files could not be prepared. Check free space.";
    else if (window.windowScene.activationState != UISceneActivationStateForegroundActive)
        problem = @"Keep iDeck open until Steam starts.";
    else {
        for (UIView *v in window.rootViewController.view.subviews)
            if ([v isKindOfClass:UIActivityIndicatorView.class]) [v removeFromSuperview];
        shell_note("iDeck setup: handing off to native Steam");
        problem = shell_start(window, path);
    }
    if (!problem) {
        IDFinish(&_session, g, IDLaunching, IDRunning);
        return;
    }
    // Never attempt a second in-process load after partial initialization.
    IDFinish(&_session, g, IDLaunching, IDRestart);
    shell_leave_debugger();
    window.rootViewController = launcher;
    self.status = nil;
    self.error = [problem stringByAppendingString:@" Close and reopen iDeck before retrying."];
    [self publish];
}
@end
