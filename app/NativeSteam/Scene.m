// SPDX-License-Identifier: GPL-3.0-or-later
// iDeck standalone scene, explicitly separate from the Alpha 8 Wine process.
#import "Runtime.h"
extern void *IDeckCreateLauncher(void);
extern void shell_notes(void);

@interface IDeckApplication : UIResponder <UIApplicationDelegate>
@end
@implementation IDeckApplication
- (BOOL)application:(UIApplication *)app didFinishLaunchingWithOptions:(NSDictionary *)options {
    // Controls defaults follow DroidDeck-iOS v0.3.22 app/Setup.m. Keep user overrides.
    [NSUserDefaults.standardUserDefaults registerDefaults:@{
        @"controlsInGames": @YES, @"controlsInSteam": @NO, @"controlsSize": @1,
        @"controlsAlpha": @.6, @"controlsTap": @YES, @"controlsRumble": @YES
    }];
    return YES;
}
@end

@interface IDNativeRuntime (Window)
- (void)attachWindow:(UIWindow *)window;
@end

@interface IDeckScene : UIResponder <UIWindowSceneDelegate>
@property(nonatomic,strong) UIWindow *window;
@end
@implementation IDeckScene
- (void)scene:(UIScene *)scene willConnectToSession:(UISceneSession *)session
      options:(UISceneConnectionOptions *)options {
    if (![scene isKindOfClass:UIWindowScene.class]) return;
    self.window = [[UIWindow alloc] initWithWindowScene:(UIWindowScene *)scene];
    [IDNativeRuntime.shared attachWindow:self.window];
    self.window.rootViewController = CFBridgingRelease(IDeckCreateLauncher());
    [self.window makeKeyAndVisible];
}
- (void)sceneDidBecomeActive:(UIScene *)scene {
    [IDNativeRuntime.shared refresh];
}
@end

int main(int argc, char **argv) {
    @autoreleasepool {
        shell_notes();
        return UIApplicationMain(argc, argv, nil, NSStringFromClass(IDeckApplication.class));
    }
}
