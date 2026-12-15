/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
#import <UIKit/UIKit.h>
/* Experimental real guest framebuffer. No native replacement Steam UI. */
@interface LinuxSteamViewController : UIViewController
@end

/* Main thread, only for the owned runtime control. The viewer stays connected. */
typedef NS_ENUM(NSInteger, IDECKLabSteamInputAdmission) {
    IDECKLabSteamInputAdmissionUnavailable = 0,
    IDECKLabSteamInputAdmissionWaitingForFrame,
    IDECKLabSteamInputAdmissionReady,
};
IDECKLabSteamInputAdmission IDECKLabSteamInputAdmissionForViewer(UIViewController * _Nonnull controller);
BOOL IDECKLabHoldSteamInput(UIViewController * _Nonnull controller, NSUUID * _Nonnull owner,
                           void (^ _Nonnull completion)(BOOL));
BOOL IDECKLabResumeSteamInput(UIViewController * _Nonnull controller, NSUUID * _Nonnull owner);
