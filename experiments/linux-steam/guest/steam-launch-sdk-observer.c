/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
#include <stdbool.h>
#include <stdint.h>

#ifndef IDECK_COMPAT_STEAM_SDK_PROBE
#error This source belongs to the explicit ARM64 Steam Play SDK diagnostic.
#endif

extern void *dlopen(const char *, int);
extern void *dlsym(void *, const char *);
extern int dlclose(void *);
extern int dprintf(int, const char *, ...);

typedef char SteamErrorMessage[1024];
typedef int (*SteamInitialize)(SteamErrorMessage *);
typedef bool (*SteamRunning)(void);
typedef void (*SteamShutdown)(void);
typedef void *(*SteamUtilsAccessor)(void);
typedef uint32_t (*SteamUtilsAppID)(void *);

void ideck_probe_launch_sdk(uint32_t launch_id, uint32_t inherited_steam_id) {
    if (!inherited_steam_id || inherited_steam_id != launch_id) {
        dprintf(2, "IDECK_STEAM_PLAY_SDK_V1 missing_matching_steam_appid=1\n");
        return;
    }

    // The Lab owner stages the verified redistributable privately for this
    // diagnostic. The ordinary compatibility executable stays freestanding.
    void *sdk = dlopen("/ideck-diagnostics/play-sdk/libsteam_api.so", 2);
    if (!sdk) {
        dprintf(2, "IDECK_STEAM_PLAY_SDK_V1 matching_steam_appid=1 sdk_load_failed=1\n");
        return;
    }

    SteamInitialize initialize = (SteamInitialize)dlsym(sdk, "SteamAPI_InitFlat");
    SteamRunning running = (SteamRunning)dlsym(sdk, "SteamAPI_IsSteamRunning");
    SteamShutdown shutdown = (SteamShutdown)dlsym(sdk, "SteamAPI_Shutdown");
    SteamUtilsAccessor utils = (SteamUtilsAccessor)dlsym(sdk, "SteamAPI_SteamUtils_v011");
    SteamUtilsAppID app_id = (SteamUtilsAppID)dlsym(sdk, "SteamAPI_ISteamUtils_GetAppID");
    if (!initialize || !running || !shutdown || !utils || !app_id) {
        dlclose(sdk);
        dprintf(2, "IDECK_STEAM_PLAY_SDK_V1 matching_steam_appid=1 sdk_exports_unavailable=1\n");
        return;
    }
    const bool client_seen = running();
    if (!client_seen) {
        dlclose(sdk);
        dprintf(2, "IDECK_STEAM_PLAY_SDK_V1 matching_steam_appid=1 sdk_client_seen=0\n");
        return;
    }

    // The SDK consumes the original process context. This probe never
    // sets an AppID, opens a second client or reports license ownership.
    const int status = initialize(0);
    bool app_matches = false;
    if (status == 0) {
        void *view = utils();
        app_matches = view && app_id(view) == launch_id;
        shutdown();
    }
    const bool closed = dlclose(sdk) == 0;
    dprintf(2, "IDECK_STEAM_PLAY_SDK_V1 matching_steam_appid=1 sdk_client_seen=1 "
               "sdk_init=%d sdk_appid_matches=%d sdk_closed=%d\n",
            status, app_matches, closed);
}
