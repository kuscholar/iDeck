/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
/* Offline cross-compile control. Supply the private pinned compatibility
 * headers and Madeira Wine headers. Never link into a game or client. */
#include "steamclient_private.h"
#include "PlayAppsMethod.h"

#if !defined(_WIN64) || !defined(__x86_64__)
#error This contract covers Wine x64 only
#endif

typedef struct ISteamApps_STEAMAPPS_INTERFACE_VERSION009_GetAppBuildId_params build_args;
_Static_assert(unix_ISteamApps_STEAMAPPS_INTERFACE_VERSION009_GetAppBuildId ==
               IDECK_APPS009_BUILD_CODE, "method changed");
_Static_assert(sizeof(build_args) == IDECK_APPS009_BUILD_BYTES &&
               offsetof(build_args, u_iface.handle) == 0 &&
               sizeof(((build_args *)0)->u_iface.handle) == 8 &&
               offsetof(build_args, _ret) == 8 &&
               _Generic(((build_args *)0)->_ret, int32_t: 1, default: 0), "layout changed");

#define ENTRY(name) unix_##name, sizeof(struct name##_params)
__attribute__((section(".ideck"), used))
const uint32_t ideck_abi[] = {
    ENTRY(steamclient_init),
    ENTRY(steamclient_CreateInterface),
    ENTRY(ISteamClient_SteamClient023_CreateSteamPipe),
    ENTRY(ISteamClient_SteamClient023_ConnectToGlobalUser),
    ENTRY(ISteamClient_SteamClient023_GetISteamApps),
    ENTRY(ISteamClient_SteamClient023_GetISteamUser),
    ENTRY(ISteamClient_SteamClient023_GetISteamUtils),
    ENTRY(ISteamApps_STEAMAPPS_INTERFACE_VERSION009_GetAppBuildId),
    ENTRY(ISteamApps_STEAMAPPS_INTERFACE_VERSION009_BIsSubscribed),
    ENTRY(ISteamUser_SteamUser023_BLoggedOn),
    ENTRY(ISteamUtils_SteamUtils011_GetAppID),
    ENTRY(steamclient_Steam_BGetCallback),
    ENTRY(steamclient_Steam_GetAPICallResult),
    ENTRY(steamclient_Steam_FreeLastCallback),
    ENTRY(ISteamClient_SteamClient023_ReleaseUser),
    ENTRY(ISteamClient_SteamClient023_BReleaseSteamPipe)
};
#undef ENTRY

bool check_apps_method(struct ideck_apps_binding *binding, build_args *args,
                       ideck_apps_exchange send) {
    return ideck_apps_method(binding, GetCurrentThreadId(),
                             unix_ISteamApps_STEAMAPPS_INTERFACE_VERSION009_GetAppBuildId,
                             args, sizeof *args, send);
}
