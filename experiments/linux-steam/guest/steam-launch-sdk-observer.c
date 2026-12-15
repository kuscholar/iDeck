/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
#include <stdbool.h>
#include "../app/LaunchProtocol.h"

#ifndef IDECK_COMPAT_STEAM_SDK_PROBE
#error This source belongs to the explicit ARM64 Steam Play SDK diagnostic.
#endif

extern void *dlopen(const char *, int);
extern void *dlsym(void *, const char *);
extern int dlclose(void *);

typedef char SteamErrorMessage[1024];
typedef int (*SteamInitialize)(SteamErrorMessage *);
typedef bool (*SteamRunning)(void);
typedef void (*SteamShutdown)(void);
typedef void *(*SteamUtilsAccessor)(void);
typedef uint32_t (*SteamUtilsAppID)(void *);
typedef void *(*SteamAppsAccessor)(void);
typedef bool (*SteamAppSubscribed)(void *);

void ideck_probe_launch_sdk(struct ideck_play_sdk_receipt *receipt, uint32_t inherited_steam_id) {
    if (!inherited_steam_id || inherited_steam_id != receipt->appid) {
        receipt->stage = IDECK_PLAY_SDK_NO_MATCHING_APPID;
        return;
    }

    // The Lab owner stages the verified redistributable privately for this
    // diagnostic. The ordinary compatibility executable stays freestanding.
    void *sdk = dlopen("/ideck-diagnostics/play-sdk/libsteam_api.so", 2);
    if (!sdk) {
        receipt->stage = IDECK_PLAY_SDK_LOAD_FAILED;
        return;
    }

    SteamInitialize initialize = (SteamInitialize)dlsym(sdk, "SteamAPI_InitFlat");
    SteamRunning running = (SteamRunning)dlsym(sdk, "SteamAPI_IsSteamRunning");
    SteamShutdown shutdown = (SteamShutdown)dlsym(sdk, "SteamAPI_Shutdown");
    SteamUtilsAccessor utils = (SteamUtilsAccessor)dlsym(sdk, "SteamAPI_SteamUtils_v011");
    SteamUtilsAppID app_id = (SteamUtilsAppID)dlsym(sdk, "SteamAPI_ISteamUtils_GetAppID");
    if (!initialize || !running || !shutdown || !utils || !app_id) {
        receipt->stage = IDECK_PLAY_SDK_EXPORTS_MISSING;
    } else if (!running()) {
        receipt->stage = IDECK_PLAY_SDK_CLIENT_NOT_SEEN;
    } else {
        // Only Valve's original process context is available to the SDK.
        const int status = initialize(0);
        if (status) {
            receipt->init_result = status >= 1 && status <= 3 ? status : 4;
            receipt->stage = IDECK_PLAY_SDK_INIT_FAILED;
        } else {
            void *view = utils();
            receipt->init_result = 0;
            receipt->stage = !view ? IDECK_PLAY_SDK_APPID_UNAVAILABLE :
                app_id(view) == receipt->appid ? IDECK_PLAY_SDK_APPID_MATCHES :
                IDECK_PLAY_SDK_APPID_DIFFERS;
            if (receipt->stage == IDECK_PLAY_SDK_APPID_MATCHES) {
                SteamAppsAccessor apps = (SteamAppsAccessor)dlsym(sdk, "SteamAPI_SteamApps_v009");
                SteamAppSubscribed subscribed = (SteamAppSubscribed)dlsym(sdk, "SteamAPI_ISteamApps_BIsSubscribed");
                void *app = apps && subscribed ? apps() : 0;
                if (app) {
                    receipt->stage = subscribed(app) ?
                        IDECK_PLAY_SDK_MATCHING_APP_SUBSCRIBED :
                        IDECK_PLAY_SDK_MATCHING_APP_NOT_SUBSCRIBED;
                }
            }
            shutdown();
        }
    }
    dlclose(sdk);
}
