/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
#include <stdbool.h>
#include "SteamPlaySDK.h"

#ifndef IDECK_COMPAT_STEAM_SDK_PROBE
#error This source belongs to the explicit ARM64 Steam Play SDK diagnostic.
#endif

extern void *dlopen(const char *, int);
extern void *dlsym(void *, const char *);
extern int dlclose(void *);

typedef char SteamErrorMessage[1024];
typedef int (*SteamInitialize)(SteamErrorMessage *);
typedef bool (*SteamRunning)(void);
typedef void *(*SteamUtilsAccessor)(void);
typedef uint32_t (*SteamUtilsAppID)(void *);
typedef void *(*SteamAppsAccessor)(void);
typedef bool (*SteamAppSubscribed)(void *);

#ifdef IDECK_LAB_GLOBAL_PIPE
static uint64_t play_owner(void *sdk) {
    void *(*user)(void) = dlsym(sdk, "SteamAPI_SteamUser_v023");
    bool (*online)(void *) = dlsym(sdk, "SteamAPI_ISteamUser_BLoggedOn");
    uint64_t (*account)(void *) = dlsym(sdk, "SteamAPI_ISteamUser_GetSteamID");
    void *view = user && online && account ? user() : NULL;
    return view && online(view) ? account(view) : 0;
}
#endif

#ifdef IDECK_LAB_PLAY_RETIREMENT
int ideck_play_sdk_release(struct ideck_play_sdk_scope *scope) {
    /* Always run both finalizers, including after failed pipe cleanup.
     * Never retry a release or authorize input from incomplete teardown. */
    int initialized = scope->shutdown && scope->library && !scope->release_failed;
    if (scope->shutdown) scope->shutdown();
    int error = scope->library && dlclose(scope->library);
    *scope = (struct ideck_play_sdk_scope){0};
    return initialized && !error;
}
#endif

void ideck_play_sdk_end(struct ideck_play_sdk_scope *scope) {
#ifdef IDECK_LAB_PLAY_RETIREMENT
    (void)ideck_play_sdk_release(scope);
#else
    if (scope->shutdown) scope->shutdown();
    if (scope->library) dlclose(scope->library);
    *scope = (struct ideck_play_sdk_scope){0};
#endif
}

void ideck_play_sdk_begin(struct ideck_play_sdk_scope *scope,
                          struct ideck_play_sdk_receipt *receipt, uint32_t inherited_steam_id) {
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

    scope->library = sdk;
    SteamInitialize initialize = (SteamInitialize)dlsym(sdk, "SteamAPI_InitFlat");
    SteamRunning running = (SteamRunning)dlsym(sdk, "SteamAPI_IsSteamRunning");
    void (*shutdown)(void) = (void (*)(void))dlsym(sdk, "SteamAPI_Shutdown");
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
            scope->shutdown = shutdown;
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
#ifdef IDECK_LAB_GLOBAL_PIPE
                    /* Bracket the license check. With no stable owner, only
                     * the AppID match is known and this scope closes below. */
                    uint64_t owner = play_owner(sdk);
#endif
                    if (!subscribed(app)) {
                        receipt->stage = IDECK_PLAY_SDK_MATCHING_APP_NOT_SUBSCRIBED;
                    }
#ifdef IDECK_LAB_GLOBAL_PIPE
                    else if (owner && owner == play_owner(sdk)) {
                        scope->subscription_owner = owner;
                        receipt->stage = IDECK_PLAY_SDK_MATCHING_APP_SUBSCRIBED;
                    }
#else
                    else receipt->stage = IDECK_PLAY_SDK_MATCHING_APP_SUBSCRIBED;
#endif
                }
            }
        }
    }
    // Only keep the matched subscription context for the bounded original
    // request. A recorded subscription neither launches Wine nor grants it
    // authorization. Inconclusive and negative observations close here.
    if (receipt->stage != IDECK_PLAY_SDK_MATCHING_APP_SUBSCRIBED)
        ideck_play_sdk_end(scope);
#ifdef IDECK_COMPAT_PLAY_QUERY
    else
        scope->observed_appid = receipt->appid;
#endif
}

#ifdef IDECK_COMPAT_PLAY_QUERY
/* Caller is the same wrapper thread as begin/end. Consume at most one
 * query, including refusal. The original Play always owns SDK shutdown. */
bool ideck_play_sdk_query(struct ideck_play_sdk_scope *scope,
                          uint64_t generation, uint64_t sequence,
                          const void *bytes, size_t size, struct ideck_play_query *reply) {
    struct ideck_play_query query;
    if (!reply) return false;
    *reply = (struct ideck_play_query){0};
    if (!scope || !scope->library || !scope->shutdown || !scope->observed_appid)
        return false;
    const uint32_t expected = scope->observed_appid;
    scope->observed_appid = 0;
    if (!bytes || size != sizeof query) return false;
    __builtin_memcpy(&query, bytes, sizeof query);
    if (!ideck_play_query_matches(&query, generation, sequence, IDECK_QUERY_APP_ID, expected))
        return false;
    SteamRunning running = (SteamRunning)dlsym(scope->library, "SteamAPI_IsSteamRunning");
    SteamUtilsAccessor utils = (SteamUtilsAccessor)dlsym(scope->library, "SteamAPI_SteamUtils_v011");
    SteamUtilsAppID get_id = (SteamUtilsAppID)dlsym(scope->library, "SteamAPI_ISteamUtils_GetAppID");
    if (!running || !utils || !get_id || !running()) return false;
    void *view = utils();
    if (!view) return false;
    const uint32_t current = get_id(view);
    if (current != expected) return false;
    *reply = (struct ideck_play_query){generation, sequence, IDECK_REPLY_APP_ID, current};
    return true;
}
#endif
